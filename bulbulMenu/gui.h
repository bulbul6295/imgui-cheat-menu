#pragma once
#include "imgui.h"
#include "imgui_internal.h"
#include <map>
#include <string>

 
 
 

 
#define ICON_FA_CROSSHAIRS      "\xef\x81\x9b"
#define ICON_FA_SLIDERS_H       "\xef\x87\x9e"
#define ICON_FA_NETWORK_WIRED   "\xef\x9b\xbf"
#define ICON_FA_TARGET      "\xef\x80\x9b"
#define ICON_FA_EYE         "\xef\x81\xae"
#define ICON_FA_USER        "\xef\x80\x87"
#define ICON_FA_SHIELD      "\xef\x84\xb2"
#define ICON_FA_CODE        "\xef\x84\xa1"
#define ICON_FA_COG         "\xef\x80\x93"
#define ICON_FA_USERS       "\xef\x83\x80"
#define ICON_FA_WIFI        "\xef\x87\xab"
#define ICON_FA_FILE_CODE   "\xef\x87\x89"
#define ICON_FA_TERMINAL    "\xef\x84\xa0"
#define ICON_FA_BOX         "\xef\x91\xa6"

 
namespace UI {
     
    inline ImVec4 BG         = ImVec4(0.04f, 0.04f, 0.05f, 1.0f);   
    inline ImVec4 Card       = ImVec4(0.10f, 0.10f, 0.12f, 1.0f);
    inline ImVec4 CardHover  = ImVec4(0.14f, 0.14f, 0.16f, 1.0f);
    inline ImVec4 Border     = ImVec4(0.18f, 0.18f, 0.20f, 1.0f);
    
     
    inline ImVec4 Accent      = ImVec4(0.00f, 0.44f, 0.80f, 1.0f);   
    inline ImVec4 AccentHover = ImVec4(0.00f, 0.54f, 1.00f, 1.0f);
    inline ImVec4 AccentDim   = ImVec4(0.00f, 0.44f, 0.80f, 0.15f);
    
     
    inline ImVec4 Glow        = ImVec4(0.00f, 0.85f, 1.00f, 1.0f);   
    inline ImVec4 GlowDim     = ImVec4(0.00f, 0.85f, 1.00f, 0.3f);
    
    inline ImVec4 Green       = ImVec4(0.30f, 0.85f, 0.45f, 1.0f);
    inline ImVec4 Red         = ImVec4(0.85f, 0.35f, 0.35f, 1.0f);
    
     
    inline ImVec4 Text       = ImVec4(0.95f, 0.95f, 0.96f, 1.0f);
    inline ImVec4 TextDim    = ImVec4(0.55f, 0.55f, 0.58f, 1.0f);
    inline ImVec4 TextMuted  = ImVec4(0.35f, 0.35f, 0.38f, 1.0f);
}

struct Config {
    int Tab = 0;
    int SubTab = 0;
    
     
    bool Silent = false, Normal = false, Pro = false, Trigger = false;
    bool Spin = false, Wall = false, AutoRot = false;
    float HitChance = 100, FOV = 30;
    int Bone = 0, Type = 0;
    
     
    bool ESP = true, Names = true, Health = true, Weapon = true;
    bool Box = true, Skeleton = false, Distance = false;
    bool VehESP = false, VehNames = false, VehHealth = false;
    bool Crosshair = true, OBS = false;
    int BoxType = 0, SS = 0;
    
     
    float Speed = 1.0f;
    bool God = false, Air = false, InvisF = false, InvisV = false;
    bool FakeDead = false, FakeAim = false, FakeDuck = false;
    bool Rapid = false, NoSpread = false, NoReload = false;
    
     
    bool JAC = false, SAC = false, QAC = false;
    bool SpfSerial = false, SpfGPU = false, SpfCPU = false, SpfMAC = false;
    bool Net = false, Crash = false;
    
     
    bool Dump = false, Exec = false, Edit = false, Block = false, Deob = false;

     
    int Language = 0;  
    int Theme = 0;     
};

extern Config g_C;
extern ImFont* g_IconFont;

 
struct IDirect3DTexture9;
extern IDirect3DTexture9* g_LogoTexture;
extern IDirect3DTexture9* g_LogoWhite;
extern IDirect3DTexture9* g_LogoBlack;
extern int g_LogoWidth, g_LogoHeight;

 
void Render();

 
inline void RenderMenu() { Render(); }
