#include "imgui_user.h"
#include "imgui_app.h"
#if defined(ENABLE_OPENCV)
#include "opencv2/opencv.hpp"
#include "common/utils.h"
#elif defined(ENABLE_SDL3)
#include "SDL3_image/SDL_image.h"
#include "GL/glu.h"
#include "nfd.hpp"
#include "common/utils.h"
#else
#include "common/image.h"
#endif

#ifdef ENABLE_OPENCV
static bool LoadImage_OpenCV(const std::string& utf8_path, cv::Mat &rgba, int flags = cv::IMREAD_COLOR) __attribute__((unused));
#endif
#ifdef IMGUI_APP_WIN32_DX11
static ID3D11ShaderResourceView* LoadImageFromFile(const char* filename, ImGuiApp_ImplWin32DX11* app, int& out_width, int& out_height) __attribute__((unused));
static ID3D11ShaderResourceView* CreateSRVFromRGBA(const unsigned char* image_data, int width, int height, ID3D11Device* device) __attribute__((unused));
static void ReleaseSRV(ID3D11ShaderResourceView** srv) __attribute__((unused));
#endif /* IMGUI_APP_WIN32_DX11 */
#ifdef IMGUI_APP_SDL3_GL3
static GLuint LoadSVGFromMemory(const std::string& data, int& out_width, int& out_height, int width, int height) __attribute__((unused));
static GLuint LoadTexture(const char* filename, int& out_width, int& out_height) __attribute__((unused));
static GLuint CreateTextureFromSurface(SDL_Surface* surfaceTex, int& out_width, int& out_height) __attribute__((unused));
static void ReleaseTexture(GLuint* texture_id) __attribute__((unused));
#endif
#define DEMO_SHOW_IMAGE
#if defined(DEMO_SHOW_IMAGE)
#if defined(IMGUI_APP_WIN32_DX11)
static ID3D11ShaderResourceView* g_srv = nullptr;
#elif defined(IMGUI_APP_SDL3_GL3)
static GLuint g_gluint = 0;
#endif
static int g_width = 0;
static int g_height = 0;
#endif
void construct_ui(ImGuiApp* app_opaque)
{
    IM_UNUSED(app_opaque);
    ImGui::ShowDemoWindow();
#if defined(DEMO_SHOW_IMAGE)
    ImGui::Begin("ImageViewer");
#if defined(IMGUI_APP_WIN32_DX11)
    ImGui::Image((ImTextureID)g_srv, ImVec2((float)g_width, (float)g_height));
#elif defined(IMGUI_APP_SDL3_GL3)
    ImGui::Image((ImTextureID)g_gluint, ImVec2((float)g_width, (float)g_height));
#endif
    ImGui::End();
#endif
}

void hook_before_loop(ImGuiApp* app_opaque)
{
    IM_UNUSED(app_opaque);
    // ImGui::StyleColorsDark();
    ImGui::StyleColorsLight();
    // ImGui::StyleColorsClassic();
#if defined(DEMO_SHOW_IMAGE)
#if defined(IMGUI_APP_WIN32_DX11)
    ImGuiApp_ImplWin32DX11* app = (ImGuiApp_ImplWin32DX11*)app_opaque;
    g_srv = LoadImageFromFile("test.png", app, g_width, g_height);
#elif defined(IMGUI_APP_SDL3_GL3)
    g_gluint = LoadTexture("test.png", g_width, g_height);
#endif
#endif
}

void hook_in_loop(ImGuiApp* app_opaque)
{
    IM_UNUSED(app_opaque);
}

void hook_after_loop(ImGuiApp* app_opaque)
{
    IM_UNUSED(app_opaque);
#if defined(DEMO_SHOW_IMAGE)
#if defined(IMGUI_APP_WIN32_DX11)
    ReleaseSRV(&g_srv);
#elif defined(IMGUI_APP_SDL3_GL3)
    ReleaseTexture(&g_gluint);
#endif
#endif
}

#ifdef ENABLE_OPENCV
static bool LoadImage_OpenCV(const std::string& utf8_path, cv::Mat &rgba, int flags)
{
    std::vector<uchar> buffer;
    if (!readRawFile(utf8_path, buffer)) {
        return false;
    }

    cv::Mat mat = cv::imdecode(buffer, flags);
    if (mat.empty()) {
        return false;
    }

    if (mat.channels() == 3) {
        cv::cvtColor(mat, rgba, cv::COLOR_BGR2RGBA);
    } else if (mat.channels() == 4) {
        cv::cvtColor(mat, rgba, cv::COLOR_BGRA2RGBA);
    } else if (mat.channels() == 1) {
        cv::cvtColor(mat, rgba, cv::COLOR_GRAY2RGBA);
    } else {
        return false;
    }

    if (!rgba.isContinuous()) {
        rgba = rgba.clone();
    }
    return true;
}
#endif
#ifdef IMGUI_APP_WIN32_DX11
// ImGui::Image((ImTextureID)imageSRV, ImVec2((float)imageWidth, (float)imageHeight));
static ID3D11ShaderResourceView* LoadImageFromFile(const char* filename, ImGuiApp_ImplWin32DX11* app, int& out_width, int& out_height)
{
    // 1. 读取文件
#ifdef ENABLE_OPENCV
    cv::Mat rgba;
    if (!LoadImage_OpenCV(filename, rgba))
        return nullptr;
    out_width  = rgba.cols;
    out_height = rgba.rows;
#else
    unsigned char* image_data = nullptr;
    if (!LoadImage_Stb(filename, &image_data, out_width, out_height))
        return nullptr;
#endif
    ID3D11ShaderResourceView* ptr_srv = nullptr;
    ID3D11Device* device = app ? app->pd3dDevice : nullptr;
#ifdef ENABLE_OPENCV
    ptr_srv = CreateSRVFromRGBA(rgba.data, out_width, out_height, device);
#else
    ptr_srv = CreateSRVFromRGBA(image_data, out_width, out_height, device);
    ReleaseImage_Stb(&image_data);
#endif
    return ptr_srv;
}
static ID3D11ShaderResourceView* CreateSRVFromRGBA(const unsigned char* image_data, int width, int height, ID3D11Device* device)
{
    if (!device || (nullptr == image_data)) return nullptr;

    D3D11_TEXTURE2D_DESC desc = {};
    desc.Width = width;
    desc.Height = height;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    desc.CPUAccessFlags = 0;

    D3D11_SUBRESOURCE_DATA subResource = {};
    subResource.pSysMem = image_data;
    subResource.SysMemPitch = desc.Width * 4;
    subResource.SysMemSlicePitch = 0;

    ID3D11Texture2D* pTexture = nullptr;
    HRESULT hr = device->CreateTexture2D(&desc, &subResource, &pTexture);
    if (FAILED(hr) || !pTexture) {
        return nullptr;
    }

    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
    srvDesc.Format = desc.Format;
    srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    srvDesc.Texture2D.MipLevels = desc.MipLevels;
    srvDesc.Texture2D.MostDetailedMip = 0;

    ID3D11ShaderResourceView* outSRV = nullptr;
    hr = device->CreateShaderResourceView(pTexture, &srvDesc, &outSRV);
    pTexture->Release();

    return SUCCEEDED(hr) ? outSRV : nullptr;
}
static void ReleaseSRV(ID3D11ShaderResourceView** srv)
{
    if ((srv != nullptr) && (*srv != nullptr)) {
        (*srv)->Release();
        *srv = nullptr;
    }
}
#endif /* IMGUI_APP_WIN32_DX11 */
#ifdef IMGUI_APP_SDL3_GL3
static GLuint LoadSVGFromMemory(const std::string& data, int& out_width, int& out_height, int width, int height)
{
    // 1. 将内存数据包成 IO 流（只读，用 ConstMem；若需修改内容可用 SDL_IOFromMem）
    SDL_IOStream* io = SDL_IOFromConstMem(data.data(), data.size());
    if (!io) {
        // SDL_Log("SDL_IOFromConstMem Failed: %s", SDL_GetError());
        return 0;
    }

    // 2. 从 IO 流加载 SVG 表面
    SDL_Surface* svg_surface = IMG_LoadSizedSVG_IO(io, width, height);
    SDL_CloseIO(io);  // 用完即关闭流

    return CreateTextureFromSurface(svg_surface, out_width, out_height);
}
static GLuint LoadTexture(const char* filename, int& out_width, int& out_height)
{
    SDL_Surface* surfaceTex = IMG_Load(filename);
    return CreateTextureFromSurface(surfaceTex, out_width, out_height);
}
static GLuint CreateTextureFromSurface(SDL_Surface* surfaceTex, int& out_width, int& out_height)
{
    GLuint texture;
    if(surfaceTex != nullptr)
    {
        glPixelStorei(GL_UNPACK_ALIGNMENT,4);
        glGenTextures(1,&texture);
        glBindTexture(GL_TEXTURE_2D,texture);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
        out_width = surfaceTex->w;
        out_height = surfaceTex->h;
        if (SDL_ISPIXELFORMAT_ALPHA(surfaceTex->format))
        {
            gluBuild2DMipmaps(GL_TEXTURE_2D,4,surfaceTex->w,surfaceTex->h,GL_RGBA,GL_UNSIGNED_BYTE,surfaceTex->pixels);
        }
        else
        {
            gluBuild2DMipmaps(GL_TEXTURE_2D,3,surfaceTex->w,surfaceTex->h,GL_RGB,GL_UNSIGNED_BYTE,surfaceTex->pixels);
        }
        SDL_DestroySurface(surfaceTex);
    }
    else
    {
        return 0;
    }
    return texture;
}
static void ReleaseTexture(GLuint* texture_id)
{
    if ((texture_id != nullptr) && (*texture_id != 0)) {
        glDeleteTextures(1, texture_id);
        *texture_id = 0;
    }
}
#endif /* IMGUI_APP_SDL3_GL3 */
