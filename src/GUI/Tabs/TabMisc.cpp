#include "TabMisc.h"
#include <imgui.h>

static bool debugInfo = false;

void TabMisc::Render() {
    ImGui::Text("Miscellaneous");
    ImGui::Separator();

    ImGui::Checkbox("Debug Info##misc", &debugInfo);

    ImGui::Separator();
    ImGui::Text("MineHook v1.0");
    ImGui::Text("Minecraft Bedrock Utility Client");

    if (debugInfo) {
        ImGui::Separator();
        ImGui::Text("Debug Information");
        ImGui::Text("Status: Running");
    }
}
