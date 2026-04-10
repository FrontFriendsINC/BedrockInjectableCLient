#include "HotkeyManager.h"

bool HotkeyManager::lastKeyStates[256] = {};

bool HotkeyManager::IsKeyPressed(int vkey) {
    return (GetAsyncKeyState(vkey) & 0x8000) != 0;
}

bool HotkeyManager::WasKeyPressedThisFrame(int vkey) {
    bool currentState = IsKeyPressed(vkey);
    bool wasPressed = currentState && !lastKeyStates[vkey];
    lastKeyStates[vkey] = currentState;
    return wasPressed;
}
