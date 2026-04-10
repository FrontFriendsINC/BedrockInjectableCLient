#include "GUIManager.h"
#include "Tabs/TabCombat.h"
#include "Tabs/TabVisual.h"
#include "Tabs/TabMovement.h"
#include "Tabs/TabPlayer.h"
#include "Tabs/TabMisc.h"
#include "../Core/Logger.h"

bool GUIManager::visible = false;
int GUIManager::currentTab = 0;

bool GUIManager::Initialize() {
    Logger::Log("GUIManager initialized");
    return true;
}

bool GUIManager::Shutdown() {
    Logger::Log("GUIManager shutdown");
    return true;
}

void GUIManager::Render() {
    if (!visible) return;

    ImGui::SetNextWindowSize(ImVec2(800, 600), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(100, 100), ImGuiCond_FirstUseEver);

    if (ImGui::Begin("MineHook", nullptr, ImGuiWindowFlags_NoMove)) {
        ImGui::SetWindowPos(ImVec2(100, 100));
        ImGui::SetWindowSize(ImVec2(800, 600));

        // Tab bar
        if (ImGui::BeginTabBar("##MainTabs", ImGuiTabBarFlags_None)) {
            if (ImGui::BeginTabItem("Combat")) {
                TabCombat::Render();
                ImGui::EndTabItem();
            }

            if (ImGui::BeginTabItem("Visual")) {
                TabVisual::Render();
                ImGui::EndTabItem();
            }

            if (ImGui::BeginTabItem("Movement")) {
                TabMovement::Render();
                ImGui::EndTabItem();
            }

            if (ImGui::BeginTabItem("Player")) {
                TabPlayer::Render();
                ImGui::EndTabItem();
            }

            if (ImGui::BeginTabItem("Misc")) {
                TabMisc::Render();
                ImGui::EndTabItem();
            }

            ImGui::EndTabBar();
        }

        ImGui::End();
    }
}
