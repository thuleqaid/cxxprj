#ifndef __IMGUI_USER_H__
#define __IMGUI_USER_H__

#include "imgui/imgui_main.h"
#define IMGUI_DEFINE_MATH_OPERATORS
#include "imgui.h"
#include "imgui_app.h"

void construct_ui(ImGuiApp* app_opaque);
void hook_before_loop(ImGuiApp* app_opaque);
void hook_in_loop(ImGuiApp* app_opaque);
void hook_after_loop(ImGuiApp* app_opaque);

#endif /* __IMGUI_USER_H__ */