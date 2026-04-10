#include "Injector/Injector.h"
#include <iostream>
#include <string>
#include <filesystem>

int main(int argc, char* argv[]) {
    std::cout << "MineHook Injector v1.0" << std::endl;
    std::cout << "======================" << std::endl;

    // Determine DLL path
    std::string dllPath = "MineHook.dll";

    // Check if DLL path was provided as argument
    if (argc > 1) {
        dllPath = argv[1];
    }

    // Verify DLL exists
    if (!std::filesystem::exists(dllPath)) {
        std::cerr << "Error: DLL not found at " << dllPath << std::endl;
        std::cerr << "Usage: MineHookInjector.exe [path_to_dll]" << std::endl;
        std::cout << "Press any key to exit..." << std::endl;
        std::cin.get();
        return 1;
    }

    std::cout << "DLL path: " << dllPath << std::endl;

    // Try to inject into Minecraft Bedrock
    if (Injector::InjectDLL("minecraft.exe", dllPath)) {
        std::cout << "Injection successful! Press any key to exit..." << std::endl;
    } else {
        std::cerr << "Injection failed!" << std::endl;
        std::cerr << "Make sure Minecraft Bedrock is running." << std::endl;
        std::cout << "Press any key to exit..." << std::endl;
    }

    std::cin.get();
    return 0;
}
