# MineHook Setup Guide

This guide will help you set up the build environment for MineHook.

## Prerequisites

You'll need:
- **Visual Studio 2019 or later** (with C++ development tools)
- **CMake** (3.16 or later)
- **Git** (for cloning dependencies)
- **Windows 10/11** (for development)

## Step 1: Install Dependencies

### Visual Studio (if not already installed)
1. Download Visual Studio Community from https://visualstudio.microsoft.com/
2. Run the installer
3. Select "Desktop development with C++"
4. Include "CMake tools for Windows"
5. Complete the installation

### CMake (if not already installed)
1. Download from https://cmake.org/download/
2. Run the installer
3. Add CMake to PATH when prompted

### Git (if not already installed)
1. Download from https://git-scm.com/
2. Run the installer with default options

## Step 2: Download Required Libraries

Navigate to the MineHook directory and create the vendor folder structure:

```bash
cd c:\Users\b2551\Downloads\Cheat-minecraftMod

# Create vendor directories
mkdir vendor
mkdir vendor\minhook
mkdir vendor\imgui
```

### Download MinHook

1. Clone MinHook from GitHub:
```bash
cd vendor
git clone https://github.com/TsudaKageyu/minhook.git minhook_repo
cd minhook_repo
```

2. Copy the required files:
```bash
# From minhook_repo\include, copy to vendor\minhook\include
# From minhook_repo\lib\vc14\x64\Release, copy minhook.lib to vendor\minhook\lib
```

Or download pre-built from: https://github.com/TsudaKageyu/minhook/releases

### Download ImGui

1. Clone ImGui:
```bash
cd vendor
git clone https://github.com/ocornut/imgui.git
```

2. Copy these files from the imgui folder to vendor\imgui\backends:
   - `backends/imgui_impl_dx11.h`
   - `backends/imgui_impl_dx11.cpp`
   - `backends/imgui_impl_win32.h`
   - `backends/imgui_impl_win32.cpp`

## Step 3: Build the Project

### Using Visual Studio

1. Open Visual Studio
2. Click "File" → "Open" → "Folder..."
3. Navigate to `c:\Users\b2551\Downloads\Cheat-minecraftMod`
4. Visual Studio will automatically detect CMakeLists.txt
5. Wait for CMake configuration to complete
6. Build → Build All (or press Ctrl+Shift+B)

### Using Command Line

```bash
cd c:\Users\b2551\Downloads\Cheat-minecraftMod

# Configure
cmake -B build -G "Visual Studio 16 2019" -A x64

# Build
cmake --build build --config Release

# Output will be in:
# - build/bin/MineHook.dll
# - build/bin/MineHookInjector.exe
```

## Step 4: Testing

1. Start Minecraft Bedrock
2. In the command prompt, navigate to the build output:
```bash
cd build\bin
```

3. Run the injector:
```bash
MineHookInjector.exe
```

4. If successful, you should see:
   - "Injection successful!" message
   - In Minecraft, press Right Shift to toggle the GUI

## Troubleshooting

### "MinHook not found"
- Ensure vendor\minhook\include and vendor\minhook\lib directories exist
- Verify minhook.lib is in the correct location

### "ImGui headers not found"
- Verify vendor\imgui contains imgui.h, imgui.cpp, etc.
- Check vendor\imgui\backends contains the backend implementations

### "Failed to open process"
- Ensure Minecraft Bedrock is running before running injector
- May need to run injector as Administrator

### DLL injection fails
- Ensure the DLL was built successfully (check build\bin\MineHook.dll exists)
- Try running the injector as Administrator

## Important Notes

- **This is for local use only** - modifying game code violates terms of service on public servers
- The injector must be run each time you restart Minecraft
- Close Minecraft properly before rebuilding (DLL may be locked)
- Right Shift hotkey: Press to toggle the GUI menu on/off

## Next Steps

Once the project builds and runs:

1. **Function Address Discovery**: Use a debugger to find game function addresses
2. **Implement Hooks**: Add the addresses to `src/Utils/Addresses.cpp`
3. **Feature Development**: Implement each feature module in `src/Features/`
4. **Testing**: Test features in single-player first

The GUI is now ready with all 5 tabs configured. You can add feature implementations to each module.
