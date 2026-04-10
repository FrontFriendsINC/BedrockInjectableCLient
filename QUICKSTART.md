# MineHook - Quick Start Guide

Get MineHook up and running in 5 minutes!

## Prerequisites

- **Windows 10/11**
- **Python 3.6+** (for automated setup)
- **Visual Studio 2019+** (with C++ development tools)
- **CMake 3.16+**

## 1️⃣ Automatic Dependency Setup (Recommended)

### Option A: Windows Batch File (Easiest)

```bash
# Navigate to project directory
cd c:\Users\b2551\Downloads\Cheat-minecraftMod

# Run the setup script
setup.bat
```

This will:
- ✓ Download MinHook automatically
- ✓ Download ImGui automatically
- ✓ Extract to correct folders
- ✓ Verify installation

### Option B: Python Script

```bash
python setup.py
```

Same as above, but direct Python execution.

## 2️⃣ Check for Visual Studio & CMake

Open PowerShell and verify installs:

```powershell
# Check CMake
cmake --version

# Check Visual Studio is installed (look for vcvars64.bat)
"C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
```

If not found, install from:
- **Visual Studio**: https://visualstudio.microsoft.com/
- **CMake**: https://cmake.org/download/

## 3️⃣ Build the Project

```bash
cd c:\Users\b2551\Downloads\Cheat-minecraftMod

# Configure CMake
cmake -B build -G "Visual Studio 16 2019" -A x64

# Build
cmake --build build --config Release
```

**Output files:**
- `build/bin/MineHook.dll` - The utility client DLL
- `build/bin/MineHookInjector.exe` - The injector tool

## 4️⃣ Run MineHook

```bash
# Start Minecraft Bedrock

# In PowerShell/CMD, navigate to output folder
cd build\bin

# Run injector
.\MineHookInjector.exe
```

**In Minecraft:**
- Press **Right Shift** to open/close the GUI
- Toggle features from the 5 tabs
- Check `Misc` tab for debug info

## Troubleshooting

### Setup Script Issues

**"Python is not installed"**
- Download from https://www.python.org/
- Run installer, **IMPORTANT**: Check "Add Python to PATH"

**"Failed to download"**
- Check your internet connection
- Try running the script again (it caches files)

### Build Issues

**"CMake not found"**
- Install CMake from https://cmake.org/
- Either add to PATH or use full path to cmake.exe

**"MINHOOK headers not found"**
- Run setup.py or setup.bat again
- Verify `vendor/minhook/` folder exists with files inside

**"ImGui not found"**
- Same as above, check `vendor/imgui/` folder

### Runtime Issues

**"Injector can't find minecraft.exe"**
- Make sure Minecraft Bedrock is running
- Try running injector as Administrator

**"DLL fails to inject"**
- Check that MineHook.dll exists in build/bin/
- Try closing Minecraft and rebuilding
- Run injector as Administrator

**"GUI doesn't show"**
- Verify Right Shift is working (check MineHook.log)
- Try pressing Right Shift multiple times
- Check debug info in Misc tab

## File Structure After Setup

```
Cheat-minecraftMod/
├── src/              # Source code
├── Injector/         # Injector tool source
├── vendor/
│   ├── minhook/      # ← Downloaded by setup
│   │   ├── include/
│   │   └── lib/x64/Release/
│   └── imgui/        # ← Downloaded by setup
│       ├── backends/
│       └── *.h/.cpp
├── build/            # Build output (created by cmake)
│   └── bin/
│       ├── MineHook.dll
│       └── MineHookInjector.exe
├── setup.py          # Auto dependency installer (Python)
├── setup.bat         # Auto dependency installer (Batch)
├── CMakeLists.txt
├── README.md
└── SETUP.md
```

## Development

After running the project, see:
- **DEVELOPMENT.md** - How to add features
- **README.md** - Project architecture
- **SETUP.md** - Detailed setup instructions

## Quick Commands Reference

```bash
# Setup dependencies
setup.bat

# Configure project
cmake -B build -G "Visual Studio 16 2019" -A x64

# Build
cmake --build build --config Release

# Run injector
cd build\bin && MineHookInjector.exe

# View logs (while running)
type MineHook.log
tail -f MineHook.log  # PowerShell real-time

# Clean build
cmake --build build --config Release --clean-first

# Rebuild
rm -r build
cmake -B build -G "Visual Studio 16 2019" -A x64
cmake --build build --config Release
```

## Next Steps

1. ✅ Run `setup.bat` or `python setup.py`
2. ✅ Build with CMake
3. ✅ Test injection with Minecraft
4. 📖 Read `DEVELOPMENT.md` to add features
5. 🎮 Customize features and hooks

That's it! You're ready to develop with MineHook.

For detailed information, see the other documentation files:
- `README.md` - Project overview and structure
- `DEVELOPMENT.md` - Feature development guide
- `SETUP.md` - Detailed setup with manual steps
