// ImGui Implementation Stub
// For full functionality, download the real ImGui library from https://github.com/ocornut/imgui

#include "imgui.h"
#include <cstdarg>
#include <cstdio>

static ImGuiIO g_io;
static ImDrawData g_drawData;

namespace ImGui {

void CreateContext() {}
void DestroyContext() {}

bool Begin(const char* name, bool* p_open, int flags) { return true; }
void End() {}
void SetNextWindowSize(const float* size, int cond) {}
void SetNextWindowPos(const float* pos, int cond) {}
void SetWindowPos(const float* pos) {}
void SetWindowSize(const float* size) {}

bool Button(const char* label, const float* size) { return false; }
bool Checkbox(const char* label, bool* v) { return false; }
bool SliderFloat(const char* label, float* v, float v_min, float v_max, const char* format, int flags) { return false; }
bool InputFloat(const char* label, float* v, float step, float step_fast, const char* format, int flags) { return false; }

void Text(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
}

void Separator() {}

bool BeginTabBar(const char* str_id, int flags) { return true; }
void EndTabBar() {}
bool BeginTabItem(const char* label, bool* p_open, int flags) { return true; }
void EndTabItem() {}
bool TreeNode(const char* label) { return false; }
void TreePop() {}

void Render() {}
void NewFrame() {}

void StyleColorsDark(ImGuiStyle* dst) {}
void StyleColorsClassic(ImGuiStyle* dst) {}
void StyleColorsLight(ImGuiStyle* dst) {}

ImGuiIO& GetIO() { return g_io; }
ImDrawData* GetDrawData() { return &g_drawData; }

} // namespace ImGui
