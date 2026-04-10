#include "DLL.h"
#include "Hooks.h"
#include "Logger.h"
#include "../GUI/GUIManager.h"
#include "../GUI/ImGuiSetup.h"
#include "../Input/HotkeyManager.h"
#include "../Utils/Addresses.h"
#include <minhook.h>

bool MineHook::initialized = false;
HWND MineHook::gameWindow = nullptr;
ID3D11Device* MineHook::d3dDevice = nullptr;
ID3D11DeviceContext* MineHook::d3dContext = nullptr;
IDXGISwapChain* MineHook::swapChain = nullptr;

typedef HRESULT(STDMETHODCALLTYPE* PresentFunc)(IDXGISwapChain* pThis, UINT syncInterval, UINT flags);
PresentFunc OriginalPresent = nullptr;

HRESULT STDMETHODCALLTYPE MineHook::PresentHook(IDXGISwapChain* pThis, UINT syncInterval, UINT flags) {
    // Get device if not already captured
    if (!d3dDevice) {
        pThis->GetDevice(IID_ID3D11Device, (void**)&d3dDevice);
        d3dDevice->GetImmediateContext(&d3dContext);
    }

    // Handle hotkey (Right Shift)
    if (HotkeyManager::WasKeyPressedThisFrame(VK_RSHIFT)) {
        GUIManager::ToggleVisibility();
    }

    // Render ImGui
    if (GUIManager::IsVisible()) {
        ImGuiSetup::NewFrame();
        GUIManager::Render();
        ImGuiSetup::RenderDrawData();
    }

    // Call original Present
    return OriginalPresent(pThis, syncInterval, flags);
}

bool MineHook::Initialize() {
    if (initialized) return true;

    Logger::Initialize();
    Logger::Log("MineHook initializing...");

    // Initialize hooks system
    if (!Hooks::Initialize()) {
        Logger::LogError("Failed to initialize hooks");
        return false;
    }

    // Find game window
    gameWindow = FindWindowA(NULL, "Minecraft");
    if (!gameWindow) {
        gameWindow = GetForegroundWindow();
    }

    Logger::Log("Game window found");

    // Initialize addresses
    if (!Addresses::Initialize()) {
        Logger::LogWarning("Failed to initialize addresses");
    }

    // Initialize GUI manager
    if (!GUIManager::Initialize()) {
        Logger::LogError("Failed to initialize GUI");
        return false;
    }

    Logger::LogSuccess("MineHook initialized successfully");
    initialized = true;
    return true;
}

bool MineHook::Shutdown() {
    if (!initialized) return true;

    Logger::Log("MineHook shutting down...");

    Hooks::DisableAllHooks();
    GUIManager::Shutdown();
    ImGuiSetup::Shutdown();
    Hooks::Shutdown();

    if (d3dDevice) {
        d3dDevice->Release();
        d3dDevice = nullptr;
    }
    if (d3dContext) {
        d3dContext->Release();
        d3dContext = nullptr;
    }

    Logger::LogSuccess("MineHook shutdown complete");
    Logger::Shutdown();

    initialized = false;
    return true;
}

void MineHook::Update() {
    // Called each frame from the Present hook
    if (GUIManager::IsVisible()) {
        // Perform per-frame logic here
    }
}

// DLL Entry Point
BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(hModule);

        // Initialize MineHook on a separate thread to avoid blocking Minecraft
        CreateThread(NULL, 0, [](LPVOID) -> DWORD {
            if (!MineHook::Initialize()) {
                MessageBoxA(NULL, "MineHook failed to initialize", "Error", MB_OK | MB_ICONERROR);
            }
            return 0;
        }, NULL, 0, NULL);

        break;

    case DLL_PROCESS_DETACH:
        MineHook::Shutdown();
        break;
    }

    return TRUE;
}
