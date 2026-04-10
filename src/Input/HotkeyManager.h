#pragma once
#include <windows.h>

class HotkeyManager {
public:
    static bool IsKeyPressed(int vkey);
    static bool WasKeyPressedThisFrame(int vkey);

private:
    static bool lastKeyStates[256];
};
