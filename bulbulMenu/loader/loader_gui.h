#pragma once
#include <windows.h>
#include <d3d9.h>
#include "../imgui/imgui.h"
#include "../imgui/imgui_internal.h"
#include <vector>
#include <string>
#include <map>

 
 
 

 
enum LoaderTab {
    TAB_HOME = 0,
    TAB_PRODUCT,
    TAB_LIBRARY,    
    TAB_ACCOUNT,
    TAB_SETTINGS
};

 
enum ProductStatus {
    STATUS_UNDETECT = 0,
    STATUS_ON_UPDATE,
    STATUS_OWN_RISK,
    STATUS_UNAVAILABLE
};

 
struct Product {
    const char* name;
    const char* company;
    const char* description;
    ProductStatus status;
    bool isPremium;
    bool available;
};

 
struct OwnedProduct {
    const char* name;
    const char* gameName;
    int daysRemaining;
    bool isActive;
    ProductStatus status;
};

 
struct GameInfo {
    const char* name;
    const char* icon;   
    int productCount;
};

 
namespace LUI {
     
    inline ImVec4 BG         = ImVec4(0.04f, 0.04f, 0.06f, 1.0f);
    inline ImVec4 Card       = ImVec4(0.08f, 0.08f, 0.10f, 1.0f);
    inline ImVec4 CardHover  = ImVec4(0.10f, 0.10f, 0.14f, 1.0f);
    inline ImVec4 CardActive = ImVec4(0.12f, 0.12f, 0.18f, 1.0f);
    inline ImVec4 Border     = ImVec4(0.15f, 0.15f, 0.20f, 1.0f);
    
     
    inline ImVec4 Accent     = ImVec4(0.45f, 0.45f, 0.95f, 1.0f);   
    inline ImVec4 AccentDim  = ImVec4(0.45f, 0.45f, 0.95f, 0.15f);
    inline ImVec4 AccentGlow = ImVec4(0.45f, 0.45f, 0.95f, 0.30f);
    
     
    inline ImVec4 Green      = ImVec4(0.30f, 0.85f, 0.45f, 1.0f);   
    inline ImVec4 Yellow     = ImVec4(0.95f, 0.75f, 0.20f, 1.0f);   
    inline ImVec4 Orange     = ImVec4(0.95f, 0.50f, 0.20f, 1.0f);   
    inline ImVec4 Red        = ImVec4(0.85f, 0.25f, 0.25f, 1.0f);   
    
     
    inline ImVec4 Text       = ImVec4(1.0f, 1.0f, 1.0f, 0.95f);
    inline ImVec4 TextDim    = ImVec4(1.0f, 1.0f, 1.0f, 0.50f);
    inline ImVec4 TextMuted  = ImVec4(1.0f, 1.0f, 1.0f, 0.30f);
}

 
struct LoaderState {
    LoaderTab currentTab = TAB_HOME;
    LoaderTab prevTab = TAB_HOME;
    float tabTransition = 1.0f;
    
    int selectedGame = 0;
    int selectedProduct = 0;
    int activeSessionProduct = -1;   
    float sessionCardAnim = 0.0f;   
    float gameBarOffset = 0.0f;   
    
     
    int selectedLibraryProduct = -1;   
    float libraryDetailAnim = 0.0f;
    
     
    char username[64] = "";
    char password[64] = "";
    bool isLoggedIn = false;
    bool rememberMe = false;
    char displayName[64] = "";   
    char hwid[128] = "A1B2-C3D4-E5F6-G7H8-I9J0";   
    
     
    float loginCardAnim = 0.0f;
    float inputFocusAnim[2] = {0.0f, 0.0f};   
    float buttonHoverAnim[3] = {0.0f, 0.0f, 0.0f};   
    float profileCardAnim = 0.0f;
    float hwidCopyAnim = 0.0f;   
    
     
    char loginMessage[256] = "";
    float loginMsgTimer = 0.0f;
    bool loginMsgSuccess = false;   
    
     
    int theme = 0;   
    bool isDarkTheme = true;
    
     
    char notificationText[256] = "";
    float notificationTimer = 0.0f;
    bool showNotification = false;
};

extern LoaderState g_LS;

 
extern LPDIRECT3DTEXTURE9 g_LoaderLogoWhite;
extern LPDIRECT3DTEXTURE9 g_LoaderLogoBlack;
extern int g_LoaderLogoW, g_LoaderLogoH;

 
extern LPDIRECT3DTEXTURE9 g_LoaderBackground;
extern int g_LoaderBgW, g_LoaderBgH;

 
extern LPDIRECT3DTEXTURE9 g_HomeHero;
extern int g_HomeHeroW, g_HomeHeroH;

 
extern LPDIRECT3DTEXTURE9 g_GameLogoMTA;
extern LPDIRECT3DTEXTURE9 g_GameLogoRageMP;
extern LPDIRECT3DTEXTURE9 g_GameLogoFiveM;
extern LPDIRECT3DTEXTURE9 g_GameLogoRoblox;
extern int g_GameLogoW, g_GameLogoH;

 
extern LPDIRECT3DTEXTURE9 g_SessionBG;
extern int g_SessionBGW, g_SessionBGH;

 
extern std::vector<LPDIRECT3DTEXTURE9> g_SessionGifFrames;
extern int g_SessionGifCurrentFrame;
extern int g_SessionGifW, g_SessionGifH;

 
void RenderLoader();
void InitLoaderStyle();
void SetLoaderTheme(int theme);
