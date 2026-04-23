#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx9.h"
#include <d3d9.h>
#include <tchar.h>
#include <iostream>
#include "gui.h"

 
static bool g_ShowMenu = true;

 
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

 
static LPDIRECT3D9              g_pD3D = NULL;
static LPDIRECT3DDEVICE9        g_pd3dDevice = NULL;
static D3DPRESENT_PARAMETERS    g_d3dpp = {};

 
LPDIRECT3DTEXTURE9 g_LogoTexture = NULL;  
LPDIRECT3DTEXTURE9 g_LogoWhite = NULL;    
LPDIRECT3DTEXTURE9 g_LogoBlack = NULL;    
int g_LogoWidth = 0, g_LogoHeight = 0;

 
bool CreateDeviceD3D(HWND hWnd);
void CleanupDeviceD3D();
void ResetDevice();
LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

 
bool LoadTextureFromFile(const char* filename, LPDIRECT3DDEVICE9 device, LPDIRECT3DTEXTURE9* out_texture, int* out_width, int* out_height) {
    int width, height, channels;
    unsigned char* image_data = stbi_load(filename, &width, &height, &channels, 4);  
    if (!image_data) return false;
    
     
    LPDIRECT3DTEXTURE9 texture;
    if (device->CreateTexture(width, height, 1, D3DUSAGE_DYNAMIC, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &texture, NULL) != D3D_OK) {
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

int main(int, char**)
{
     
    AllocConsole();
    FILE* fDummy;
    freopen_s(&fDummy, "CONOUT$", "w", stdout);
    freopen_s(&fDummy, "CONOUT$", "w", stderr);
    std::cout << "=== GXD MENU - DEBUG MODE ===" << std::endl;
    std::cout << "[BILGI] Console hazir. Loglar burada gorunecek." << std::endl << std::endl;
    
    WNDCLASSEX wc = { sizeof(WNDCLASSEX), CS_CLASSDC, WndProc, 0L, 0L, GetModuleHandle(NULL), NULL, NULL, NULL, NULL, _T("ImGui Example"), NULL };
    ::RegisterClassEx(&wc);
    HWND hwnd = ::CreateWindow(wc.lpszClassName, _T("GXD Menu - DirectX 9"), WS_OVERLAPPEDWINDOW, 100, 100, 1280, 800, NULL, NULL, wc.hInstance, NULL);

    if (!hwnd) {
        std::cout << "[HATA] Window olusturulamadi!" << std::endl;
        return 1;
    }
    
    std::cout << "[BASARILI] Window olusturuldu." << std::endl;

    if (!CreateDeviceD3D(hwnd))
    {
        std::cout << "[HATA] DirectX9 device olusturulamadi!" << std::endl;
        CleanupDeviceD3D();
        ::UnregisterClass(wc.lpszClassName, wc.hInstance);
        return 1;
    }
    
    std::cout << "[BASARILI] DirectX9 device olusturuldu." << std::endl;

    ::ShowWindow(hwnd, SW_SHOWDEFAULT);
    ::UpdateWindow(hwnd);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    
     
    io.Fonts->Flags |= ImFontAtlasFlags_NoPowerOfTwoHeight;
    
     
    ImFontConfig fontConfig;
    fontConfig.OversampleH = 3;   
    fontConfig.OversampleV = 2;   
    fontConfig.PixelSnapH = false;   
    
    ImFont* mainFont = io.Fonts->AddFontFromFileTTF("fonts/Inter.ttf", 15.0f, &fontConfig);
    if (!mainFont) {
        std::cout << "[UYARI] Inter.ttf yuklenemedi, varsayilan font kullaniliyor." << std::endl;
    } else {
        std::cout << "[BASARILI] Inter.ttf yuklendi." << std::endl;
    }
    
     
    ImFontConfig iconConfig;
    iconConfig.OversampleH = 2;
    iconConfig.OversampleV = 2;
    iconConfig.PixelSnapH = false;
    iconConfig.MergeMode = false;   
    static const ImWchar iconRanges[] = { 0xf000, 0xf999, 0 };   
    extern ImFont* g_IconFont;
    g_IconFont = io.Fonts->AddFontFromFileTTF("fonts/fa-solid-900.ttf", 16.0f, &iconConfig, iconRanges);
    if (!g_IconFont) {
        std::cout << "[UYARI] fa-solid-900.ttf yuklenemedi, ikonlar gozukmeyebilir." << std::endl;
    } else {
        std::cout << "[BASARILI] fa-solid-900.ttf yuklendi." << std::endl;
    }
    
     
    if (io.Fonts->Fonts.Size == 0) {
        io.Fonts->AddFontDefault();
    }

    ImGui_ImplWin32_Init(hwnd);
    ImGui_ImplDX9_Init(g_pd3dDevice);
    
     
    int w1, h1, w2, h2;
    if (LoadTextureFromFile("logo_white.png", g_pd3dDevice, &g_LogoWhite, &w1, &h1)) {
        std::cout << "[BASARILI] logo_white.png yuklendi." << std::endl;
    } else {
        std::cout << "[UYARI] logo_white.png yuklenemedi." << std::endl;
    }
    
    if (LoadTextureFromFile("logo_black.png", g_pd3dDevice, &g_LogoBlack, &w2, &h2)) {
        std::cout << "[BASARILI] logo_black.png yuklendi." << std::endl;
    } else {
        std::cout << "[UYARI] logo_black.png yuklenemedi." << std::endl;
    }
    
    g_LogoTexture = g_LogoWhite;  
    g_LogoWidth = w1; g_LogoHeight = h1;
    
    std::cout << "\n[BILGI] Menu acildi. INSERT tusuna basarak menuyu acip kapatabilirsiniz." << std::endl;
    std::cout << "[BILGI] ESC tusuna basarak uygulamadan cikabilirsiniz.\n" << std::endl;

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

        ImGui_ImplDX9_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

         
        if (ImGui::IsKeyPressed(ImGuiKey_Insert)) {
            g_ShowMenu = !g_ShowMenu;
            std::cout << "[MENU] " << (g_ShowMenu ? "Acildi" : "Kapandi") << std::endl;
        }
        
        if (ImGui::IsKeyPressed(ImGuiKey_Escape)) {
            std::cout << "[CIKIS] ESC tusuna basildi, uygulama kapatiliyor..." << std::endl;
            done = true;
        }

         
        if (g_ShowMenu) {
            RenderMenu();
        }

        ImGui::EndFrame();
        g_pd3dDevice->SetRenderState(D3DRS_ZENABLE, FALSE);
        g_pd3dDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
        g_pd3dDevice->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
        
         
        D3DCOLOR clear_col = D3DCOLOR_RGBA(15, 15, 15, 255);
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
        std::cout << "[HATA] DirectX device reset basarisiz! Device durumu kontrol ediliyor..." << std::endl;
         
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
         
        if ((wParam & 0xfff0) == SC_CLOSE) {
            std::cout << "[UYARI] Window close butonu devre disi! ESC tusuna basin." << std::endl;
            return 0;
        }
        break;
    case WM_CLOSE:
         
        std::cout << "[UYARI] Window kapatma istegi engellendi! ESC tusuna basin." << std::endl;
        return 0;
    case WM_DESTROY:
        ::PostQuitMessage(0);
        return 0;
    }
    return ::DefWindowProc(hWnd, msg, wParam, lParam);
}
