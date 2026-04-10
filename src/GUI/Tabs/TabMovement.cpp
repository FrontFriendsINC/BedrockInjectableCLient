#include "TabMovement.h"
#include <imgui.h>

static bool sprint = false;
static bool fly = false;
static float flySpeed = 1.0f;
static bool autoJump = false;

void TabMovement::Render() {
    ImGui::Text("Movement Features");
    ImGui::Separator();

    ImGui::Checkbox("Sprint##movement", &sprint);
    ImGui::Checkbox("Fly##movement", &fly);
    if (fly) {
        ImGui::SliderFloat("Fly Speed##movement", &flySpeed, 0.1f, 5.0f);
    }
    ImGui::Checkbox("Auto Jump##movement", &autoJump);
}
