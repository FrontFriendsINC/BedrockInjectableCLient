# MineHook - Minecraft Bedrock Utility Client

A DLL-based utility client for Minecraft Bedrock with a Right-Shift-activated GUI featuring combat, visual, movement, and player tools.

## Features

- **Easy GUI**: Press Right Shift to open the menu
- **Multiple Tabs**:
  - **Combat**: Killaura, Anti-Knockback, Hitbox Expander, Critical Hit
  - **Visual**: Player Highlight, ESP, Tracers, Bounding Box
  - **Movement**: Sprint, Fly, Auto Jump
  - **Player**: Auto Fish, Auto Mine, Auto Eat
  - **Misc**: Debug Info, Settings

- **DLL-Based**: Runs as an injected DLL for minimal footprint
- **Easy Injection**: Separate injector tool for easy deployment
- **Modular Design**: Each feature is independent and can be toggled individually

## Project Structure

```
MineHook/
├── src/
│   ├── Core/                 # Core systems (hooks, logging, memory)
│   │   ├── DLL.cpp/h         # DLL entry point and main logic
│   │   ├── Hooks.cpp/h       # MinHook wrapper and hook management
│   │   ├── Logger.cpp/h      # Debug logging to file
│   │   └── Memory.cpp/h      # Memory utilities (pattern scanning, etc.)
│   ├── GUI/                  # GUI and ImGui setup
│   │   ├── GUIManager.cpp/h  # Main GUI controller
│   │   ├── ImGuiSetup.cpp/h  # ImGui DirectX 11 setup
│   │   └── Tabs/             # Individual tab implementations
│   │       ├── TabCombat.cpp/h
│   │       ├── TabVisual.cpp/h
│   │       ├── TabMovement.cpp/h
│   │       ├── TabPlayer.cpp/h
│   │       └── TabMisc.cpp/h
│   ├── Features/             # (Placeholder for feature implementations)
│   │   ├── Combat/
│   │   ├── Visual/
│   │   ├── Movement/
│   │   └── Player/
│   ├── Input/                # Input handling
│   │   └── HotkeyManager.cpp/h
│   └── Utils/                # Utilities
│       └── Addresses.cpp/h   # Game function addresses
├── Injector/                 # DLL injector tool
│   ├── Injector.cpp/h        # Injection logic
│   └── Main.cpp              # Injector entry point
├── vendor/                   # Third-party libraries
│   ├── minhook/              # MinHook library (add manually)
│   └── imgui/                # ImGui library (add manually)
├── CMakeLists.txt            # Build configuration
└── SETUP.md                  # Build setup instructions
```

## How It Works

1. **Injection**: The injector tool (MineHookInjector.exe) finds a running minecraft.exe process and injects MineHook.dll using CreateRemoteThread + LoadLibraryA
2. **DLL Initialization**: When loaded, DLL hooks the game's DirectX Present function
3. **GUI Rendering**: Each frame, the Present hook:
   - Detects Right Shift hotkey
   - Toggles the GUI menu
   - Renders the ImGui interface on top of the game
4. **Feature Control**: Users toggle features from the GUI, which set flags that control feature behavior

## Building

See [SETUP.md](SETUP.md) for detailed build instructions.

Quick build (command line):
```bash
cd c:\Users\{User}\Downloads\Cheat-minecraftMod
cmake -B build -G "Visual Studio 16 2019" -A x64
cmake --build build --config Release
```

## Running

1. Start Minecraft Bedrock
2. Run the injector:
```bash
build\bin\MineHookInjector.exe
```

3. Press Right Shift in-game to open the GUI

## Architecture Notes

### Hook System (MinHook)
- Uses MinHook library for safe function hooking
- All hooks are managed centrally in `Hooks` class
- Easy to create new hooks with template-based approach

### ImGui Integration
- Hooks DirectX 11 Present function
- Renders ImGui each frame
- Dark theme by default (configurable in ImGuiSetup.cpp)

### Modular Features
Add a new feature:
1. Create `src/Features/YourCategory/YourFeature.cpp/h`
2. Add a toggle in the appropriate tab
3. Implement your feature code
4. (Optional) Create hooks for any game functions you need

## Important Notes

⚠️ **For Personal Use Only**: This tool is for single-player or private servers. Using on public servers violates terms of service.

📝 **Address Discovery**: You'll need to reverse-engineer the Minecraft Bedrock executable to find function addresses. Use a debugger like WinDBG or Cheat Engine to locate:
- DirectX Present function
- Entity/Player-related functions
- Movement/physics functions

The addresses found need to be added to `src/Utils/Addresses.cpp`.

## Customization

### Change Hotkey
Edit `src/Core/DLL.cpp` line with:
```cpp
if (HotkeyManager::WasKeyPressedThisFrame(VK_RSHIFT)) {  // Change VK_RSHIFT to your key
```

Refer to Windows virtual key codes: https://docs.microsoft.com/en-us/windows/win32/inputdev/virtual-key-codes

### Modify GUI Layout
Edit tab implementations in `src/GUI/Tabs/Tab*.cpp` to add/remove/modify controls.

### Add Features
Create new feature files in `src/Features/` and hook them to the game's update loop.

## Logging

Debug logs are saved to `MineHook.log` in the directory where the DLL runs. Check this file if something goes wrong.

## License

For personal use only. Modify and extend as needed for your own use.
