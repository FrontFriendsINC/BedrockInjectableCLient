#include "TabCombat.h"
#include <imgui.h>

static bool killaura = false;
static bool antiKnockback = false;
static bool hitboxExpander = false;
static float hitboxScale = 1.5f;
static bool criticalHit = false;

void TabCombat::Render() {
    ImGui::Text("Combat Features");
    ImGui::Separator();

    ImGui::Checkbox("Killaura##combat", &killaura);
    ImGui::Checkbox("Anti-Knockback##combat", &antiKnockback);
    ImGui::Checkbox("Critical Hit##combat", &criticalHit);

    ImGui::Separator();
    ImGui::Text("Hitbox Expander");
    ImGui::Checkbox("Enable##hitbox", &hitboxExpander);
    ImGui::SliderFloat("Scale##hitbox", &hitboxScale, 0.5f, 3.0f);
}
