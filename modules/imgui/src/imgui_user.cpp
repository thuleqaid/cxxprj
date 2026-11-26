#include "imgui_user.h"
#include "imgui_app.h"
#ifdef ENABLE_OPENCV
#include "opencv2/opencv.hpp"
#include "common/utils.h"
#else
#include "common/image.h"
#endif

#ifdef ENABLE_OPENCV
static bool LoadImage_OpenCV(const std::string& utf8_path, cv::Mat &rgba, int flags = cv::IMREAD_COLOR) __attribute__((unused));
#endif
#ifdef IMGUI_APP_DX11
static ID3D11ShaderResourceView* LoadImageFromFile(const char* filename, ImGuiApp_ImplWin32DX11* app, int& out_width, int& out_height) __attribute__((unused));
static ID3D11ShaderResourceView* CreateSRVFromRGBA(const unsigned char* image_data, int width, int height, ID3D11Device* device) __attribute__((unused));
static void ReleaseSRV(ID3D11ShaderResourceView** srv) __attribute__((unused));
#endif /* IMGUI_APP_DX11 */
#define DEMO_SHOW_IMAGE
#ifdef DEMO_SHOW_IMAGE
static ID3D11ShaderResourceView* g_srv = nullptr;
static int g_width = 0;
static int g_height = 0;
#endif
void construct_ui(ImGuiApp* app_opaque)
{
    IM_UNUSED(app_opaque);
    // ImGuiApp_ImplWin32DX11* app = (ImGuiApp_ImplWin32DX11*)app_opaque;
    ImGui::ShowDemoWindow();
#ifdef DEMO_SHOW_IMAGE
    ImGui::Begin("ImageViewer");
    ImGui::Image((ImTextureID)g_srv, ImVec2((float)g_width, (float)g_height));
    ImGui::End();
#endif
}

void hook_before_loop(ImGuiApp* app_opaque)
{
    IM_UNUSED(app_opaque);
    // ImGui::StyleColorsDark();
    ImGui::StyleColorsLight();
    // ImGui::StyleColorsClassic();
#ifdef DEMO_SHOW_IMAGE
    ImGuiApp_ImplWin32DX11* app = (ImGuiApp_ImplWin32DX11*)app_opaque;
    g_srv = LoadImageFromFile("test.png", app, g_width, g_height);
#endif
}

void hook_in_loop(ImGuiApp* app_opaque)
{
    IM_UNUSED(app_opaque);
    // ImGuiApp_ImplWin32DX11* app = (ImGuiApp_ImplWin32DX11*)app_opaque;
}

void hook_after_loop(ImGuiApp* app_opaque)
{
    IM_UNUSED(app_opaque);
    // ImGuiApp_ImplWin32DX11* app = (ImGuiApp_ImplWin32DX11*)app_opaque;
#ifdef DEMO_SHOW_IMAGE
    ReleaseSRV(&g_srv);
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
#ifdef IMGUI_APP_DX11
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
#endif /* IMGUI_APP_DX11 */
