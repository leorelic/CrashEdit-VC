#include "emu/pcsx_redux.hpp"

#include <atomic>
#include <cstddef>
#include <cstring>
#include <limits>
#include <fstream>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
#include <cerrno>
#include <csignal>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>
#endif

namespace CrashEdit {
namespace {

constexpr std::uint32_t kSharedDisplayMagic = 0x44535850U; // "PXSD"
constexpr std::uint32_t kSupportedSharedDisplayVersion = 2U;
constexpr std::size_t kVramOffset = 4096U;
constexpr std::size_t kVramBytes = 1024U * 512U * sizeof(std::uint16_t);
constexpr std::size_t kSharedDisplayBytes = kVramOffset + kVramBytes;
constexpr std::size_t kInspectorPayloadBytes = 65532U;
constexpr std::size_t kInspectorCommandOffset = sizeof(std::uint32_t) + kInspectorPayloadBytes;
constexpr std::size_t kInspectorHoldOffset = kInspectorCommandOffset + 4U * sizeof(std::uint32_t);
constexpr std::size_t kInspectorMappingBytes = kInspectorHoldOffset + 8U * sizeof(std::uint32_t);

struct InspectorSharedBlock {
    std::uint32_t sequence;
    char payload[kInspectorPayloadBytes];
    std::uint32_t writeSequence;
    std::uint32_t writeGlobalIndex;
    std::uint32_t writeGlobalValue;
    std::uint32_t writeAckSequence;
    std::uint32_t cameraHoldMask;
    std::uint32_t cameraHoldValues[7];
};
static_assert(sizeof(InspectorSharedBlock) == kInspectorMappingBytes);

struct SharedDisplayHeader {
    std::uint32_t magic;
    std::uint32_t version;
    std::uint32_t headerSize;
    std::uint32_t vramOffset;
    std::uint32_t sequence;
    std::uint32_t frame;
    std::int32_t displayX;
    std::int32_t displayY;
    std::int32_t displayWidth;
    std::int32_t displayHeight;
    std::uint32_t displayDepth24;
    std::uint32_t displayEnabled;
    std::uint32_t hostInput;
    std::uint32_t hostPads[2];
    std::uint32_t hostMultitap[2];
    std::uint32_t hostSlotPads[2][4];
    std::uint32_t hostDevice[2];
    std::int32_t hostMouseDX[2];
    std::int32_t hostMouseDY[2];
    std::uint32_t hostMouseButtons[2];
};

static_assert(offsetof(SharedDisplayHeader, sequence) == 16U);
static_assert(offsetof(SharedDisplayHeader, displayEnabled) == 44U);
static_assert(offsetof(SharedDisplayHeader, hostInput) == 48U);
static_assert(offsetof(SharedDisplayHeader, hostPads) == 52U);
static_assert(offsetof(SharedDisplayHeader, hostMultitap) == 60U);
static_assert(offsetof(SharedDisplayHeader, hostSlotPads) == 68U);
static_assert(offsetof(SharedDisplayHeader, hostDevice) == 100U);
static_assert(offsetof(SharedDisplayHeader, hostMouseDX) == 108U);
static_assert(offsetof(SharedDisplayHeader, hostMouseDY) == 116U);
static_assert(offsetof(SharedDisplayHeader, hostMouseButtons) == 124U);
static_assert(sizeof(SharedDisplayHeader) == 132U);
static_assert(std::atomic_ref<std::uint32_t>::is_always_lock_free);

std::string inspectorMappingName(std::uint32_t processId) { return "pcsx-redux-inspector-" + std::to_string(processId); }

std::string sharedDisplayName(std::uint32_t processId) {
    return "pcsx-redux-display-" + std::to_string(processId);
}

std::uint32_t atomicLoad(std::uint32_t& value) {
    return std::atomic_ref<std::uint32_t>(value).load(std::memory_order_acquire);
}

void atomicStore(std::uint32_t& value, std::uint32_t next) {
    std::atomic_ref<std::uint32_t>(value).store(next, std::memory_order_release);
}

} // namespace

PcsxRedux::~PcsxRedux() {
    stop();
}

bool PcsxRedux::buildDiscImage(const std::filesystem::path& builder,
                                const std::filesystem::path& projectFile,
                                std::string& error) {
    error.clear();
    if (!std::filesystem::is_regular_file(builder)) {
        error = "mkpsxiso was not found in emu/mkpsxiso: " + builder.string() +
                ". Use Help > Extra Tools Installer to get the matching release.";
        return false;
    }
    if (!std::filesystem::is_regular_file(projectFile)) {
        error = "Temporary disc project was not created: " + projectFile.string();
        return false;
    }
#ifdef _WIN32
    const std::wstring tool = builder.wstring();
    const std::wstring project = projectFile.wstring();
    std::wstring commandLine = L"\"" + tool + L"\" -y -q \"" + project + L"\"";
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    const std::wstring workingDirectory = projectFile.parent_path().wstring();
    if (!CreateProcessW(builder.wstring().c_str(), commandLine.data(), nullptr, nullptr, FALSE,
                        CREATE_NO_WINDOW, nullptr, workingDirectory.c_str(), &startup, &process)) {
        error = "Could not start mkpsxiso (Windows error " + std::to_string(GetLastError()) + ").";
        return false;
    }
    CloseHandle(process.hThread);
    WaitForSingleObject(process.hProcess, INFINITE);
    DWORD exitCode = 1;
    GetExitCodeProcess(process.hProcess, &exitCode);
    CloseHandle(process.hProcess);
    if (exitCode != 0) {
        error = "mkpsxiso failed with exit code " + std::to_string(exitCode) + ".";
        return false;
    }
#else
    const std::string tool = builder.string();
    const std::string project = projectFile.filename().string();
    const pid_t child = fork();
    if (child < 0) {
        error = "Could not start mkpsxiso process.";
        return false;
    }
    if (child == 0) {
        if (chdir(projectFile.parent_path().c_str()) != 0) _exit(126);
        char* const arguments[] = {
            const_cast<char*>(tool.c_str()), const_cast<char*>("-y"),
            const_cast<char*>("-q"), const_cast<char*>(project.c_str()), nullptr
        };
        execv(tool.c_str(), arguments);
        _exit(127);
    }
    int status = 0;
    if (waitpid(child, &status, 0) != child || !WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        error = "mkpsxiso failed while generating the temporary BIN/CUE image.";
        return false;
    }
#endif
    return true;
}

bool PcsxRedux::launch(const std::filesystem::path& executable,
                        const std::filesystem::path& cueFile,
                        const std::filesystem::path& luaScript,
                        std::string& error) {
    error.clear();
    if (isRunning()) {
        error = "PCSX-Redux is already running.";
        return false;
    }
    if (!std::filesystem::is_regular_file(executable)) {
        error = "PCSX-Redux executable was not found: " + executable.string();
        return false;
    }
    if (!std::filesystem::is_regular_file(cueFile)) {
        error = "Temporary BIN/CUE image was not generated: " + cueFile.string();
        return false;
    }
    if (!std::filesystem::is_regular_file(luaScript)) {
        error = "Crash 2 boot-level Lua script was not generated: " + luaScript.string();
        return false;
    }

#ifdef _WIN32
    outputLogPath_ = cueFile.parent_path() / "pcsx-redux.log";
    outputLogOffset_ = 0; outputLogPending_.clear();
    const std::wstring logPath = outputLogPath_.wstring();
    SECURITY_ATTRIBUTES logSecurity{};
    logSecurity.nLength = sizeof(logSecurity);
    logSecurity.bInheritHandle = TRUE;
    HANDLE logHandle = CreateFileW(logPath.c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
                                   &logSecurity, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (logHandle == INVALID_HANDLE_VALUE) { error = "Could not create PCSX-Redux output log."; return false; }
    HANDLE nullInput = CreateFileW(L"NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
                                   &logSecurity, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (nullInput == INVALID_HANDLE_VALUE) { CloseHandle(logHandle); error = "Could not open NUL for PCSX-Redux stdin."; return false; }
    const std::wstring emulator = executable.wstring();
    const std::wstring cue = cueFile.wstring();
    const std::wstring script = luaScript.wstring();
    std::wstring commandLine = L"\"" + emulator + L"\" -no-ui -fastboot -dynarec -openglgpu -shmdisplay -iso \"" + cue + L"\" -run -lua_stdout -dofile \"" + script + L"\"";
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup); startup.dwFlags = STARTF_USESTDHANDLES; startup.hStdOutput = logHandle; startup.hStdError = logHandle; startup.hStdInput = nullInput;
    PROCESS_INFORMATION process{};
    const std::wstring workingDirectory = executable.parent_path().wstring();
    if (!CreateProcessW(executable.wstring().c_str(), commandLine.data(), nullptr, nullptr, TRUE,
                        CREATE_NO_WINDOW, nullptr,
                        workingDirectory.empty() ? nullptr : workingDirectory.c_str(),
                        &startup, &process)) {
        const auto code = GetLastError(); CloseHandle(nullInput); CloseHandle(logHandle); error = "Could not start PCSX-Redux (Windows error " + std::to_string(code) + ").";
        return false;
    }
    CloseHandle(nullInput);
    CloseHandle(logHandle);
    processHandle_ = process.hProcess;
    threadHandle_ = process.hThread;
    processId_ = process.dwProcessId;
#else
    outputLogPath_ = cueFile.parent_path() / "pcsx-redux.log";
    outputLogOffset_ = 0; outputLogPending_.clear();
    const std::string logPath = outputLogPath_.string();
    const int logFd = open(logPath.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0600);
    if (logFd < 0) { error = "Could not create PCSX-Redux output log."; return false; }
    const std::string executableString = executable.string();
    const std::string cueString = cueFile.string();
    const std::string scriptString = luaScript.string();
    const pid_t child = fork();
    if (child < 0) {
        close(logFd); error = "Could not fork PCSX-Redux process.";
        return false;
    }
    if (child == 0) {
        dup2(logFd, STDOUT_FILENO); dup2(logFd, STDERR_FILENO); close(logFd);
        char* const arguments[] = {
            const_cast<char*>(executableString.c_str()),
            const_cast<char*>("-no-ui"),
            const_cast<char*>("-fastboot"),
            const_cast<char*>("-dynarec"),
            const_cast<char*>("-openglgpu"),
            const_cast<char*>("-shmdisplay"),
            const_cast<char*>("-iso"),
            const_cast<char*>(cueString.c_str()),
            const_cast<char*>("-run"),
            const_cast<char*>("-lua_stdout"),
            const_cast<char*>("-dofile"),
            const_cast<char*>(scriptString.c_str()),
            nullptr
        };
        execv(executableString.c_str(), arguments);
        _exit(127);
    }
    close(logFd);
    processIdNative_ = static_cast<int>(child);
    processId_ = static_cast<std::uint32_t>(child);
#endif
    detachDisplay();
    if (!createInspectorMapping()) {
        error = "Could not create the live Inspector shared-memory channel.";
        stop();
        return false;
    }
    return true;
}

std::vector<std::string> PcsxRedux::takeOutputLines() {
    std::vector<std::string> lines;
    if (outputLogPath_.empty()) return lines;
    std::ifstream input(outputLogPath_, std::ios::binary);
    if (!input) return lines;
    input.seekg(0, std::ios::end);
    const auto end = input.tellg();
    if (end < 0 || static_cast<std::uintmax_t>(end) < outputLogOffset_) return lines;
    input.seekg(static_cast<std::streamoff>(outputLogOffset_), std::ios::beg);
    std::string chunk((std::istreambuf_iterator<char>(input)), std::istreambuf_iterator<char>());
    outputLogOffset_ += chunk.size();
    outputLogPending_ += chunk;
    std::size_t newline = 0;
    while ((newline = outputLogPending_.find('\n')) != std::string::npos) {
        std::string line = outputLogPending_.substr(0, newline);
        if (!line.empty() && line.back() == '\r') line.pop_back();
        lines.push_back(std::move(line));
        outputLogPending_.erase(0, newline + 1U);
    }
    if (outputLogPending_.size() > 16384U) {
        lines.push_back(outputLogPending_.substr(0, 16384U));
        outputLogPending_.erase(0, 16384U);
    }
    if (processId_ == 0 && !outputLogPending_.empty()) {
        lines.push_back(std::move(outputLogPending_));
        outputLogPending_.clear();
    }
    return lines;
}

void PcsxRedux::stop() {
    detachDisplay();
    detachInspectorMapping();
#ifdef _WIN32
    if (processHandle_) {
        const auto handle = static_cast<HANDLE>(processHandle_);
        if (WaitForSingleObject(handle, 0) == WAIT_TIMEOUT) {
            TerminateProcess(handle, 0);
            WaitForSingleObject(handle, 5000);
        }
        CloseHandle(handle);
        processHandle_ = nullptr;
    }
    if (threadHandle_) {
        CloseHandle(static_cast<HANDLE>(threadHandle_));
        threadHandle_ = nullptr;
    }
#else
    if (processIdNative_ > 0) {
        int status = 0;
        const pid_t child = static_cast<pid_t>(processIdNative_);
        const pid_t result = waitpid(child, &status, WNOHANG);
        if (result == 0) {
            kill(child, SIGTERM);
            (void)waitpid(child, &status, 0);
        }
        processIdNative_ = -1;
    }
#endif
    processId_ = 0;
}

bool PcsxRedux::isRunning() {
#ifdef _WIN32
    if (!processHandle_) return false;
    if (WaitForSingleObject(static_cast<HANDLE>(processHandle_), 0) == WAIT_TIMEOUT) return true;
    stop();
    return false;
#else
    if (processIdNative_ <= 0) return false;
    int status = 0;
    const pid_t result = waitpid(static_cast<pid_t>(processIdNative_), &status, WNOHANG);
    if (result == 0) return true;
    if (result == static_cast<pid_t>(processIdNative_) || (result < 0 && errno == ECHILD)) {
        detachDisplay();
        detachInspectorMapping();
        processIdNative_ = -1;
        processId_ = 0;
    }
    return false;
#endif
}

bool PcsxRedux::attachDisplay() {
    if (mappedMemory_) return true;
    if (processId_ == 0) return false;
    const std::string name = sharedDisplayName(processId_);
#ifdef _WIN32
    HANDLE mapping = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, name.c_str());
    if (!mapping) return false;
    void* memory = MapViewOfFile(mapping, FILE_MAP_ALL_ACCESS, 0, 0, kSharedDisplayBytes);
    if (!memory) {
        CloseHandle(mapping);
        return false;
    }
    mappingHandle_ = mapping;
    mappedMemory_ = memory;
    mappedSize_ = kSharedDisplayBytes;
#else
    const std::string posixName = "/" + name;
    const int fd = shm_open(posixName.c_str(), O_RDWR, 0);
    if (fd < 0) return false;
    struct stat info{};
    if (fstat(fd, &info) != 0 || info.st_size < static_cast<off_t>(kSharedDisplayBytes)) {
        close(fd);
        return false;
    }
    void* memory = mmap(nullptr, kSharedDisplayBytes, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (memory == MAP_FAILED) {
        close(fd);
        return false;
    }
    sharedMemoryFd_ = fd;
    mappedMemory_ = memory;
    mappedSize_ = kSharedDisplayBytes;
#endif
    auto* header = static_cast<SharedDisplayHeader*>(mappedMemory_);
    if (header->magic != kSharedDisplayMagic ||
        header->version < 1U ||
        header->version > kSupportedSharedDisplayVersion ||
        header->headerSize < 48U ||
        header->vramOffset < header->headerSize ||
        header->vramOffset + kVramBytes > mappedSize_) {
        detachDisplay();
        return false;
    }
    return true;
}

void PcsxRedux::detachDisplay() {
#ifdef _WIN32
    if (mappedMemory_) UnmapViewOfFile(mappedMemory_);
    if (mappingHandle_) CloseHandle(static_cast<HANDLE>(mappingHandle_));
    mappingHandle_ = nullptr;
#else
    if (mappedMemory_) munmap(mappedMemory_, mappedSize_);
    if (sharedMemoryFd_ >= 0) close(sharedMemoryFd_);
    sharedMemoryFd_ = -1;
#endif
    mappedMemory_ = nullptr;
    mappedSize_ = 0;
}

bool PcsxRedux::readDisplayFrame(PcsxReduxDisplayInfo& info, std::vector<std::uint16_t>& vram) {
    if (!isRunning() || !attachDisplay()) return false;
    auto* header = static_cast<SharedDisplayHeader*>(mappedMemory_);
    auto* pixels = reinterpret_cast<const std::uint16_t*>(
        static_cast<const std::uint8_t*>(mappedMemory_) + header->vramOffset);
    if (vram.size() != 1024U * 512U) vram.resize(1024U * 512U);

    for (int attempt = 0; attempt < 4; ++attempt) {
        const std::uint32_t before = atomicLoad(header->sequence);
        if ((before & 1U) != 0U) continue;
        PcsxReduxDisplayInfo snapshot;
        snapshot.x = header->displayX;
        snapshot.y = header->displayY;
        snapshot.width = header->displayWidth;
        snapshot.height = header->displayHeight;
        snapshot.depth24 = header->displayDepth24 != 0U;
        snapshot.enabled = header->displayEnabled != 0U;
        snapshot.frame = header->frame;
        std::memcpy(vram.data(), pixels, kVramBytes);
        const std::uint32_t after = atomicLoad(header->sequence);
        if (before == after && (after & 1U) == 0U) {
            info = snapshot;
            return true;
        }
    }
    return false;
}


bool PcsxRedux::createInspectorMapping() {
    detachInspectorMapping();
    if (processId_ == 0) return false;
    const std::string name = inspectorMappingName(processId_);
#ifdef _WIN32
    HANDLE mapping = CreateFileMappingA(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0,
                                        static_cast<DWORD>(kInspectorMappingBytes), name.c_str());
    if (!mapping || GetLastError() == ERROR_ALREADY_EXISTS) {
        if (mapping) CloseHandle(mapping);
        return false;
    }
    void* memory = MapViewOfFile(mapping, FILE_MAP_ALL_ACCESS, 0, 0, kInspectorMappingBytes);
    if (!memory) { CloseHandle(mapping); return false; }
    inspectorMappingHandle_ = mapping;
#else
    const std::string posixName = "/" + name;
    const int fd = shm_open(posixName.c_str(), O_RDWR | O_CREAT | O_EXCL, 0600);
    if (fd < 0) return false;
    if (ftruncate(fd, static_cast<off_t>(kInspectorMappingBytes)) != 0) {
        close(fd); shm_unlink(posixName.c_str()); return false;
    }
    void* memory = mmap(nullptr, kInspectorMappingBytes, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (memory == MAP_FAILED) {
        close(fd); shm_unlink(posixName.c_str()); return false;
    }
    inspectorSharedMemoryFd_ = fd;
#endif
    inspectorMappedMemory_ = memory;
    inspectorMappedSize_ = kInspectorMappingBytes;
    // Newly-created pagefile/shm mappings are zero-initialized by the OS.
    return true;
}

void PcsxRedux::detachInspectorMapping() {
#ifdef _WIN32
    if (inspectorMappedMemory_) UnmapViewOfFile(inspectorMappedMemory_);
    if (inspectorMappingHandle_) CloseHandle(static_cast<HANDLE>(inspectorMappingHandle_));
    inspectorMappingHandle_ = nullptr;
#else
    if (inspectorMappedMemory_) munmap(inspectorMappedMemory_, inspectorMappedSize_);
    if (inspectorSharedMemoryFd_ >= 0) close(inspectorSharedMemoryFd_);
    inspectorSharedMemoryFd_ = -1;
    if (processId_ != 0) shm_unlink(("/" + inspectorMappingName(processId_)).c_str());
#endif
    inspectorMappedMemory_ = nullptr;
    inspectorMappedSize_ = 0;
    inspectorSequence_ = 0;
}

bool PcsxRedux::writeInspectorGlobal(int index, std::uint32_t value) {
    if (!inspectorMappedMemory_) return false;
    switch (index) {
        case 37: case 38: case 39: case 40: case 41: case 42: case 119: break;
        default: return false;
    }
    auto* block = static_cast<InspectorSharedBlock*>(inspectorMappedMemory_);
    const std::uint32_t sequence = atomicLoad(block->writeSequence);
    const std::uint32_t acknowledged = atomicLoad(block->writeAckSequence);
    if (sequence != acknowledged) return false;
    block->writeGlobalIndex = static_cast<std::uint32_t>(index);
    block->writeGlobalValue = value;
    atomicStore(block->writeSequence, sequence + 1U);
    return true;
}

bool PcsxRedux::setInspectorGlobalHold(int index, bool enabled, std::uint32_t value) {
    if (!inspectorMappedMemory_) return false;
    int slot = -1;
    switch (index) {
        case 37: slot = 0; break; case 38: slot = 1; break; case 39: slot = 2; break;
        case 40: slot = 3; break; case 41: slot = 4; break; case 42: slot = 5; break;
        case 119: slot = 6; break;
        default: return false;
    }
    auto* block = static_cast<InspectorSharedBlock*>(inspectorMappedMemory_);
    atomicStore(block->cameraHoldValues[slot], value);
    const std::uint32_t bit = 1U << static_cast<unsigned>(slot);
    const std::uint32_t mask = atomicLoad(block->cameraHoldMask);
    atomicStore(block->cameraHoldMask, enabled ? (mask | bit) : (mask & ~bit));
    return true;
}

bool PcsxRedux::readInspectorData(std::string& payload) {
    if (!inspectorMappedMemory_) return false;
    auto* block = static_cast<InspectorSharedBlock*>(inspectorMappedMemory_);
    for (int attempt = 0; attempt < 4; ++attempt) {
        const std::uint32_t before = atomicLoad(block->sequence);
        if (before == 0U || (before & 1U) != 0U || before == inspectorSequence_) return false;
        const void* terminator = std::memchr(block->payload, '\0', kInspectorPayloadBytes);
        if (!terminator) return false;
        const auto length = static_cast<const char*>(terminator) - block->payload;
        std::string next(block->payload, static_cast<std::size_t>(length));
        const std::uint32_t after = atomicLoad(block->sequence);
        if (before == after && (after & 1U) == 0U) {
            inspectorSequence_ = after;
            payload = std::move(next);
            return true;
        }
    }
    return false;
}

bool PcsxRedux::setPad(int port, std::uint16_t buttons) {
    if (port < 0 || port > 1 || !attachDisplay()) return false;
    auto* header = static_cast<SharedDisplayHeader*>(mappedMemory_);
    atomicStore(header->hostPads[port], buttons);
    return true;
}

void PcsxRedux::setHostInputEnabled(bool enabled) {
    if (!attachDisplay()) return;
    auto* header = static_cast<SharedDisplayHeader*>(mappedMemory_);
    atomicStore(header->hostInput, enabled ? 1U : 0U);
}

} // namespace CrashEdit
