#pragma once
#include <d3d11.h>
#include <dxgi.h>

class ImGuiSetup {
public:
    static bool Initialize(ID3D11Device* device, ID3D11DeviceContext* context, IDXGISwapChain* swapChain);
    static bool Shutdown();
    static void NewFrame();
    static void RenderDrawData();

private:
    static ID3D11Device* g_pd3dDevice;
    static ID3D11DeviceContext* g_pd3dDeviceContext;
};
