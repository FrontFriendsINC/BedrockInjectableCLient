# MineHook Development Guide

This guide covers common development tasks for extending MineHook.

## Finding Game Function Addresses

To implement features that interact with the game, you need to find function addresses.

### Method 1: Using CheatEngine

1. **Attach CheatEngine to Minecraft**
   - Open CheatEngine
   - Click "Edit" → "Change registers..."
   - Right-click Minecraft in the process list and select it

2. **Find Strings/Patterns**
   - In CheatEngine: Tools → String list
   - Search for strings that appear in the game
   - Note the memory addresses

3. **Find Function References**
   - Use the address to find references in disassembly
   - Follow references to find the main game functions

### Method 2: Using Debugger (WinDBG)

1. Attach WinDBG to minecraft.exe (run as Administrator)
2. Set breakpoints on interesting functions
3. Use the debugger to trace the game's execution
4. Note addresses of important functions

### Method 3: Pattern Scanning

If you can identify a unique byte pattern, use pattern scanning:

```cpp
// In src/Utils/Addresses.cpp
uintptr_t present = Memory::PatternScan(
    "d3d11.dll",
    "\x48\x89\x5C\x24\x08\x48\x89\x74\x24\x10",  // Pattern
    "xxxxxxxxxx"                                   // Mask (x = match, ? = wildcard)
);
```

## Adding a New Feature

### Example: Adding a Speed Boost Feature

#### 1. Create Feature Files

**src/Features/Movement/SpeedBoost.h**:
```cpp
#pragma once

class SpeedBoost {
public:
    static bool enabled;
    static float speed;

    static void Initialize();
    static void UpdatePlayerSpeed();
};
```

**src/Features/Movement/SpeedBoost.cpp**:
```cpp
#include "SpeedBoost.h"

bool SpeedBoost::enabled = false;
float SpeedBoost::speed = 1.5f;

void SpeedBoost::Initialize() {
    // Hook player update function
    // This gets called each frame
}

void SpeedBoost::UpdatePlayerSpeed() {
    if (!enabled) return;

    // TODO: Get local player
    // TODO: Modify velocity
}
```

#### 2. Add GUI Control

**src/GUI/Tabs/TabMovement.cpp**:
```cpp
#include "../../Features/Movement/SpeedBoost.h"

// Add to TabMovement::Render():
if (ImGui::Checkbox("Speed Boost##movement", &SpeedBoost::enabled)) {
    if (SpeedBoost::enabled) {
        SpeedBoost::Initialize();
    }
}

if (SpeedBoost::enabled) {
    ImGui::SliderFloat("Speed##boost", &SpeedBoost::speed, 1.0f, 3.0f);
}
```

#### 3. Hook Game Functions

You'll need to find:
- The player entity structure
- The velocity/movement update function
- The local player pointer

Then hook it in your feature:

```cpp
typedef void (*PlayerUpdateFunc)(void* player);
PlayerUpdateFunc OriginalPlayerUpdate = nullptr;

void PlayerUpdateHook(void* player) {
    SpeedBoost::UpdatePlayerSpeed();
    OriginalPlayerUpdate(player);
}
```

## Using the Hook System

### Creating a Hook

```cpp
// In your feature initialization
Hooks::CreateHook(
    (void*)gameAddressOfFunction,    // Original function
    (void*)YourHookFunction,         // Your hook function
    (void**)&OriginalFunction        // Store original here
);
```

### Calling Original Function

```cpp
// Inside your hook
HRESULT result = OriginalPresent(swapChain, syncInterval, flags);
return result;
```

## Working with Game Structures

Once you find addresses, you'll need to understand the game's data structures:

1. **Use struct mapping**: Create C++ structs matching the game's memory layout
2. **Offset discovery**: Use CheatEngine or debugger to find field offsets
3. **Safe casting**: Always verify pointers before dereferencing

Example:
```cpp
struct Player {
    char padding[0x100];
    float x_velocity;      // offset 0x100
    float y_velocity;      // offset 0x104
    float z_velocity;      // offset 0x108
};

Player* player = (Player*)playerPtr;
player->x_velocity = newVelocity;  // Modify velocity
```

## Debugging

### View Logs

Logs are written to `MineHook.log` in your working directory:

```bash
type MineHook.log
# or
tail -f MineHook.log  # Real-time monitoring (PowerShell)
```

### Add Debug Output

```cpp
#include "../../Core/Logger.h"

Logger::Log("My debug message");
Logger::LogWarning("Warning message");
Logger::LogError("Error message");
```

## Recompiling

After making changes:

1. **Close Minecraft** (DLL may be locked)
2. **Rebuild**:
```bash
cmake --build build --config Release
```
3. **Run injector again**
4. **Start Minecraft** and inject DLL

## Common Patterns

### Toggling Features On/Off

```cpp
// In feature update function
if (!enabled) return;

// ... do feature stuff
```

### Using GUI Sliders to Control Features

```cpp
// In tab's Render():
ImGui::SliderFloat("My Value##feature", &myValue, minVal, maxVal);

// In feature's Update():
if (enabled) {
    AdjustGameValueByAmount(myValue);
}
```

### Reading Player Data

```cpp
// After finding local player address
Player* localPlayer = (Player*)playerPtr;
float health = localPlayer->health;
int x = localPlayer->posX;
```

## Troubleshooting

### Hook Not Working
- Verify the address is correct
- Check that the function signature matches
- Ensure the hook was enabled in Hooks manager

### GUI Not Showing
- Verify Right Shift is being detected (check logs)
- Check that ImGui is initialized properly
- Verify DirectX device is not null

### Memory Access Violations
- Use safe memory read/write: `Memory::Read<T>()` and `Memory::Write<T>()`
- Verify all pointers before dereferencing
- Check offsets are correct

### DLL Not Injecting
- Run injector as Administrator
- Verify Minecraft process is running
- Check that MineHook.dll path is correct

## Resources

- **MinHook Docs**: https://github.com/TsudaKageyu/minhook
- **ImGui Docs**: https://github.com/ocornut/imgui
- **Windows API**: https://docs.microsoft.com/en-us/windows/win32/api/
- **Virtual Keys**: https://docs.microsoft.com/en-us/windows/win32/inputdev/virtual-key-codes
