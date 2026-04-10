#include "TabPlayer.h"
#include <imgui.h>

static bool autoFish = false;
static bool autoMine = false;
static bool autoEat = false;

void TabPlayer::Render() {
    ImGui::Text("Player Features");
    ImGui::Separator();

    ImGui::Checkbox("Auto Fish##player", &autoFish);
    ImGui::Checkbox("Auto Mine##player", &autoMine);
    ImGui::Checkbox("Auto Eat##player", &autoEat);
}
