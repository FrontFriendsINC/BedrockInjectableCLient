#include "TabVisual.h"
#include <imgui.h>

static bool playerHighlight = false;
static bool playerESP = false;
static bool tracers = false;
static bool boundingBox = false;

void TabVisual::Render() {
    ImGui::Text("Visual Features");
    ImGui::Separator();

    ImGui::Checkbox("Player Highlight##visual", &playerHighlight);
    ImGui::Checkbox("Player ESP##visual", &playerESP);
    ImGui::Checkbox("Tracers##visual", &tracers);
    ImGui::Checkbox("Bounding Box##visual", &boundingBox);
}
