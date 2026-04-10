#pragma once
#include <imgui.h>

class GUIManager {
public:
    static bool Initialize();
    static bool Shutdown();

    static void Render();
    static bool IsVisible() { return visible; }
    static void SetVisible(bool v) { visible = v; }
    static void ToggleVisibility() { visible = !visible; }

private:
    static bool visible;
    static int currentTab;

    static void RenderCombatTab();
    static void RenderVisualTab();
    static void RenderMovementTab();
    static void RenderPlayerTab();
    static void RenderMiscTab();
};
