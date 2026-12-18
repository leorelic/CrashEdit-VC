cmake_minimum_required(VERSION 3.25)
project(CrashEdit VERSION 0.1.0 LANGUAGES CXX)

option(CRASHEDIT_BUILD_APP "Build the GLFW / Dear ImGui application" ON)
option(CRASHEDIT_BUILD_TESTS "Build CrashEdit format tests" ON)
option(CRASHEDIT_BUILD_SAMPLE_TESTS "Build tests that validate private real-game sample entries" OFF)
option(CRASHEDIT_WARNINGS_AS_ERRORS "Treat warnings as errors" OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CRASHEDIT_BUILD_APP)
    include(FetchContent)
    find_package(OpenGL REQUIRED)
    find_package(Threads REQUIRED)

    # mkpsxiso builds temporary PlayStation BIN/CUE images from an XML filesystem.
    FetchContent_Declare(
        mkpsxiso
        GIT_REPOSITORY https://github.com/Lameguy64/mkpsxiso.git
        GIT_TAG v2.30
        GIT_SHALLOW TRUE
        GIT_SUBMODULES_RECURSE TRUE
    )
    set(MKPSXISO_NO_LIBFLAC ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(mkpsxiso)

    # Dear ImGui's docking branch provides the dockspace API used by this editor.
    FetchContent_Declare(
        imgui
        GIT_REPOSITORY https://github.com/ocornut/imgui.git
        GIT_TAG docking
        GIT_SHALLOW TRUE
    )
    FetchContent_GetProperties(imgui)
    if(NOT imgui_POPULATED)
        FetchContent_Populate(imgui)
    endif()

    FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.4
        GIT_SHALLOW TRUE
    )
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(glfw)

    add_library(crashedit_imgui STATIC
        ${imgui_SOURCE_DIR}/imgui.cpp
        ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_tables.cpp
        ${imgui_SOURCE_DIR}/imgui_widgets.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
    )
    target_include_directories(crashedit_imgui PUBLIC
        ${imgui_SOURCE_DIR}
        ${imgui_SOURCE_DIR}/backends
    )
    target_link_libraries(crashedit_imgui PUBLIC glfw OpenGL::GL)

    # JetBrains Mono is the app's optional modern UI font and the code editor font.
    FetchContent_Declare(
        jetbrains_mono
        GIT_REPOSITORY https://github.com/JetBrains/JetBrainsMono.git
        GIT_TAG v2.304
        GIT_SHALLOW TRUE
    )
    FetchContent_GetProperties(jetbrains_mono)
    if(NOT jetbrains_mono_POPULATED)
        FetchContent_Populate(jetbrains_mono)
    endif()

    if(WIN32)
        set(CRASHEDIT_EXECUTABLE_TYPE WIN32)
    endif()
    add_executable(CrashEdit ${CRASHEDIT_EXECUTABLE_TYPE}
        src/main.cpp
        src/app/application.cpp
        src/emu/pcsx_redux.cpp
        src/core/workspace.cpp
        src/core/diagnostics.cpp
        src/core/file_save.cpp
        src/crash/formats/nsf/nsf_archive.cpp
        src/crash/formats/gool/gool_opcodes.cpp
        src/crash/formats/gool/gool_control_flow.cpp
        src/crash/formats/gool/gool_ir.cpp
        src/crash/formats/gool/gool_decompiler.cpp
        src/crash/formats/gool/gool_script.cpp
        src/crash/formats/nsd/nsd_file.cpp
        src/ui/editor_ui.cpp
        src/ui/gool_script_editor.cpp
        third_party/ImGuiColorTextEdit/TextEditor.cpp
    )
    target_include_directories(CrashEdit PRIVATE src third_party/ImGuiColorTextEdit)
    add_dependencies(CrashEdit mkpsxiso)\n    target_link_libraries(CrashEdit PRIVATE crashedit_imgui glfw OpenGL::GL Threads::Threads)
    if(WIN32)
        target_link_libraries(CrashEdit PRIVATE comdlg32 shell32)
    endif()

    if(MSVC)
        target_compile_options(CrashEdit PRIVATE /W4 /permissive-)
        if(CRASHEDIT_WARNINGS_AS_ERRORS)
            target_compile_options(CrashEdit PRIVATE /WX)
        endif()
    else()
        target_compile_options(CrashEdit PRIVATE -Wall -Wextra -Wpedantic)
        if(CRASHEDIT_WARNINGS_AS_ERRORS)
            target_compile_options(CrashEdit PRIVATE -Werror)
        endif()
    endif()

    add_custom_command(TARGET CrashEdit POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "$<TARGET_FILE:mkpsxiso>"
            "$<TARGET_FILE_DIR:CrashEdit>/$<TARGET_FILE_NAME:mkpsxiso>"
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:CrashEdit>/fonts"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${jetbrains_mono_SOURCE_DIR}/fonts/ttf/JetBrainsMono-Regular.ttf"
            "$<TARGET_FILE_DIR:CrashEdit>/fonts/JetBrainsMono-Regular.ttf"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${jetbrains_mono_SOURCE_DIR}/OFL.txt"
            "$<TARGET_FILE_DIR:CrashEdit>/fonts/JetBrainsMono-OFL.txt"
    )
    install(FILES
        "${jetbrains_mono_SOURCE_DIR}/fonts/ttf/JetBrainsMono-Regular.ttf"
        DESTINATION fonts
    )
    install(FILES "${jetbrains_mono_SOURCE_DIR}/OFL.txt" DESTINATION fonts)

    install(TARGETS CrashEdit RUNTIME DESTINATION . BUNDLE DESTINATION .)\n    install(TARGETS mkpsxiso RUNTIME DESTINATION .)
endif()


function(crash_edit_enable_test_assertions target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /UNDEBUG)
    else()
        target_compile_options(${target} PRIVATE -UNDEBUG)
    endif()
endfunction()

if(CRASHEDIT_BUILD_TESTS)
    enable_testing()
    add_executable(crashedit_nsf_tests
        tests/nsf_archive_tests.cpp
        src/crash/formats/nsf/nsf_archive.cpp
        src/crash/formats/gool/gool_opcodes.cpp
    )
    target_include_directories(crashedit_nsf_tests PRIVATE src)
    if(MSVC)
        target_compile_options(crashedit_nsf_tests PRIVATE /W4 /permissive-)
    else()
        target_compile_options(crashedit_nsf_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME nsf_archive_tests COMMAND crashedit_nsf_tests)
    crash_edit_enable_test_assertions(crashedit_nsf_tests)

    add_executable(crashedit_nsd_tests
        tests/nsd_file_tests.cpp
        src/crash/formats/nsd/nsd_file.cpp
    )
    target_include_directories(crashedit_nsd_tests PRIVATE src)
    if(MSVC)
        target_compile_options(crashedit_nsd_tests PRIVATE /W4 /permissive-)
    else()
        target_compile_options(crashedit_nsd_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME nsd_file_tests COMMAND crashedit_nsd_tests)
    crash_edit_enable_test_assertions(crashedit_nsd_tests)
    add_executable(crashedit_file_save_tests
        tests/file_save_tests.cpp
        src/core/file_save.cpp
    )
    target_include_directories(crashedit_file_save_tests PRIVATE src)
    if(MSVC)
        target_compile_options(crashedit_file_save_tests PRIVATE /W4 /permissive-)
    else()
        target_compile_options(crashedit_file_save_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME file_save_tests COMMAND crashedit_file_save_tests)
    crash_edit_enable_test_assertions(crashedit_file_save_tests)
    add_executable(crashedit_gool_tests
        tests/gool_tests.cpp
        src/crash/formats/nsf/nsf_archive.cpp
        src/crash/formats/gool/gool_opcodes.cpp
        src/crash/formats/gool/gool_control_flow.cpp
        src/crash/formats/gool/gool_ir.cpp
        src/crash/formats/gool/gool_decompiler.cpp
    )
    target_include_directories(crashedit_gool_tests PRIVATE src)
    if(MSVC)
        target_compile_options(crashedit_gool_tests PRIVATE /W4 /permissive-)
    else()
        target_compile_options(crashedit_gool_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME gool_tests COMMAND crashedit_gool_tests)
    crash_edit_enable_test_assertions(crashedit_gool_tests)

    add_executable(crashedit_gool_ir_tests
        tests/gool_ir_tests.cpp
        src/crash/formats/gool/gool_ir.cpp
        src/crash/formats/gool/gool_opcodes.cpp
        src/crash/formats/gool/gool_control_flow.cpp
        src/crash/formats/gool/gool_decompiler.cpp
    )
    target_include_directories(crashedit_gool_ir_tests PRIVATE src)
    if(MSVC)
        target_compile_options(crashedit_gool_ir_tests PRIVATE /W4 /permissive-)
    else()
        target_compile_options(crashedit_gool_ir_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME gool_ir_tests COMMAND crashedit_gool_ir_tests)
    crash_edit_enable_test_assertions(crashedit_gool_ir_tests)

    add_executable(crashedit_gool_script_tests
        tests/gool_script_tests.cpp
        src/crash/formats/gool/gool_script.cpp
    )
    target_include_directories(crashedit_gool_script_tests PRIVATE src)
    if(MSVC)
        target_compile_options(crashedit_gool_script_tests PRIVATE /W4 /permissive-)
    else()
        target_compile_options(crashedit_gool_script_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME gool_script_tests COMMAND crashedit_gool_script_tests)
    crash_edit_enable_test_assertions(crashedit_gool_script_tests)
endif()

if(CRASHEDIT_BUILD_SAMPLE_TESTS)
    add_executable(crashedit_real_sample_tests
        tests/real_sample_compatibility_tests.cpp
        src/crash/formats/nsf/nsf_archive.cpp
        src/crash/formats/gool/gool_opcodes.cpp
    )
    target_include_directories(crashedit_real_sample_tests PRIVATE src)
    if(MSVC)
        target_compile_options(crashedit_real_sample_tests PRIVATE /W4 /permissive-)
    else()
        target_compile_options(crashedit_real_sample_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endif()
