#pragma once
#ifndef IMGUI_H
#define IMGUI_H

namespace ImGui {

// Context management
void CreateContext();
void DestroyContext();

// ImGui window functions
bool Begin(const char* name, bool* p_open = nullptr, int flags = 0);
void End();
void SetNextWindowSize(const float* size, int cond = 0);
void SetNextWindowPos(const float* pos, int cond = 0);
void SetWindowPos(const float* pos);
void SetWindowSize(const float* size);

// Widgets
bool Button(const char* label, const float* size = nullptr);
bool Checkbox(const char* label, bool* v);
bool SliderFloat(const char* label, float* v, float v_min, float v_max, const char* format = "%.3f", int flags = 0);
bool InputFloat(const char* label, float* v, float step = 0.0f, float step_fast = 0.0f, const char* format = "%.3f", int flags = 0);
void Text(const char* fmt, ...);
void Separator();

// Tab/Tree
bool BeginTabBar(const char* str_id, int flags = 0);
void EndTabBar();
bool BeginTabItem(const char* label, bool* p_open = nullptr, int flags = 0);
void EndTabItem();
bool TreeNode(const char* label);
void TreePop();

// Styling
struct ImVec2 {
    float x, y;
    ImVec2() {}
    ImVec2(float _x, float _y) : x(_x), y(_y) {}
};

struct ImVec4 {
    float x, y, z, w;
    ImVec4() {}
    ImVec4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}
};

enum ImGuiCond {
    ImGuiCond_None = 0,
    ImGuiCond_Always = 1 << 0,
    ImGuiCond_Once = 1 << 1,
    ImGuiCond_FirstUseEver = 1 << 2,
};

enum ImGuiWindowFlags {
    ImGuiWindowFlags_NoMove = 1 << 0,
    ImGuiWindowFlags_NoResize = 1 << 1,
};

enum ImGuiTabBarFlags {
    ImGuiTabBarFlags_None = 0,
};

// Rendering
void Render();
void NewFrame();

// Style
void StyleColorsDark(ImGuiStyle* dst = nullptr);
void StyleColorsClassic(ImGuiStyle* dst = nullptr);
void StyleColorsLight(ImGuiStyle* dst = nullptr);

// IO
struct ImGuiIO {
    int ConfigFlags = 0;
};

ImGuiIO& GetIO();
ImDrawData* GetDrawData();

// Drawing
struct ImDrawData {
    int CmdListsCount = 0;
};

} // namespace ImGui

#define IMGUI_CHECKVERSION()

enum ImGuiConfigFlags {
    ImGuiConfigFlags_NavEnableKeyboard = 1 << 0,
};

#endif // IMGUI_H
