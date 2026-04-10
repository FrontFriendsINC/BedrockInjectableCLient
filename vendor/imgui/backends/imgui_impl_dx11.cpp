#include "imgui_impl_dx11.h"

namespace ImGui {
    bool ImGui_ImplDX11_Init(ID3D11Device* device, ID3D11DeviceContext* device_context) {
        return true;
    }

    void ImGui_ImplDX11_Shutdown() {}
    void ImGui_ImplDX11_NewFrame() {}
    void ImGui_ImplDX11_RenderDrawData(ImDrawData* draw_data) {}
}
