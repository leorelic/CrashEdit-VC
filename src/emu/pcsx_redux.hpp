#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <deque>
#include <vector>

namespace CrashEdit {

struct PcsxReduxDisplayInfo {
    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;
    bool depth24 = false;
    bool enabled = false;
    std::uint32_t frame = 0;
};

class PcsxRedux {
public:
    PcsxRedux() = default;
    ~PcsxRedux();

    PcsxRedux(const PcsxRedux&) = delete;
    PcsxRedux& operator=(const PcsxRedux&) = delete;

    static bool buildDiscImage(const std::filesystem::path& builder, const std::filesystem::path& projectFile, std::string& error);
    bool launch(const std::filesystem::path& executable, const std::filesystem::path& cueFile, const std::filesystem::path& luaScript, std::string& error);
    std::vector<std::string> takeOutputLines();
    void stop();
    bool isRunning();

    // Returns false until the emulator has created a compatible shared display block.
    bool readDisplayFrame(PcsxReduxDisplayInfo& info, std::vector<std::uint16_t>& vram);

    // PS1 pad bits are active-low. A value of 0xffff means every button is released.
    bool setPad(int port, std::uint16_t buttons);
    void setHostInputEnabled(bool enabled);
    // Reads the latest live, in-memory Inspector payload published by the emulator Lua runtime.
    bool readInspectorData(std::string& payload);
    // Queue a raw 32-bit write to one of the monitored Crash 2 camera globals.
    bool writeInspectorGlobal(int index, std::uint32_t value);
    bool setInspectorGlobalHold(int index, bool enabled, std::uint32_t value);

private:
    bool attachDisplay();
    void detachDisplay();
    bool createInspectorMapping();
    void detachInspectorMapping();

    std::uint32_t processId_ = 0;
    std::filesystem::path outputLogPath_;
    std::uintmax_t outputLogOffset_ = 0;
    std::string outputLogPending_;
#ifdef _WIN32
    void* processHandle_ = nullptr;
    void* threadHandle_ = nullptr;
    void* mappingHandle_ = nullptr;
#else
    int processIdNative_ = -1;
    int sharedMemoryFd_ = -1;
#endif
    void* mappedMemory_ = nullptr;
    std::size_t mappedSize_ = 0;
#ifdef _WIN32
    void* inspectorMappingHandle_ = nullptr;
#else
    int inspectorSharedMemoryFd_ = -1;
#endif
    void* inspectorMappedMemory_ = nullptr;
    std::size_t inspectorMappedSize_ = 0;
    std::uint32_t inspectorSequence_ = 0;
};

} // namespace CrashEdit
