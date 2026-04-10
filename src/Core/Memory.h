#pragma once
#include <windows.h>
#include <cstdint>

class Memory {
public:
    // Pattern scanning for finding functions by signature
    static uintptr_t PatternScan(const char* module, const char* pattern, const char* mask);

    // Safe memory reading
    template<typename T>
    static T Read(uintptr_t address) {
        T value = {};
        try {
            memcpy(&value, (void*)address, sizeof(T));
        }
        catch (...) {
            return {};
        }
        return value;
    }

    // Safe memory writing
    template<typename T>
    static void Write(uintptr_t address, const T& value) {
        try {
            memcpy((void*)address, &value, sizeof(T));
        }
        catch (...) {
        }
    }

    // Get module base address
    static uintptr_t GetModuleBase(const char* moduleName);
};
