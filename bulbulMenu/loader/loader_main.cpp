#include "../imgui/imgui.h"
#include "../imgui/imgui_impl_win32.h"
#include "../imgui/imgui_impl_dx9.h"
#include <d3d9.h>
#include <tchar.h>
#include "loader_gui.h"
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_GIF
#define STBI_ONLY_PNG
#define STBI_ONLY_JPEG
#include "../stb_image.h"
#include <vector>

 
static LPDIRECT3D9              g_pD3D = NULL;
static LPDIRECT3DDEVICE9        g_pd3dDevice = NULL;
static D3DPRESENT_PARAMETERS    g_d3dpp = {};

 
LPDIRECT3DTEXTURE9 g_LoaderLogoWhite = NULL;
LPDIRECT3DTEXTURE9 g_LoaderLogoBlack = NULL;
int g_LoaderLogoW = 0, g_LoaderLogoH = 0;

 
LPDIRECT3DTEXTURE9 g_LoaderBackground = NULL;
int g_LoaderBgW = 0, g_LoaderBgH = 0;

 
LPDIRECT3DTEXTURE9 g_HomeHero = NULL;
int g_HomeHeroW = 0, g_HomeHeroH = 0;

 
LPDIRECT3DTEXTURE9 g_GameLogoMTA = NULL;
LPDIRECT3DTEXTURE9 g_GameLogoRageMP = NULL;
LPDIRECT3DTEXTURE9 g_GameLogoFiveM = NULL;
LPDIRECT3DTEXTURE9 g_GameLogoRoblox = NULL;
int g_GameLogoW = 0, g_GameLogoH = 0;

 
LPDIRECT3DTEXTURE9 g_SessionBG = NULL;
int g_SessionBGW = 0, g_SessionBGH = 0;

 
std::vector<LPDIRECT3DTEXTURE9> g_SessionGifFrames;
std::vector<int> g_SessionGifDelays;   
int g_SessionGifW = 0, g_SessionGifH = 0;
int g_SessionGifCurrentFrame = 0;
float g_SessionGifTimer = 0.0f;

 
bool CreateDeviceD3D(HWND hWnd);
void CleanupDeviceD3D();
void ResetDevice();
LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

 
bool LoadLoaderTexture(const char* filename, LPDIRECT3DDEVICE9 device, LPDIRECT3DTEXTURE9* out_texture, int* out_width, int* out_height) {
    int width, height, channels;
    unsigned char* image_data = stbi_load(filename, &width, &height, &channels, 4);
    if (!image_data) return false;
    
    LPDIRECT3DTEXTURE9 texture;
     
    if (device->CreateTexture(width, height, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &texture, NULL) != D3D_OK) {
        stbi_image_free(image_data);
        return false;
    }
    
    D3DLOCKED_RECT rect;
    if (texture->LockRect(0, &rect, NULL, 0) == D3D_OK) {
        for (int y = 0; y < height; y++) {
            unsigned char* src = image_data + y * width * 4;
            unsigned char* dst = (unsigned char*)rect.pBits + y * rect.Pitch;
            for (int x = 0; x < width; x++) {
                dst[x * 4 + 0] = src[x * 4 + 2];
                dst[x * 4 + 1] = src[x * 4 + 1];
                dst[x * 4 + 2] = src[x * 4 + 0];
                dst[x * 4 + 3] = src[x * 4 + 3];
            }
        }
        texture->UnlockRect(0);
    }
    
    stbi_image_free(image_data);
    *out_texture = texture;
    *out_width = width;
    *out_height = height;
    return true;
}

 
bool LoadGifFrames(const char* filename, LPDIRECT3DDEVICE9 device) {
    FILE* f = fopen(filename, "rb");
    if (!f) return false;
    
    fseek(f, 0, SEEK_END);
    long fileSize = ftell(f);
    fseek(f, 0, SEEK_SET);
    
    unsigned char* fileData = (unsigned char*)malloc(fileSize);
    if (!fileData) { fclose(f); return false; }
    fread(fileData, 1, fileSize, f);
    fclose(f);
    
    int* delays = NULL;
    int width, height, frameCount, comp;
    
     
    unsigned char* gifData = stbi_load_gif_from_memory(fileData, fileSize, &delays, &width, &height, &frameCount, &comp, 4);
    free(fileData);
    
    if (!gifData || frameCount <= 0) {
        if (gifData) stbi_image_free(gifData);
        if (delays) stbi_image_free(delays);
        return false;
    }
    
    g_SessionGifW = width;
    g_SessionGifH = height;
    
     
    int frameSize = width * height * 4;
    for (int i = 0; i < frameCount; i++) {
        LPDIRECT3DTEXTURE9 texture;
        if (device->CreateTexture(width, height, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &texture, NULL) != D3D_OK) {
            continue;
        }
        
        D3DLOCKED_RECT rect;
        if (texture->LockRect(0, &rect, NULL, 0) == D3D_OK) {
            unsigned char* frameStart = gifData + i * frameSize;
            for (int y = 0; y < height; y++) {
                unsigned char* src = frameStart + y * width * 4;
                unsigned char* dst = (unsigned char*)rect.pBits + y * rect.Pitch;
                for (int x = 0; x < width; x++) {
                     
                    dst[x * 4 + 0] = src[x * 4 + 2];   
                    dst[x * 4 + 1] = src[x * 4 + 1];   
                    dst[x * 4 + 2] = src[x * 4 + 0];   
                    dst[x * 4 + 3] = src[x * 4 + 3];   
                }
            }
            texture->UnlockRect(0);
        }
        
        g_SessionGifFrames.push_back(texture);
        g_SessionGifDelays.push_back(delays ? delays[i] : 100);   
    }
    
    stbi_image_free(gifData);
    if (delays) stbi_image_free(delays);
    
    return g_SessionGifFrames.size() > 0;
}

int main(int, char**)
{
    WNDCLASSEX wc = { sizeof(WNDCLASSEX), CS_CLASSDC, WndProc, 0L, 0L, GetModuleHandle(NULL), NULL, NULL, NULL, NULL, _T("GXD Loader"), NULL };
    ::RegisterClassEx(&wc);
    HWND hwnd = ::CreateWindow(wc.lpszClassName, _T("GXDCHEATS Loader"), WS_OVERLAPPEDWINDOW, 100, 100, 640, 450, NULL, NULL, wc.hInstance, NULL);

    if (!CreateDeviceD3D(hwnd))
    {
        CleanupDeviceD3D();
        ::UnregisterClass(wc.lpszClassName, wc.hInstance);
        return 1;
    }

    ::ShowWindow(hwnd, SW_SHOWDEFAULT);
    ::UpdateWindow(hwnd);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    
     
    ImFontConfig fontConfig;
    fontConfig.OversampleH = 2;
    fontConfig.OversampleV = 2;
    fontConfig.PixelSnapH = false;
    
    ImFont* font = nullptr;
    font = io.Fonts->AddFontFromFileTTF("../fonts/Inter.ttf", 14.0f, &fontConfig);
    if (!font) font = io.Fonts->AddFontFromFileTTF("fonts/Inter.ttf", 14.0f, &fontConfig);
    if (!font) font = io.Fonts->AddFontFromFileTTF("C:/Windows/Fonts/segoeui.ttf", 14.0f, &fontConfig);
    if (!font) io.Fonts->AddFontDefault();
    
     
    ImFontConfig iconConfig;
    iconConfig.MergeMode = false;
    iconConfig.PixelSnapH = true;
    io.Fonts->AddFontFromFileTTF("../fonts/fa-solid-900.ttf", 18.0f, &iconConfig);

    ImGui_ImplWin32_Init(hwnd);
    ImGui_ImplDX9_Init(g_pd3dDevice);
    
     
    LoadLoaderTexture("../logo_white.png", g_pd3dDevice, &g_LoaderLogoWhite, &g_LoaderLogoW, &g_LoaderLogoH);
    LoadLoaderTexture("../logo_black.png", g_pd3dDevice, &g_LoaderLogoBlack, &g_LoaderLogoW, &g_LoaderLogoH);
    
     
    LoadLoaderTexture("loader_bg.png", g_pd3dDevice, &g_LoaderBackground, &g_LoaderBgW, &g_LoaderBgH);;
    
     
    LoadLoaderTexture("home_hero.png", g_pd3dDevice, &g_HomeHero, &g_HomeHeroW, &g_HomeHeroH);
    
     
    LoadLoaderTexture("game_mta.png", g_pd3dDevice, &g_GameLogoMTA, &g_GameLogoW, &g_GameLogoH);
    LoadLoaderTexture("game_ragemp.png", g_pd3dDevice, &g_GameLogoRageMP, &g_GameLogoW, &g_GameLogoH);
    LoadLoaderTexture("game_fivem.png", g_pd3dDevice, &g_GameLogoFiveM, &g_GameLogoW, &g_GameLogoH);
    LoadLoaderTexture("game_roblox.png", g_pd3dDevice, &g_GameLogoRoblox, &g_GameLogoW, &g_GameLogoH);
    
     
    if (!LoadGifFrames("session_bg.gif", g_pd3dDevice)) {
        LoadLoaderTexture("session_bg.png", g_pd3dDevice, &g_SessionBG, &g_SessionBGW, &g_SessionBGH);
    }

    bool done = false;
    while (!done)
    {
        MSG msg;
        while (::PeekMessage(&msg, NULL, 0U, 0U, PM_REMOVE))
        {
            ::TranslateMessage(&msg);
            ::DispatchMessage(&msg);
            if (msg.message == WM_QUIT)
                done = true;
        }
        if (done)
            break;

         
        if (g_SessionGifFrames.size() > 0) {
            float deltaTime = ImGui::GetIO().DeltaTime;
            g_SessionGifTimer += deltaTime * 1000.0f;   
            
            int currentDelay = g_SessionGifDelays[g_SessionGifCurrentFrame];
            if (currentDelay <= 10) currentDelay = 100;   
            
            if (g_SessionGifTimer >= currentDelay) {
                g_SessionGifTimer -= currentDelay;
                g_SessionGifCurrentFrame = (g_SessionGifCurrentFrame + 1) % g_SessionGifFrames.size();
            }
        }

        ImGui_ImplDX9_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

         
        RenderLoader();

        ImGui::EndFrame();
        g_pd3dDevice->SetRenderState(D3DRS_ZENABLE, FALSE);
        g_pd3dDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
        g_pd3dDevice->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
        
        D3DCOLOR clear_col = D3DCOLOR_RGBA(10, 10, 12, 255);
        g_pd3dDevice->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, clear_col, 1.0f, 0);
        
        if (g_pd3dDevice->BeginScene() >= 0)
        {
            ImGui::Render();
            ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
            g_pd3dDevice->EndScene();
        }
        HRESULT result = g_pd3dDevice->Present(NULL, NULL, NULL, NULL);

        if (result == D3DERR_DEVICELOST && g_pd3dDevice->TestCooperativeLevel() == D3DERR_DEVICENOTRESET)
            ResetDevice();
    }

    ImGui_ImplDX9_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    CleanupDeviceD3D();
    ::DestroyWindow(hwnd);
    ::UnregisterClass(wc.lpszClassName, wc.hInstance);

    return 0;
}

bool CreateDeviceD3D(HWND hWnd)
{
    if ((g_pD3D = Direct3DCreate9(D3D_SDK_VERSION)) == NULL)
        return false;

    ZeroMemory(&g_d3dpp, sizeof(g_d3dpp));
    g_d3dpp.Windowed = TRUE;
    g_d3dpp.SwapEffect = D3DSWAPEFFECT_DISCARD;
    g_d3dpp.BackBufferFormat = D3DFMT_UNKNOWN;
    g_d3dpp.EnableAutoDepthStencil = TRUE;
    g_d3dpp.AutoDepthStencilFormat = D3DFMT_D16;
    g_d3dpp.PresentationInterval = D3DPRESENT_INTERVAL_ONE;

    if (g_pD3D->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, hWnd, D3DCREATE_HARDWARE_VERTEXPROCESSING, &g_d3dpp, &g_pd3dDevice) < 0)
        return false;

    return true;
}

void CleanupDeviceD3D()
{
    if (g_pd3dDevice) { g_pd3dDevice->Release(); g_pd3dDevice = NULL; }
    if (g_pD3D) { g_pD3D->Release(); g_pD3D = NULL; }
}

void ResetDevice()
{
    ImGui_ImplDX9_InvalidateDeviceObjects();
    HRESULT hr = g_pd3dDevice->Reset(&g_d3dpp);
    if (hr == D3DERR_INVALIDCALL) {
         
    }
    ImGui_ImplDX9_CreateDeviceObjects();
}

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
        return true;

    switch (msg)
    {
    case WM_SIZE:
        if (g_pd3dDevice != NULL && wParam != SIZE_MINIMIZED)
        {
            g_d3dpp.BackBufferWidth = LOWORD(lParam);
            g_d3dpp.BackBufferHeight = HIWORD(lParam);
            ResetDevice();
        }
        return 0;
    case WM_SYSCOMMAND:
        if ((wParam & 0xfff0) == SC_KEYMENU)
            return 0;
        break;
    case WM_DESTROY:
        ::PostQuitMessage(0);
        return 0;
    }
    return ::DefWindowProc(hWnd, msg, wParam, lParam);
}
