#include "ImGuiSetup.h"
#include "../Core/Logger.h"
#include <imgui.h>
#include <backends/imgui_impl_dx11.h>
#include <backends/imgui_impl_win32.h>

ID3D11Device* ImGuiSetup::g_pd3dDevice = nullptr;
ID3D11DeviceContext* ImGuiSetup::g_pd3dDeviceContext = nullptr;

bool ImGuiSetup::Initialize(ID3D11Device* device, ID3D11DeviceContext* context, IDXGISwapChain* swapChain) {
    if (!device || !context) {
        Logger::LogError("Invalid DirectX device or context");
        return false;
    }

    g_pd3dDevice = device;
    g_pd3dDeviceContext = context;

    // Setup ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImGui::StyleColorsDark();

    // Setup Platform/Renderer backends
    ImGui_ImplWin32_Init(GetForegroundWindow());
    ImGui_ImplDX11_Init(device, context);

    Logger::LogSuccess("ImGui setup complete");
    return true;
}

bool ImGuiSetup::Shutdown() {
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    Logger::LogSuccess("ImGui shutdown");
    return true;
}

void ImGuiSetup::NewFrame() {
    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();
}

void ImGuiSetup::RenderDrawData() {
    ImGui::Render();
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}
