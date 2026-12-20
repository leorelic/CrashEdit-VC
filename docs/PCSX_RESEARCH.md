# PCSX-Redux / Play Tab Research

**Project:** CrashEdit-VC  
**Research origin checkpoint:** `f22f5b62347b0003c587bdb22e7530b869abfb09` (`cpp-port-foundation`)  
**Current Playtest foundation checkpoint:** [`807d8e9`](https://github.com/leorelic/CrashEdit-VC/commit/807d8e9748077f1932ba9912cdea0ee13dfaec4f) (`cpp-port-foundation`, user-tested 2026-12-18)  
**Scope:** Investigate an optional in-app Play/debugging workflow using PCSX-Redux. This document does not authorize unrelated changes or changes to Camera Extras.

## 1. Goal

Add a Play workflow to CrashEdit-VC that can:

- Launch a PS1 game using an external PCSX-Redux executable.
- Display the running game inside CrashEdit-VC rather than requiring the user to interact with a separate emulator window.
- Send controller input from CrashEdit-VC to the emulator.
- Communicate with the emulator for memory inspection, writes, breakpoints, pause/resume, and other debugging operations.
- Eventually use game-specific Crash debugging helpers to inspect loaded Zones/chunks, objects, globals, and Camera-related runtime state.
- Provide a foundation for testing level-data changes while the game is running.

The emulator should remain a separate program/process. Do not link PCSX-Redux source or libraries into CrashEdit-VC as the initial approach.

## 2. Main finding: PCSX-Redux already supports a host-owned display

PCSX-Redux has a shared-memory display mode specifically intended to let a host application show the running game in its own window.

Relevant upstream source:

- [shmdisplay.h](https://github.com/pcsx-redux/pcsx-redux/blob/main/src/core/shmdisplay.h)
- [shmdisplay.cc](https://github.com/pcsx-redux/pcsx-redux/blob/main/src/core/shmdisplay.cc)

The mode is enabled with `-shmdisplay`. The implementation publishes the emulated display through a shared-memory block named using the process ID (currently `pcsx-redux-display-<pid>`).

The shared-memory structure includes:

- A header and version/layout metadata.
- A 1024 × 512, 16-bit VRAM image at the declared VRAM offset (the source currently defines the offset as 4096 bytes).
- Display rectangle metadata: X, Y, width and height.
- Display mode metadata, including 24-bit depth and whether the display is enabled.
- A frame counter and sequence counter. The sequence counter allows a reader to detect a frame being written while it copies the shared data.
- Host-to-emulator controller input fields, including pad state and support for additional device/input information in the current structure version.

The emulator subscribes to GPU VSync and publishes updated VRAM/display state.

### Consequence for CrashEdit-VC

A first implementation should not attempt to embed PCSX-Redux's SDL window or reparent its native window. Instead:

1. Launch PCSX-Redux as a separate process with shared display enabled.
2. Open/map its shared-memory block from CrashEdit-VC.
3. Copy a coherent VRAM frame using the sequence-counter protocol.
4. Render the PS1 display in CrashEdit-VC's Play view using the published display rectangle and display mode.
5. Write controller state back through the shared-memory input fields.

This is a much cleaner cross-platform integration boundary than native-window embedding. The shared-memory implementation contains Windows and POSIX-specific paths; actual Windows, Linux and macOS builds/runtime behavior still need to be tested before claiming full platform support.

**Important rendering caveat:** the shared block contains VRAM plus display metadata, not necessarily a pre-rendered host framebuffer. CrashEdit-VC must correctly present the selected display area and handle 15/16-bit versus 24-bit display modes, scaling, interlace and other GPU display details. Validate the first prototype against real game output.

## 3. Debugging and memory access already available

Relevant upstream source:

- [pcsxlua.cc](https://github.com/pcsx-redux/pcsx-redux/blob/main/src/core/pcsxlua.cc)
- [commandline.cc](https://github.com/pcsx-redux/pcsx-redux/blob/main/src/core/commandline.cc)
- [web-server.cc](https://github.com/pcsx-redux/pcsx-redux/blob/main/src/core/web-server.cc)

### 3.1 Lua API

Source inspection found existing Lua bindings for facilities including:

- Direct memory access helpers, including `getMemPtr()` and `getMemoryAsFile()`.
- CPU register inspection and modification, including `getRegisters()`, `setPC()` and `setGPR()`.
- Breakpoint creation/enabling/disabling.
- Emulator pause/resume and reset operations.
- Cache invalidation.
- Screenshot capture and VRAM access.

The command-line parser supports:

- `-dofile <path.lua>` to load Lua files at startup (repeatable).
- `-exec <code>` to execute Lua code.
- `-debugger` to enable debugger functionality.
- `-interpreter` to select the interpreter CPU path.

Breakpoint behavior and other debugging requirements must be tested with both interpreter and dynarec modes. Do not assume every debugger feature behaves identically in both.

### 3.2 Web API

PCSX-Redux also has an HTTP Web API. Source inspection identified routes for:

- Raw CPU RAM access at `/api/v1/cpu/ram/raw`.
- Execution-flow controls at `/api/v1/execution-flow`.
- CPU cache operations at `/api/v1/cpu/cache`.

The exact HTTP methods, request/response payloads, port selection, startup flags and error behavior must be rechecked directly in `web-server.cc` before implementing a client. Do not guess endpoint schemas.

### 3.3 Proposed division of responsibilities

Use shared memory for high-frequency display and controller input. Use the Web API and/or Lua for lower-frequency debugger commands and structured game-specific inspection.

Initial architecture:

```text
CrashEdit-VC
  |-- shared memory: display frames + controller input
  |
  |-- HTTP/Web API: memory, execution control, debugger commands
  |
  v
PCSX-Redux (separate process)
  |-- PS1 CPU / RAM / GPU
  |-- Lua startup script(s)
  v
Crash game runtime
```

If the built-in Web API is insufficient for a particular operation, investigate the Lua-to-host integration/custom handler facilities before modifying PCSX-Redux itself.

## 4. Reusing Crash-specific debugger functionality

The existing CrashEdit-HDBG Lua script is a valuable reference and potential source for game-specific debugging logic. It already contains features such as:

- Chunk load/unload monitoring and chunk information.
- Chunk viewer functionality.
- Game Object inspection, including object lists, GOOL names, spawn IDs and states.
- Global-variable inspection.
- Free-camera controls.
- Memory helpers and controller inspection.
- Boot-level selection by writing the game's boot-level variable.

The script was written for a Lua 5.3 environment and uses operators such as `>>`, `<<`, `&`, `|` and `//`. PCSX-Redux uses a LuaJIT/Lua 5.1-derived environment, so these constructs and any other API differences must be adapted. Do not copy the script wholesale and assume compatibility.

Recommended structure for any adapted debugger:

1. **Crash/game layer:** game-version addresses, object/chunk structures, game-specific logic.
2. **PCSX adapter layer:** memory reads/writes, registers, breakpoints, pause/resume and emulator-specific callbacks.
3. **CrashEdit-VC client layer:** structured commands and display of results.

Keep game-version address tables separate. Existing Crash 2 address sets in the HDBG script include NTSC and PAL variants; never silently use one region's addresses for another.

Before adapting or redistributing script code, inspect the exact script's license/provenance and preserve applicable notices. PCSX-HDBG's repository is GPL-3.0-or-later; do not assume every separate script or dependency has the same license without checking it.

## 5. Launching Crash 2 and loading NSF/NSD data

NSF/NSD files are level/game data, not a complete PS1 executable. Running a level requires the Crash game runtime and an appropriate boot path.

A possible first experiment is to let the user provide the Crash 2 PS1 executable alongside CrashEdit-VC. Candidate recognizable names discussed:

- `psx.exe` (this is a PS1 executable filename, not a Windows program).
- `SCES_009.67` (PAL candidate).
- `SCUS_941.54` (NTSC candidate).

These names and the actual boot requirements must be validated against PCSX-Redux and the game. Do not assume that copying NSF/NSD files beside the executable is enough.

Proposed safe staging strategy:

1. Create a temporary, isolated launch directory.
2. Copy the user-provided executable and required game data into that directory.
3. Stage NSF/NSD files under the expected game directory/slot layout (the proposed S0–S3 arrangement is still to be verified).
4. Launch PCSX-Redux against the staged files.
5. If direct executable boot does not locate the level data, investigate the game's expected filesystem/boot layout and only then consider a temporary BIN/CUE or another supported boot method.
6. Never overwrite or modify the user's original game files. Keep generated files and logs isolated and disposable.

The first milestone is simply to boot a legally supplied game executable and reach a known level. Do not begin live level replacement until the boot and memory-inspection path is reliable.

## 6. Live level-data editing: staged, conservative approach

PCSX-Redux provides low-level memory access, but that does not make arbitrary live level replacement safe. The game has its own allocation, pointer, object and chunk lifecycle.

Recommended stages:

1. **Read-only observation:** identify the currently loaded Zone/chunk, its memory range, pointers and associated objects.
2. **In-place edits:** test a small data change that preserves the existing structure and allocation size.
3. **Lifecycle tracing:** use chunk load/unload hooks and breakpoints to understand when data is allocated, referenced, replaced and freed.
4. **Controlled reload:** identify whether the game can reload a Zone/chunk through its normal routines.
5. **Replacement experiments:** only after the loader and allocator behavior are understood, investigate supplying modified data or replacing a chunk.

Do not overwrite a live allocation with a larger/different structure without understanding all pointers and allocator bookkeeping. Cache invalidation is relevant when modifying executable code; do not assume it is required for ordinary data writes.

## 7. PCSX-Redux distribution and licensing considerations

PCSX-Redux's repository declares **GPL-2.0**. Its source and distribution obligations must be respected if CrashEdit-VC downloads or redistributes its binaries.

Practical direction:

- Keep PCSX-Redux as a separate executable in an isolated `/emu/pcsx-redux` directory.
- Do not statically or dynamically link its code into CrashEdit-VC as the initial design.
- Treat the emulator as an independent process communicating through documented OS interfaces (shared memory and HTTP).
- CrashEdit-VC exposes **Download Emulator/debugger** in the **Help** menu, immediately above **About**. It opens a dedicated installer window, downloads the pinned platform artifact, extracts/installs it into the separate `emu/pcsx-redux` directory, and removes the downloaded archive after successful installation. The installer stages extraction before replacing an existing install; on extraction failure it keeps the downloaded archive for diagnosis and leaves the previous install in place. PCSX-Redux remains a separate process/program.
- Pinned artifacts supplied for this integration:
  - **Windows x64** — PCSX-Redux nightly 34717 (2026-12-17.44), ZIP: [Download](https://distrib.app/storage/assets/cf4/02a/eba/2903069c64714d3710d8ca10352889b0b6b2dfe03935d819ca8f016/pcsx-redux-nightly-34717.20261217.44-x64.zip)
  - **Linux x86_64** — build 1c46c820, ZIP: [Download](https://distrib.app/storage/assets/742/c16/93f/f13e9f905b3fcf8aace0d052a478407ce1e8fc8675c7bb371392aea/PCSX-Redux-1c46c820-linux-x86_64.zip)
  - **macOS ARM64** — build 2eae0d0a, DMG: [Download](https://distrib.app/storage/assets/ed7/13f/ef7/57cf0e58b3996134a48afd7673346b06ebbb7733f368325132a3e42/PCSX-Redux-2eae0d0a-Arm.dmg)
- These are intentionally pinned artifact URLs rather than rolling distribution pages. Update them only when deliberately selecting and validating replacement builds.
- Installer implementation uses the system `curl` command for downloads, PowerShell `Expand-Archive` on Windows, `unzip` on Linux, and `hdiutil`/`ditto` on macOS. Windows subprocesses are launched with `CREATE_NO_WINDOW`, avoiding visible Command Prompt/PowerShell windows. The installer window shows an in-app indeterminate activity bar while work is active; byte-level download percentage and extraction percentage remain future work. It verifies that the extracted package contains the expected `pcsx-redux` executable before replacing the current installation.
- If distributing emulator binaries, include the required license notices and provide corresponding source or another GPL-compliant source-access method. Audit `LICENSES.md` and third-party components; do not assume every component is GPL-2.0.
- Mere aggregation of independent programs is different from incorporating emulator code into CrashEdit-VC, but the exact legal treatment depends on the implementation and distribution. This is a technical licensing assessment, not legal advice.

A source fork is not currently necessary. Revisit it only if experiments establish that existing shared-memory, Web API and Lua facilities cannot provide a required capability. If a fork becomes necessary, keep it as a separate project/build and preserve its license obligations.

## 8. Implementation roadmap and current status

**Current major user-confirmed Playtest milestone:** [`1177c99`](https://github.com/leorelic/CrashEdit-VC/commit/1177c990f9542b2f2baad1e00896a0a5cd9b819c) (`cpp-port-foundation`, 2026-12-20). The full tested Playtest workflow now includes successful Crash 2 PAL level boot with Dynarec/OpenGL, correct 4:3 presentation, configurable per-control keyboard/gamepad bindings (one selected device per PS1 control), keyboard/gamepad auto-mapping with device selection, gameplay keyboard focus that prevents ImGui navigation interference, working Pause/Resume, Reset and audio volume controls. The earlier [`807d8e9`](https://github.com/leorelic/CrashEdit-VC/commit/807d8e9748077f1932ba9912cdea0ee13dfaec4f) remains the docked Play launch/display foundation checkpoint, and [`1db5d1a`](https://github.com/leorelic/CrashEdit-VC/commit/1db5d1aacba32096afc5d3b23389e277035d835e) records the Dynarec/OpenGL Crash 2 PAL boot milestone. Remaining work includes debugger communication, live editing, NTSC validation and broader platform runtime testing.

### Phase 0 — verify the environment

- [x] Select PCSX-Redux as the separate-process emulator backend and establish the shared-display integration approach.
- [x] Identify the pinned Windows x64, Linux x86_64 and macOS ARM64 emulator packages and the platform-specific executable layout.
- [ ] Verify the exact shared-memory ABI against the precise upstream revision contained in each downloaded platform package.
- [ ] Verify Web API startup/configuration and exact endpoint schemas before implementing a client.
- [ ] Complete runtime validation on Linux and macOS; a successful application CI build alone does not establish emulator runtime compatibility.

### Phase 1 — emulator integration prototype

- [x] Launch PCSX-Redux as a separate process with shared display enabled.
- [x] Read the shared display from CrashEdit-VC and present the emulator output in the application.
- [x] Keep frame polling and texture updates independent of whether the Play dock tab is currently visible/active.
- [x] Validate controller input transfer and expose configurable per-control keyboard/gamepad bindings; each PS1 control has one selected device binding, with keyboard/gamepad auto-mapping and device selection.
- [ ] Validate display modes beyond the currently tested Crash 2 output, including 24-bit and interlaced modes.
- [ ] Complete standalone protocol/ABI tests and stale mapping/crash recovery tests.

### Phase 2 — CrashEdit-VC Playtest foundation

- [x] Add the docked Play window beside the 3D Zone Editor.
- [x] Keep the emulator display embedded in the CrashEdit-VC workspace; do not rely on a separate PCSX desktop window.
- [x] Launch the emulator without requiring the Extra Tools Installer window to be open. The startup executable is resolved independently of installer UI activity.
- [x] Add Play/Stop process lifecycle handling and cleanup when the emulator is stopped or exits.
- [x] Stage the selected Crash 2 PS-X executable and the currently opened NSF/NSD in an isolated temporary directory without modifying the source files.
- [x] Generate the temporary BIN/CUE image and `SYSTEM.CNF` using the separately installed mkpsxiso tool.
- [x] Launch PCSX-Redux against the generated CUE with shared display enabled.
- [x] Capture emulator output for the in-app Diagnostics view.
- [x] Install PCSX-Redux and mkpsxiso through the separate Extra Tools Installer; keep both tools outside the CrashEdit-VC build dependency/package.
- [ ] Add trustworthy checksum/signature verification where the publishers provide verifiable metadata.
- [ ] Finish installer upgrade/retry/failure-path testing on Windows, Linux and macOS.
- [ ] Validate the complete Playtest workflow on Linux and macOS, not just application compilation.
- [x] Add configurable keyboard and gamepad input mapping in the Play view, including persisted per-control device/code bindings and device-specific auto-mapping. (User-confirmed at `1177c99`.)
- [x] Add Play toolbar controls for Pause/Resume, Reset and audio volume. (User-confirmed at `1177c99`.)
- [ ] Add robust recovery for unexpected process or shared-memory failures.

**Playtest acceptance boundary:** `1177c99` is the user-confirmed major milestone for the currently tested Windows/Crash 2 PAL workflow: docked in-app display, successful PAL level boot with Dynarec/OpenGL, correct 4:3 presentation, configurable per-control keyboard/gamepad bindings and auto-mapping, gameplay keyboard focus, Pause/Resume, Reset and audio volume. This does not establish debugger communication, live editing, NTSC support, or runtime compatibility on every OS.

### Phase 3 — Crash 2 boot and level selection

- [x] Validate the tested Crash 2 PAL executable/boot path with user-supplied game files.
- [x] Generate and boot the temporary BIN/CUE image with the selected Crash 2 PAL level data.
- [x] Select and boot the requested Crash 2 PAL level reliably from the currently opened NSF/NSD.
- [x] Patch the boot-level byte into the staged PS-X executable before boot, avoiding interpreter-only breakpoints.
- [x] Run the tested Playtest configuration with Dynarec and the OpenGL GPU renderer.
- [ ] Verify NTSC and PAL paths independently; NTSC remains untested.
- [ ] Record additional tested executables, regions and NSF/NSD samples as coverage expands.

**User-confirmed 2026-12-19:** the current build still boots the selected Crash 2 PAL level after switching to Dynarec and enabling `-openglgpu`. Checkpoint: [`1db5d1a`](https://github.com/leorelic/CrashEdit-VC/commit/1db5d1aacba32096afc5d3b23389e277035d835e).

### Phase 4 — debugger communication and read-only inspection

- [ ] Implement a small PCSX-Redux client for the verified Web API and/or Lua bridge.
- [ ] Add RAM read access and pause/resume.
- [ ] Add memory writes only after read-only address validation and explicit safety boundaries.
- [ ] Add register and breakpoint operations where the supported API allows them.
- [ ] Adapt only the minimum required CrashEdit-HDBG helpers; verify script provenance/license and LuaJIT compatibility first.
- [ ] Identify loaded Zone/chunk addresses, object relationships and relevant game globals.
- [ ] Keep Crash 2 game-specific offsets/version data outside generic emulator transport code.

### Phase 5 — safe live-edit experiments

- [ ] Demonstrate one same-size in-place data edit against a known loaded resource.
- [ ] Confirm the visual/game result and restoration behavior.
- [ ] Trace normal chunk/Zone reload and allocation lifecycles.
- [ ] Only then plan controlled replacement of larger/different level data.

## 9. Scope guardrails

- This work is limited to the Play/emulator/debugger feature and its documentation.
- Do not alter Camera Extras, regular Camera path editing, NSF parsing, or other unrelated editor systems as part of the initial Play integration.
- Do not merge PCSX-Redux source into CrashEdit-VC.
- Do not begin broad live-level editing before read-only memory inspection and safe in-place tests work.
- Do not claim Windows/Linux/macOS support until each platform's actual build and shared-memory behavior has been tested.
- Do not claim a successful game boot until tested with a real, user-provided executable and matching data.

**Current decision:** PCSX-Redux remains the selected separate-process backend. The docked in-app display foundation is user-confirmed at `807d8e9`; successful Crash 2 PAL level boot with Dynarec and OpenGL is user-confirmed at `1db5d1a`. The immediate UI priorities are correcting the PS1 display's aspect ratio and implementing configurable keyboard/gamepad mappings. Verified debugger communication and read-only runtime inspection follow.


## 10. Revised Play boot design: direct PS-X EXE + temporary host directory

The proposed first runtime workflow is now:

1. The user places a legally obtained Crash 2 PS-X executable beside the CrashEdit-VC application (or in a clearly documented game-runtime folder).
2. The user opens an NSF/NSD in CrashEdit-VC and presses **Play**.
3. CrashEdit-VC creates/recreates an isolated `temp/disc/` directory under the application data/root directory.
4. It stages a copy of the selected NSF and NSD there, along with any required companion files discovered by inspection/testing.
5. PCSX-Redux is launched directly against the staged PS-X EXE. An ISO/BIN/CUE is not a prerequisite for this direct-executable boot path.
6. The Crash-specific boot-level debugger script selects the staged level data once the game has initialized.

### Important distinction: direct EXE boot versus game data access

PCSX-Redux direct PS-X EXE loading bypasses the need to build a disc image merely to start the executable. It does **not** by itself guarantee that the game can read arbitrary files from a host directory. The proposed `temp/disc/` is a host-side staging directory, not automatically a PS1 filesystem.

PCSX-Redux's PC-drive facility (CLI options reported as `-pcdrv` and `-pcdrvbase`) may expose a host directory to the emulated system, but its exact guest interface and compatibility with Crash 2's loader must be verified. Do not assume Crash 2 can read NSF/NSD through it without evidence. If it cannot, the game-specific loader path or another supported data injection mechanism must be established before claiming the staged files are usable.

### Safety and implementation requirements

- Never modify the user's original PS-X EXE, NSF or NSD.
- Recreate only the dedicated temporary staging directory; never recursively delete a user-selected directory.
- Copy files rather than moving them. Preserve filenames and pair the NSF/NSD using the editor's actual loaded paths.
- Validate the selected game executable and required NSF/NSD before launching.
- Keep NTSC and PAL executable selection explicit; do not silently mix region-specific addresses or boot scripts.
- Do not invent the expected NSF/NSD filenames, directory hierarchy, or companion-file set. Determine them from the Crash 2 loader and sample data.
- Pass paths to PCSX-Redux using safely quoted/constructed process arguments; do not build a shell command string from user-controlled paths.
- A failed staging or launch operation must leave the original source files untouched and report which step failed.
- Keep generated staging data isolated under `temp/disc/`; make cleanup predictable and limited to that generated directory.

### Revised first implementation milestone

Implement the safe staging and direct-EXE launch plumbing first, while keeping the emulator's docked display and shared-memory rendering as separate work. Verify the actual PCSX-Redux direct-EXE CLI option against the installed build. Then test whether Crash 2 can access the staged level data through PC-drive or its native loader. Until that is proven, label the workflow as an executable boot/staging prototype rather than a working level boot.

## 11. Folder staging layout for Crash 2 Play

The user has chosen to retain a host-folder staging experiment instead of generating an ISO at this stage. The generated structure is:

```
temp/
└── disc/
    ├── PSX.EXE
    └── S0/
        ├── <opened-level>.NSF
        └── <opened-level>.NSD
```

- The source executable is selected explicitly by region: `SCUS_941.54` for NTSC or `SCES_009.67` for PAL, then copied to the canonical staged name `PSX.EXE`.
- The selected NSF/NSD are serialized from the editor's current in-memory state and copied into `S0/`; originals are not moved or overwritten.
- `KDAT.DAT` and `WARPSCUS.BIN` are optional original-disc files and are deliberately not included in the initial required set.
- PCSX-Redux is asked to load the staged PS-X EXE directly and expose the staging directory through its PC-drive option. This is an experiment: direct EXE loading is distinct from CD-ROM emulation, and it remains unverified that Crash 2's native loader can find its NSF/NSD through PC-drive.
- The original CrashEdit playtest implementation built a CD image with the NSF/NSD under `S0/`, the executable at disc root, and optional files under `S0/` and `S3/`. It also patched the copied NSD using the opened NSF before image creation. The current C++ prototype does not yet reproduce that NSD index/hash/entity-count patching step; this is a known gap to address before claiming the level boot path is complete.
- The debugger boot-level script/injection is also not yet connected. The current milestone is staging + direct executable launch + shared display. A successful emulator process launch does not prove that the selected level has booted.

If the folder-backed PC-drive experiment cannot satisfy Crash 2's CD-ROM file access, the next fallback is a temporary ISO/BIN image generated from this same staging tree. Do not silently switch to ISO generation; keep it as a deliberate fallback after the folder test.


## 12. Temporary BIN/CUE Play implementation with an external builder

The Play workflow creates a temporary PlayStation BIN/CUE image because Crash 2 expects CD-ROM access. This BIN/CUE implementation supersedes the earlier direct-EXE/PC-drive experiments in sections 10–11. **mkpsxiso is not a CrashEdit-VC build dependency and is not included in CrashEdit-VC source checkouts, build outputs, installers, or CI artifacts.**

When Play is pressed, CrashEdit-VC:

1. Recreates the isolated `temp/disc/` staging directory.
2. Copies the selected regional Crash 2 PS-X executable into the disc root (`SCES_009.67` for PAL or `SCUS_941.54` for NTSC).
3. Serializes the currently edited NSF and NSD into `S0/`.
4. Generates `SYSTEM.CNF` with a BOOT entry pointing at the staged regional executable.
5. Generates an mkpsxiso XML project.
6. Invokes a separately installed mkpsxiso executable to create `CrashEdit-Temp.bin` and `CrashEdit-Temp.cue`.
7. Launches PCSX-Redux with `-iso <cue-file>`, `-shmdisplay` and `-run`.

### Installing mkpsxiso separately

The **Extra Tools Installer** window has a dedicated **Download mkpsxiso** button. It downloads and extracts the matching prebuilt archive automatically so the executable is located here:

- Windows: `emu/mkpsxiso/mkpsxiso.exe`
- Linux: `emu/mkpsxiso/mkpsxiso`
- macOS: `emu/mkpsxiso/mkpsxiso`

The v2.30 release provides prebuilt archives for all three platforms:

- Windows x64: `mkpsxiso-2.30-win64.zip`
- Linux: `mkpsxiso-2.30-Linux.zip`
- macOS: `mkpsxiso-2.30-Darwin.zip`

If the executable is missing, Play reports the expected path and directs the user to the download window. The application does not fetch, build, or redistribute the third-party program.

### Licensing and project boundary

mkpsxiso v2.30 is licensed under **GNU GPL-2.0**. Its upstream project is maintained by Lameguy64 and contributors. The release archive contains the compiled tool; the corresponding source and license remain available from the upstream project.

CrashEdit-VC's CMake configuration has been restored to the pre-mkpsxiso arrangement (CMake 3.24 minimum). There is no FetchContent entry, target dependency, post-build copy, install rule, or CI packaging step for mkpsxiso. CrashEdit-VC only contains its own integration code that launches a user-installed external executable. No mkpsxiso source or binary is incorporated into the MIT-licensed application package.

### Remaining Play limitations

No Sony license-sector data is supplied. The generated image can be used by emulators, but the authentic regional Sony license/startup screen remains separate work. The generated image's ability to boot Crash 2 and the game's ability to locate the staged NSF/NSD still require runtime testing. NSD index patching and debugger boot-level injection remain unimplemented.


## 13. PCSX-Redux host display and process-launch investigation

The current C++ launcher passes `-no-ui -shmdisplay -iso <cue> -run`. This was a poor choice for a host-integrated frontend: the official PCSX-Redux command-line documentation says `-no-ui` disables the graphical interface and selects a text interface. It also implies `-stdout` and `-lua_stdout`. This explains why the launched process presents as a command/terminal application rather than the normal graphical frontend.

PCSX-Redux added `-shmdisplay` specifically to share its emulated display and controller input with a host application. This is the intended integration path; do not replace it with native-window embedding without first validating the shared-memory implementation. The current CrashEdit-VC reader assumes a named mapping `pcsx-redux-display-<pid>`, magic `PXSD`, a fixed 4096-byte VRAM offset, and a version-2 header. Those assumptions must be checked against the exact upstream PCSX-Redux source revision used by each downloaded platform build. A process launching successfully is not evidence that the mapping name, ABI, or frame data are correct.

### Verification status and remaining work

- **User-tested at `807d8e9`:** PCSX-Redux launches and its shared display appears inside the docked CrashEdit-VC Play window. The Extra Tools Installer window can remain closed; it is not required to initialize the emulator path or display.
- **Still open:** inspect upstream PCSX-Redux's `-shmdisplay` implementation and compare the exact mapping name, header fields, versioning, synchronization, and pixel format with `src/emu/pcsx_redux.cpp`.
- **Still open:** verify that the installed Windows/Linux/macOS binaries all contain the same shared-display ABI. The pinned platform download artifacts are not obviously the same upstream revision.
- Keep emulator stdout/stderr redirected to the temporary log and drain it into CrashEdit-VC Diagnostics. Do not rely on a visible terminal window for logs.
- Continue testing hidden-process/launcher behavior on each OS, but do not reopen the already user-confirmed docked-window placement issue without a reproducible regression.
- Keep the final Play surface inside CrashEdit-VC. A separate PCSX-Redux desktop window is not the intended integration.

Official references:
- [PCSX-Redux command-line flags](https://pcsx-redux.consoledev.net/cli_flags/)
- [PCSX-Redux source repository](https://github.com/grumpycoders/pcsx-redux)
- Upstream changelog records the `embed-shm` work as adding `-shmdisplay` to share display and pads with a host app.


### Windows launcher versus emulator executable

The upstream Windows packaging pipeline renames the runtime-checking wrapper to `pcsx-redux.exe` and keeps the actual emulator binary as `pcsx-redux.main`. CrashEdit-VC should prefer `pcsx-redux.main` when launching on Windows, falling back to the wrapper only for older archives that do not contain the main binary. This avoids delegating process creation to the wrapper, which can otherwise defeat the host's hidden-console and stdout/stderr redirection setup. Upstream packaging evidence: [PCSX-Redux Azure pipeline](https://github.com/grumpycoders/pcsx-redux/blob/main/azure-pipelines.yml).


## 14. Playtest foundation checkpoint — 2026-12-18

**User-confirmed checkpoint:** [`807d8e9`](https://github.com/leorelic/CrashEdit-VC/commit/807d8e9748077f1932ba9912cdea0ee13dfaec4f) on `cpp-port-foundation`.

The user tested the build and confirmed that the Play button now works as intended. PCSX-Redux launches and its display is shown inside CrashEdit-VC's docked Play window beside the 3D Zone Editor. Crucially, the display works with the Extra Tools Installer window closed; opening that installer is no longer required to initialize the emulator path/display.

The checkpoint includes the startup executable-resolution fix: the emulator executable is resolved during application startup rather than being populated as a side effect of opening the installer. On Windows, the launcher prefers `pcsx-redux.main` and falls back to `pcsx-redux.exe` when needed. The Play display polling/texture update is also independent of the Play window's active-tab visibility, and the Play window is submitted after the other docked editor panels so it retains its intended dock placement.

The working Playtest path at this checkpoint includes the temporary game-data staging/BIN-CUE generation path, external mkpsxiso invocation, PCSX-Redux process launch with shared display, in-app display presentation, and Play/Stop lifecycle/cleanup.

**What this checkpoint proves:** the user-confirmed Play button and in-app emulator display foundation work in the tested build, without the Extra Tools Installer window being open.

**What it does not yet prove:** successful boot into the selected Crash 2 level; correct NSD index/hash/entity-count patching; boot-level selection through an adapted debugger script; controller input; debugger/Web API integration; safe live memory editing; or runtime compatibility on every OS. Keep these as explicit follow-up milestones. Do not infer a successful level boot merely from PCSX-Redux launching or showing its display.



## 15. User-tested Crash 2 PAL boot with Dynarec and OpenGL — 2026-12-19

**User-confirmed checkpoint:** [`1db5d1a`](https://github.com/leorelic/CrashEdit-VC/commit/1db5d1aacba32096afc5d3b23389e277035d835e) on `cpp-port-foundation`.

The user confirmed that the selected Crash 2 PAL level continues to boot after the Playtest launcher was changed to use Dynarec and PCSX-Redux's OpenGL GPU renderer. The boot-level byte is patched into the staged PS-X executable before the emulator starts, removing the need for the interpreter-only execution breakpoint used during diagnosis.

**Proven in the tested build:** selected Crash 2 PAL level boot, Dynarec CPU execution, OpenGL GPU renderer, and the existing docked shared-display Play window.

**Next Playtest priorities:**
- Correct PS1 display aspect ratio/pixel-aspect presentation in the embedded Play viewport.
- Add configurable keyboard-to-PS1-pad bindings.
- Add configurable gamepad-to-PS1-pad bindings, including device selection and persisted mappings.
- Validate the shared-memory input protocol and focus/capture/release behavior.

NTSC boot, other display modes, debugger communication, and Linux/macOS runtime validation remain unverified.


## Major milestone — complete Playtest controls and input workflow (2026-12-20)

**User-confirmed working as intended.**

**Major milestone:** [`1177c99`](https://github.com/leorelic/CrashEdit-VC/commit/1177c990f9542b2f2baad1e00896a0a5cd9b819c) on `cpp-port-foundation`.

This milestone completes the current Playtest foundation/control pass. Building on the docked Play window (`807d8e9`) and successful Crash 2 PAL Dynarec/OpenGL boot (`1db5d1a`), the user confirmed the complete tested workflow:

- Correct 4:3 game presentation in the docked Play window.
- Per-control PS1 pad bindings: each control has one selected binding, keyboard or gamepad, allowing a mixed setup without simultaneous duplicate keyboard/gamepad mappings for the same control.
- Auto-mapping with a device-selection step for keyboard or a detected standardized gamepad.
- Gameplay keyboard focus so gameplay keys do not navigate ImGui UI elements.
- Working Pause/Resume state and button label transition.
- Working Reset control.
- Working audio volume slider.

**Status:** major Playtest milestone, explicitly user-confirmed. This records the tested workflow; it does not claim complete debugger communication, live level editing, NTSC coverage, or cross-platform emulator runtime validation.

**Next Playtest phase:** implement and validate debugger-backed read-only runtime inspection, then proceed cautiously toward live-edit experiments after memory and resource lifecycle behavior are understood.
