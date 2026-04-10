#include "Hooks.h"
#include "Logger.h"
#include <algorithm>

bool Hooks::initialized = false;
std::vector<void*> Hooks::hookedFunctions;

bool Hooks::Initialize() {
    if (initialized) return true;

    if (MH_Initialize() != MH_OK) {
        Logger::LogError("Failed to initialize MinHook");
        return false;
    }

    Logger::LogSuccess("MinHook initialized");
    initialized = true;
    return true;
}

bool Hooks::Shutdown() {
    if (!initialized) return true;

    DisableAllHooks();

    for (auto* func : hookedFunctions) {
        if (MH_RemoveHook(func) != MH_OK) {
            Logger::LogError("Failed to remove hook");
        }
    }

    if (MH_Uninitialize() != MH_OK) {
        Logger::LogError("Failed to uninitialize MinHook");
        return false;
    }

    hookedFunctions.clear();
    Logger::LogSuccess("MinHook uninitialized");
    initialized = false;
    return true;
}

bool Hooks::EnableHook(void* target) {
    if (MH_EnableHook(target) != MH_OK) {
        Logger::LogError("Failed to enable hook");
        return false;
    }

    auto it = std::find(hookedFunctions.begin(), hookedFunctions.end(), target);
    if (it == hookedFunctions.end()) {
        hookedFunctions.push_back(target);
    }

    return true;
}

bool Hooks::DisableHook(void* target) {
    if (MH_DisableHook(target) != MH_OK) {
        Logger::LogError("Failed to disable hook");
        return false;
    }
    return true;
}

bool Hooks::RemoveHook(void* target) {
    if (MH_RemoveHook(target) != MH_OK) {
        Logger::LogError("Failed to remove hook");
        return false;
    }

    auto it = std::find(hookedFunctions.begin(), hookedFunctions.end(), target);
    if (it != hookedFunctions.end()) {
        hookedFunctions.erase(it);
    }

    return true;
}

bool Hooks::DisableAllHooks() {
    if (MH_DisableAllHooks() != MH_OK) {
        Logger::LogError("Failed to disable all hooks");
        return false;
    }
    return true;
}

bool Hooks::EnableAllHooks() {
    if (MH_EnableAllHooks() != MH_OK) {
        Logger::LogError("Failed to enable all hooks");
        return false;
    }
    return true;
}
