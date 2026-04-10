#include "Injector.h"
#include <tlhelp32.h>
#include <iostream>
#include <filesystem>

DWORD Injector::FindProcessByName(const std::string& processName) {
    PROCESSENTRY32 entry;
    entry.dwSize = sizeof(PROCESSENTRY32);

    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, NULL);
    if (snapshot == INVALID_HANDLE_VALUE) {
        std::cerr << "Failed to create snapshot" << std::endl;
        return 0;
    }

    if (Process32First(snapshot, &entry)) {
        do {
            if (processName == entry.szExeFile) {
                CloseHandle(snapshot);
                return entry.th32ProcessID;
            }
        } while (Process32Next(snapshot, &entry));
    }

    CloseHandle(snapshot);
    std::cerr << "Process not found: " << processName << std::endl;
    return 0;
}

bool Injector::LoadDLLIntoProcess(DWORD processID, const std::string& dllPath) {
    // Verify DLL exists
    if (!std::filesystem::exists(dllPath)) {
        std::cerr << "DLL not found: " << dllPath << std::endl;
        return false;
    }

    // Open process
    HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, processID);
    if (hProcess == NULL) {
        std::cerr << "Failed to open process" << std::endl;
        return false;
    }

    // Allocate memory in target process
    SIZE_T dllPathLen = dllPath.length() + 1;
    LPVOID pRemoteString = VirtualAllocEx(hProcess, NULL, dllPathLen, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);

    if (pRemoteString == NULL) {
        std::cerr << "Failed to allocate memory in target process" << std::endl;
        CloseHandle(hProcess);
        return false;
    }

    // Write DLL path to allocated memory
    if (!WriteProcessMemory(hProcess, pRemoteString, (void*)dllPath.c_str(), dllPathLen, NULL)) {
        std::cerr << "Failed to write DLL path to process memory" << std::endl;
        VirtualFreeEx(hProcess, pRemoteString, 0, MEM_RELEASE);
        CloseHandle(hProcess);
        return false;
    }

    // Get address of LoadLibraryA
    HMODULE hKernel32 = GetModuleHandleA("kernel32.dll");
    if (hKernel32 == NULL) {
        std::cerr << "Failed to get kernel32 handle" << std::endl;
        VirtualFreeEx(hProcess, pRemoteString, 0, MEM_RELEASE);
        CloseHandle(hProcess);
        return false;
    }

    FARPROC pLoadLibraryA = GetProcAddress(hKernel32, "LoadLibraryA");
    if (pLoadLibraryA == NULL) {
        std::cerr << "Failed to get LoadLibraryA address" << std::endl;
        VirtualFreeEx(hProcess, pRemoteString, 0, MEM_RELEASE);
        CloseHandle(hProcess);
        return false;
    }

    // Create remote thread to call LoadLibraryA
    HANDLE hThread = CreateRemoteThread(hProcess, NULL, 0,
                                        (LPTHREAD_START_ROUTINE)pLoadLibraryA,
                                        pRemoteString, 0, NULL);

    if (hThread == NULL) {
        std::cerr << "Failed to create remote thread" << std::endl;
        VirtualFreeEx(hProcess, pRemoteString, 0, MEM_RELEASE);
        CloseHandle(hProcess);
        return false;
    }

    // Wait for thread to complete
    WaitForSingleObject(hThread, INFINITE);

    // Cleanup
    CloseHandle(hThread);
    VirtualFreeEx(hProcess, pRemoteString, 0, MEM_RELEASE);
    CloseHandle(hProcess);

    return true;
}

bool Injector::InjectDLL(const std::string& processName, const std::string& dllPath) {
    std::cout << "Searching for process: " << processName << std::endl;
    DWORD processID = FindProcessByName(processName);

    if (processID == 0) {
        return false;
    }

    std::cout << "Found process ID: " << processID << std::endl;
    std::cout << "Injecting DLL: " << dllPath << std::endl;

    if (!LoadDLLIntoProcess(processID, dllPath)) {
        return false;
    }

    std::cout << "DLL injected successfully!" << std::endl;
    return true;
}
