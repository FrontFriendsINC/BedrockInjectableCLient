#pragma once
#include <windows.h>
#include <string>

class Injector {
public:
    static bool InjectDLL(const std::string& processName, const std::string& dllPath);
    static DWORD FindProcessByName(const std::string& processName);
    static bool LoadDLLIntoProcess(DWORD processID, const std::string& dllPath);
};
