cmake_minimum_required(VERSION 3.16)
project(MineHook)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Configuration
set(MINHOOK_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/vendor/minhook/include")
set(MINHOOK_LIB_DIR "${CMAKE_SOURCE_DIR}/vendor/minhook/lib")
set(IMGUI_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/vendor/imgui")

# Check if dependencies exist
if(NOT EXISTS "${MINHOOK_INCLUDE_DIR}/minhook.h")
    message(FATAL_ERROR "MinHook headers not found at ${MINHOOK_INCLUDE_DIR}/minhook.h")
endif()

if(NOT EXISTS "${IMGUI_INCLUDE_DIR}/imgui.h")
    message(STATUS "ImGui headers not found. Run setup.py to download dependencies.")
endif()

# MineHook DLL
add_library(MineHook SHARED
    # Core
    src/Core/DLL.cpp
    src/Core/DLL.h
    src/Core/Hooks.cpp
    src/Core/Hooks.h
    src/Core/Logger.cpp
    src/Core/Logger.h
    src/Core/Memory.cpp
    src/Core/Memory.h

    # GUI
    src/GUI/GUIManager.cpp
    src/GUI/GUIManager.h
    src/GUI/ImGuiSetup.cpp
    src/GUI/ImGuiSetup.h
    src/GUI/Tabs/TabCombat.cpp
    src/GUI/Tabs/TabCombat.h
    src/GUI/Tabs/TabVisual.cpp
    src/GUI/Tabs/TabVisual.h
    src/GUI/Tabs/TabMovement.cpp
    src/GUI/Tabs/TabMovement.h
    src/GUI/Tabs/TabPlayer.cpp
    src/GUI/Tabs/TabPlayer.h
    src/GUI/Tabs/TabMisc.cpp
    src/GUI/Tabs/TabMisc.h

    # Input
    src/Input/HotkeyManager.cpp
    src/Input/HotkeyManager.h

    # Utils
    src/Utils/Addresses.cpp
    src/Utils/Addresses.h

    # MinHook - use stub implementation if real library not available
    ${MINHOOK_LIB_DIR}/minhook_stub.cpp
)

# Add ImGui source files if they exist
if(EXISTS "${IMGUI_INCLUDE_DIR}/imgui.cpp")
    target_sources(MineHook PRIVATE
        ${IMGUI_INCLUDE_DIR}/imgui.cpp
        ${IMGUI_INCLUDE_DIR}/imgui_demo.cpp
        ${IMGUI_INCLUDE_DIR}/imgui_draw.cpp
        ${IMGUI_INCLUDE_DIR}/imgui_widgets.cpp
        ${IMGUI_INCLUDE_DIR}/backends/imgui_impl_dx11.cpp
        ${IMGUI_INCLUDE_DIR}/backends/imgui_impl_win32.cpp
    )
else()
    message(STATUS "ImGui source not found. Run setup.py to download.")
endif()

target_include_directories(MineHook PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${MINHOOK_INCLUDE_DIR}
    ${IMGUI_INCLUDE_DIR}
    ${IMGUI_INCLUDE_DIR}/backends
)

# Link libraries
target_link_libraries(MineHook PRIVATE
    d3d11.lib
    dxgi.lib
    kernel32.lib
    user32.lib
    shell32.lib
)

# Link real MinHook library if available
if(EXISTS "${MINHOOK_LIB_DIR}/x64/Release/minhook.lib")
    target_link_libraries(MineHook PRIVATE "${MINHOOK_LIB_DIR}/x64/Release/minhook.lib")
    message(STATUS "Using real MinHook library")
else()
    message(STATUS "Using MinHook stub implementation")
endif()

# Set DLL output directory
set_target_properties(MineHook PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    PREFIX ""
    SUFFIX ".dll"
)

# Injector Tool
add_executable(MineHookInjector
    Injector/Injector.cpp
    Injector/Injector.h
    Injector/Main.cpp
)

set_target_properties(MineHookInjector PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

target_link_libraries(MineHookInjector PRIVATE
    kernel32.lib
    user32.lib
    shell32.lib
)
