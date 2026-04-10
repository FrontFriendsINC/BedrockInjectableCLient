#pragma once
#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>

class MineHook {
public:
    static bool Initialize();
    static bool Shutdown();
    static void Update();

private:
    static bool initialized;
    static HWND gameWindow;
    static ID3D11Device* d3dDevice;
    static ID3D11DeviceContext* d3dContext;
    static IDXGISwapChain* swapChain;

    // Hook for DirectX Present function
    static HRESULT STDMETHODCALLTYPE PresentHook(IDXGISwapChain* pThis, UINT syncInterval, UINT flags);
};
