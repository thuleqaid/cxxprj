//-----------------------------------------------------------------------------
// Simple Dear ImGui App Framework (using standard backends)
//-----------------------------------------------------------------------------
// THIS IS FOR OUR OWN USE AND IS NOT SUPPORTED.
// IF YOU USE IT PLEASE DON'T ASK QUESTIONS. WE MAY CHANGE API AT ANY TIME.
//-----------------------------------------------------------------------------
// To use graphics backends, define one of the following in your project:
//   #define IMGUI_APP_WIN32_DX11
//   #define IMGUI_APP_SDL2_GL2
//   #define IMGUI_APP_SDL3_GL3
//   #define IMGUI_APP_GLFW_GL3
//-----------------------------------------------------------------------------
// IMPORTANT: BACKENDS IMPLEMENTATIONS ARE AUTOMATICALLY LINKED IN imgui_app.cpp
//-----------------------------------------------------------------------------

#pragma once

//#if defined(_WIN32) && !defined(IMGUI_APP_WIN32_DX11)
//#define IMGUI_APP_WIN32_DX11
//#endif

#include "imgui.h"  // for ImVec4 only

#ifdef IMGUI_APP_WIN32_DX11
#define IMGUI_APP_WIN32
#define IMGUI_APP_DX11
#endif

#ifdef IMGUI_APP_SDL2_GL2
#define IMGUI_APP_SDL2
#define IMGUI_APP_GL2
#endif

#ifdef IMGUI_APP_SDL2_GL3
#define IMGUI_APP_SDL2
#define IMGUI_APP_GL3
#endif

#ifdef IMGUI_APP_SDL3_GL3
#define IMGUI_APP_SDL3
#define IMGUI_APP_GL3
#endif

#ifdef IMGUI_APP_GLFW_GL3
#define IMGUI_APP_GLFW
#define IMGUI_APP_GL3
#endif

struct ImGuiApp
{
    bool    DpiAware = true;                            // [In]  InitCreateWindow()
    bool    SrgbFramebuffer = false;                    // [In]  InitCreateWindow()
    bool    Quit = false;                               // [In]  NewFrame()
    ImVec4  ClearColor = { 0.f, 0.f, 0.f, 1.f };        // [In]  Render()
    bool    MockViewports = false;                      // [In]  InitBackends()
    bool    MinimizeToTray = true;                      // [In] Hide window to tray when minimized
    bool    CloseToTray = false;                        // [In] Hide window to tray when closed
    bool    TrayIconEnabled = true;                     // [In] Enable tray icon
    float   DpiScale = 1.0f;                            // [Out] InitCreateWindow() / NewFrame()
    bool    Vsync = true;                               // [Out] Render()
    bool    TrayIconCreated = false;                    // [Out] Tray icon created

    bool    (*InitCreateWindow)(ImGuiApp* app, const char* window_title, ImVec2 window_size) = nullptr;
    void    (*InitBackends)(ImGuiApp* app) = nullptr;
    bool    (*NewFrame)(ImGuiApp* app) = nullptr;
    void    (*Render)(ImGuiApp* app) = nullptr;
    void    (*Present)(ImGuiApp* app) = nullptr;
    void    (*ShutdownCloseWindow)(ImGuiApp* app) = nullptr;
    void    (*ShutdownBackends)(ImGuiApp* app) = nullptr;
    void    (*Destroy)(ImGuiApp* app) = nullptr;
    bool    (*CaptureFramebuffer)(ImGuiApp* app, ImGuiViewport* viewport, int x, int y, int w, int h, unsigned int* pixels_rgba, void* user_data) = nullptr;
    void    (*ShowTrayTooltip)(ImGuiApp* app, const void* title, const void* message, unsigned int timeout_ms) = nullptr;
};

struct ImGuiApp_ImplNull : public ImGuiApp
{
    ImU64 LastTime = 0;
};

#ifdef IMGUI_APP_WIN32_DX11
// Include
#include "backends/imgui_impl_win32.h"
#include "backends/imgui_impl_dx11.h"
#include <d3d11.h>
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>
#include <tchar.h>
#include <stdlib.h>
#include <shellapi.h>

struct ImGuiApp_ImplWin32DX11 : public ImGuiApp
{
    HWND                    Hwnd = NULL;
    WNDCLASSEXW             WC = {};
    ID3D11Device*           pd3dDevice = NULL;
    ID3D11DeviceContext*    pd3dDeviceContext = NULL;
    IDXGISwapChain*         pSwapChain = NULL;
    ID3D11RenderTargetView* mainRenderTargetView = NULL;
    NOTIFYICONDATAW         NotifyIconData = {};
};
#endif // #ifdef IMGUI_APP_WIN32_DX11

#ifdef IMGUI_APP_SDL2
// Include
#include "backends/imgui_impl_sdl2.h"
#include <SDL.h>

#define SDL_HAS_PER_MONITOR_DPI  SDL_VERSION_ATLEAST(2,0,4)

struct ImGuiApp_ImplSDL2GLX : public ImGuiApp
{
    SDL_Window*     window;
    SDL_GLContext   gl_context;
    const char*     glsl_version;
};
#endif

#ifdef IMGUI_APP_SDL3
// Include
#include "backends/imgui_impl_sdl3.h"
#include <SDL3/SDL.h>

struct ImGuiApp_ImplSDL3GLX : public ImGuiApp
{
    SDL_Window*     window;
    SDL_GLContext   gl_context;
    const char*     glsl_version;
};
#endif

#ifdef IMGUI_APP_GLFW_GL3
// Include
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#undef Status

struct ImGuiApp_ImplGlfwGL3 : public ImGuiApp
{
    GLFWwindow* window;
    // Glfw_GLContext gl_context;
    const char* glsl_version;
};
#endif // #ifdef IMGUI_APP_GLFW_GL3

#ifdef IMGUI_HAS_VIEWPORT
// A virtual window
struct ImGui_ImplMockViewport_ViewportData
{
    ImGuiID     ID = 0;
    ImVec2      Pos;
    ImVec2      Size;
    char        Title[256] = ""; // There's no getter so we don't mind if the title is truncated
};

struct ImGui_ImplMockViewport_Data
{
    ImVector<ImGui_ImplMockViewport_ViewportData>   MockViewports;  // We can't store in viewport->PlatformUserData to allow combining with real backends.
    ImGuiID                                         FocusedViewportId = 0;
    ImGuiPlatformIO                                 OriginalPlatformIO;
};
#endif // #ifdef IMGUI_HAS_VIEWPORT

// Helper stub to store directly in ImGuiTestEngineIO::ScreenCaptureFunc when using test engine (prototype is same as ImGuiScreenCaptureFunc)
bool ImGuiApp_ScreenCaptureFunc(ImGuiID viewport_id, int x, int y, int w, int h, unsigned int* pixels, void* user_data);

//-----------------------------------------------------------------------------
// Create function for each Backends
// - In most case you can use the shortcut ImGuiApp_ImplCreate() which will be defined to the first available backend.
// - It is technically possible to compile with multiple backends simultaneously (very few users will care/need this).
//-----------------------------------------------------------------------------

#ifdef IMGUI_APP_WIN32_DX11
ImGuiApp* ImGuiApp_ImplWin32DX11_Create();
#ifndef ImGuiApp_ImplDefault_Create
#define ImGuiApp_ImplDefault_Create ImGuiApp_ImplWin32DX11_Create
#endif
#endif

#ifdef IMGUI_APP_SDL2_GL2
ImGuiApp* ImGuiApp_ImplSDL2GL2_Create();
#ifndef ImGuiApp_ImplDefault_Create
#define ImGuiApp_ImplDefault_Create ImGuiApp_ImplSDL2GL2_Create
#endif
#endif

#ifdef IMGUI_APP_SDL2_GL3
ImGuiApp* ImGuiApp_ImplSDL2GL3_Create();
#ifndef ImGuiApp_ImplDefault_Create
#define ImGuiApp_ImplDefault_Create ImGuiApp_ImplSDL2GL3_Create
#endif
#endif

#ifdef IMGUI_APP_SDL3_GL3
ImGuiApp* ImGuiApp_ImplSDL3GL3_Create();
#ifndef ImGuiApp_ImplDefault_Create
#define ImGuiApp_ImplDefault_Create ImGuiApp_ImplSDL3GL3_Create
#endif
#endif

#ifdef IMGUI_APP_GLFW_GL3
ImGuiApp* ImGuiApp_ImplGlfwGL3_Create();
#ifndef ImGuiApp_ImplDefault_Create
#define ImGuiApp_ImplDefault_Create ImGuiApp_ImplGlfwGL3_Create
#endif
#endif

// Dummy/Null Backend (last one in list so its only the default when there are no other backends compiled in)
ImGuiApp* ImGuiApp_ImplNull_Create();
#ifndef ImGuiApp_ImplDefault_Create
#define ImGuiApp_ImplDefault_Create ImGuiApp_ImplNull_Create
#endif

//-----------------------------------------------------------------------------
// Backend Implementations
//-----------------------------------------------------------------------------

#if IMGUI_APP_IMPLEMENTATION

// Always link with NULL backend
#if IMGUI_VERSION_NUM >= 19246
#include "backends/imgui_impl_null.cpp"
#endif

#if defined(IMGUI_APP_WIN32_DX11)
#include "backends/imgui_impl_win32.cpp"
#include "backends/imgui_impl_dx11.cpp"
#endif

// Renderer before Platform backends because SDL/GLFW tend to have their own GL stuff which can conflict.
#if defined(IMGUI_APP_SDL2_GL2) || defined(IMGUI_APP_GLFW_GL2)
#include "backends/imgui_impl_opengl2.cpp"
#endif

#if defined(IMGUI_APP_SDL2_GL3) || defined(IMGUI_APP_SDL3_GL3) || defined(IMGUI_APP_GLFW_GL3)
#include "backends/imgui_impl_opengl3.cpp"
#endif

#if defined(IMGUI_APP_SDL2_GL2) || defined(IMGUI_APP_SDL2_GL3)
#include "backends/imgui_impl_sdl2.cpp"
#ifdef Status // X11 headers are leaking this.
#endif
#endif

#if defined(IMGUI_APP_SDL3_GL3)
#include "backends/imgui_impl_sdl3.cpp"
#ifdef Status // X11 headers are leaking this.
#endif
#endif

#if defined(IMGUI_APP_GLFW_GL3)
#include "backends/imgui_impl_glfw.cpp"
#endif

#endif

//-----------------------------------------------------------------------------
