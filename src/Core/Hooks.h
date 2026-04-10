#pragma once
#include <windows.h>
#include <minhook.h>
#include <vector>
#include <memory>

typedef void (*FunctionCallback)();

class Hooks {
public:
    static bool Initialize();
    static bool Shutdown();

    // Create a hook for a function
    template<typename OriginalFunc, typename HookFunc>
    static bool CreateHook(OriginalFunc original, HookFunc detour, OriginalFunc* outOriginal) {
        if (MH_CreateHook((LPVOID)original, (LPVOID)detour, (LPVOID*)outOriginal) != MH_OK) {
            return false;
        }
        return EnableHook((LPVOID)original);
    }

    // Enable a hook
    static bool EnableHook(void* target);

    // Disable a hook
    static bool DisableHook(void* target);

    // Remove a hook
    static bool RemoveHook(void* target);

    // Disable all hooks
    static bool DisableAllHooks();

    // Enable all hooks
    static bool EnableAllHooks();

private:
    static bool initialized;
    static std::vector<void*> hookedFunctions;
};
