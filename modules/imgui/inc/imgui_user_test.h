#ifndef __IMGUI_USER_TEST_H__
#define __IMGUI_USER_TEST_H__

#ifdef IMGUI_MAIN_ENABLE_TEST_ENGINE
#include <string>
#include <vector>
#include "imgui_internal.h"
#include "imgui_te_context.h"
#include "imgui_capture_tool.h"

struct TestCaseRequest {
    std::string path;
    ImGuiTestItemInfo info;
    ImGuiTest* testcase=nullptr;
};

extern std::vector<TestCaseRequest> g_testdata;
extern ImGuiTestEngine* engine;

void RegisterAppMinimalTests(ImGuiTestEngine* e);

#endif /* IMGUI_MAIN_ENABLE_TEST_ENGINE */

#endif /* __IMGUI_USER_TEST_H__ */