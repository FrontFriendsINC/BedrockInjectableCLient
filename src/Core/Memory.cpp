#include "Memory.h"
#include "Logger.h"
#include <tlhelp32.h>

uintptr_t Memory::GetModuleBase(const char* moduleName) {
    HMODULE hModule = GetModuleHandleA(moduleName);
    if (hModule == nullptr) {
        Logger::LogError(std::string("Failed to get module: ") + moduleName);
        return 0;
    }
    return (uintptr_t)hModule;
}

uintptr_t Memory::PatternScan(const char* module, const char* pattern, const char* mask) {
    MODULEINFO moduleInfo = {};
    HMODULE hModule = GetModuleHandleA(module);

    if (!hModule) {
        Logger::LogError(std::string("Module not found: ") + module);
        return 0;
    }

    if (!GetModuleInformation(GetCurrentProcess(), hModule, &moduleInfo, sizeof(moduleInfo))) {
        Logger::LogError(std::string("Failed to get module info: ") + module);
        return 0;
    }

    uintptr_t base = (uintptr_t)moduleInfo.lpBaseOfDll;
    uintptr_t size = moduleInfo.SizeOfImage;
    uintptr_t end = base + size;

    size_t patternLength = strlen(mask);

    for (uintptr_t current = base; current < end - patternLength; ++current) {
        bool match = true;

        for (size_t i = 0; i < patternLength; ++i) {
            if (mask[i] != '?' && pattern[i] != *(char*)(current + i)) {
                match = false;
                break;
            }
        }

        if (match) {
            Logger::Log(std::string("Pattern found at: 0x") + std::to_string(current));
            return current;
        }
    }

    Logger::LogWarning(std::string("Pattern not found in module: ") + module);
    return 0;
}
