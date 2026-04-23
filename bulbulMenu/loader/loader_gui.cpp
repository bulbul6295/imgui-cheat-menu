#include "loader_gui.h"
#include <cmath>
#include <windows.h>

 
 
 
const char* REG_KEY = "SOFTWARE\\GXDLoader";

void SaveSettings() {
    HKEY hKey;
    if (RegCreateKeyExA(HKEY_CURRENT_USER, REG_KEY, 0, NULL, 0, KEY_WRITE, NULL, &hKey, NULL) == ERROR_SUCCESS) {
         
        DWORD theme = g_LS.theme;
        RegSetValueExA(hKey, "Theme", 0, REG_DWORD, (BYTE*)&theme, sizeof(DWORD));
        
         
        DWORD rememberMe = g_LS.rememberMe ? 1 : 0;
        RegSetValueExA(hKey, "RememberMe", 0, REG_DWORD, (BYTE*)&rememberMe, sizeof(DWORD));
        
         
        if (g_LS.rememberMe && strlen(g_LS.username) > 0) {
            RegSetValueExA(hKey, "Username", 0, REG_SZ, (BYTE*)g_LS.username, (DWORD)strlen(g_LS.username) + 1);
        }
        
        RegCloseKey(hKey);
    }
}

void LoadSettings() {
    HKEY hKey;
    if (RegOpenKeyExA(HKEY_CURRENT_USER, REG_KEY, 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        DWORD size = sizeof(DWORD);
        DWORD theme = 0;
        if (RegQueryValueExA(hKey, "Theme", NULL, NULL, (BYTE*)&theme, &size) == ERROR_SUCCESS) {
            g_LS.theme = (int)theme;
        }
        
        DWORD rememberMe = 0;
        if (RegQueryValueExA(hKey, "RememberMe", NULL, NULL, (BYTE*)&rememberMe, &size) == ERROR_SUCCESS) {
            g_LS.rememberMe = (rememberMe == 1);
        }
        
         
        if (g_LS.rememberMe) {
            size = sizeof(g_LS.username);
            RegQueryValueExA(hKey, "Username", NULL, NULL, (BYTE*)g_LS.username, &size);
        }
        
        RegCloseKey(hKey);
    }
}

 
 
 

 
#define ICON_FA_HOME        "\xef\x80\x95"
#define ICON_FA_BOX         "\xef\x91\xa6"
#define ICON_FA_BOOK        "\xef\x80\xad"    
#define ICON_FA_USER        "\xef\x80\x87"
#define ICON_FA_COG         "\xef\x80\x93"

LoaderState g_LS;

 
static std::map<ImGuiID, float> anim;
static std::map<ImGuiID, float> hover;

 
static Product g_Products[] = {
    {"COVCHEG",      "Covcheg",    "Premium cheat for RUST with all necessary functions.", STATUS_UNDETECT,   true,  true},
    {"Macro-hook",   "Macrosix",   "Advanced macro system for competitive gaming.",        STATUS_ON_UPDATE,  false, true},
    {"ARCANE",       "RelaxGame",  "Undetected aimbot with smooth visuals.",               STATUS_UNDETECT,   false, true},
    {"SMG SPOOFER",  "SimsTeam",   "Hardware ID spoofer for all games.",                   STATUS_OWN_RISK,   false, true},
    {"Stealth lite", "Alpha",      "Lightweight ESP and radar hack.",                      STATUS_UNAVAILABLE,false, false},
};
static const int g_ProductCount = sizeof(g_Products) / sizeof(g_Products[0]);

 
static OwnedProduct g_OwnedProducts[] = {
    {"GXD Premium",     "Multi Theft Auto", 45, true,  STATUS_UNDETECT},
    {"RAGE Aimbot",     "RAGE:MP",          12, false, STATUS_UNDETECT},
};
static const int g_OwnedProductCount = sizeof(g_OwnedProducts) / sizeof(g_OwnedProducts[0]);

 
static GameInfo g_Games[] = {
    {"Multi Theft Auto", "M", 8},
    {"RAGE:MP",          "R", 6},
    {"FiveM",            "F", 12},
    {"Roblox",           "X", 15},
};
static const int g_GameCount = sizeof(g_Games) / sizeof(g_Games[0]);

 
static float lerp(float a, float b, float t) { return a + (b - a) * t; }
static float ease(float t) { return t * t * (3.0f - 2.0f * t); }
static ImVec4 lerp4(const ImVec4& a, const ImVec4& b, float t) {
    return ImVec4(lerp(a.x, b.x, t), lerp(a.y, b.y, t), lerp(a.z, b.z, t), lerp(a.w, b.w, t));
}

 
 
 
void InitLoaderStyle() {
     
    LoadSettings();
    
    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowRounding = 12;
    s.ChildRounding = 10;
    s.FrameRounding = 8;
    s.PopupRounding = 8;
    s.ScrollbarRounding = 6;
    s.GrabRounding = 6;
    s.WindowPadding = ImVec2(0, 0);
    s.FramePadding = ImVec2(12, 8);
    s.ItemSpacing = ImVec2(8, 4);
    s.ScrollbarSize = 6;
    s.AntiAliasedLines = s.AntiAliasedFill = true;
    
    SetLoaderTheme(g_LS.theme);
}

 
void SetLoaderTheme(int theme) {
    g_LS.theme = theme;
    SaveSettings();   
    ImGuiStyle& s = ImGui::GetStyle();
    
    if (theme == 0) {  
        LUI::BG         = ImVec4(0.04f, 0.04f, 0.06f, 1.0f);
        LUI::Card       = ImVec4(0.08f, 0.08f, 0.10f, 1.0f);
        LUI::CardHover  = ImVec4(0.10f, 0.10f, 0.14f, 1.0f);
        LUI::CardActive = ImVec4(0.12f, 0.12f, 0.18f, 1.0f);
        LUI::Border     = ImVec4(0.15f, 0.15f, 0.20f, 1.0f);
        LUI::Text       = ImVec4(1.0f, 1.0f, 1.0f, 0.95f);
        LUI::TextDim    = ImVec4(1.0f, 1.0f, 1.0f, 0.50f);
        LUI::TextMuted  = ImVec4(1.0f, 1.0f, 1.0f, 0.30f);
    } else {  
        LUI::BG         = ImVec4(0.95f, 0.95f, 0.97f, 1.0f);
        LUI::Card       = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
        LUI::CardHover  = ImVec4(0.92f, 0.92f, 0.95f, 1.0f);
        LUI::CardActive = ImVec4(0.88f, 0.88f, 0.92f, 1.0f);
        LUI::Border     = ImVec4(0.85f, 0.85f, 0.88f, 1.0f);
        LUI::Text       = ImVec4(0.10f, 0.10f, 0.12f, 1.0f);
        LUI::TextDim    = ImVec4(0.40f, 0.40f, 0.45f, 1.0f);
        LUI::TextMuted  = ImVec4(0.60f, 0.60f, 0.65f, 1.0f);
    }
    
    s.Colors[ImGuiCol_WindowBg] = LUI::BG;
    s.Colors[ImGuiCol_ChildBg] = ImVec4(0,0,0,0);
    s.Colors[ImGuiCol_PopupBg] = LUI::Card;
    s.Colors[ImGuiCol_Text] = LUI::Text;
    s.Colors[ImGuiCol_Border] = LUI::Border;
    s.Colors[ImGuiCol_FrameBg] = LUI::Card;
    s.Colors[ImGuiCol_FrameBgHovered] = LUI::CardHover;
    s.Colors[ImGuiCol_FrameBgActive] = LUI::CardActive;
    s.Colors[ImGuiCol_Button] = LUI::Card;
    s.Colors[ImGuiCol_ButtonHovered] = LUI::CardHover;
    s.Colors[ImGuiCol_ButtonActive] = LUI::Accent;
}

 
 
 
static bool NavTab(const char* icon, const char* label, bool selected) {
    ImGuiWindow* w = ImGui::GetCurrentWindow();
    if (w->SkipItems) return false;
    
    ImGuiID id = w->GetID(label);
    ImFont* iconFont = ImGui::GetIO().Fonts->Fonts.Size > 1 ? ImGui::GetIO().Fonts->Fonts[1] : nullptr;
    
    float iconH = iconFont ? 22.0f : 0.0f;
    float textH = ImGui::CalcTextSize(label).y;
    float totalH = iconH + textH + 8;  
    float W = 80.0f;  
    
    ImVec2 p = w->DC.CursorPos;
    ImRect bb(p, ImVec2(p.x + W, p.y + totalH + 16));
    ImGui::ItemSize(bb);
    if (!ImGui::ItemAdd(bb, id)) return false;
    
    bool hov, held, clicked = ImGui::ButtonBehavior(bb, id, &hov, &held);
    
    float& a = anim[id];
    a = lerp(a, (selected || hov) ? 1.f : 0.f, 15.f * ImGui::GetIO().DeltaTime);  
    
     
    if (selected) {
         
        w->DrawList->AddLine(
            ImVec2(p.x + 10, p.y + totalH + 15),
            ImVec2(p.x + W - 10, p.y + totalH + 15),
            ImGui::GetColorU32(LUI::Accent),
            2.0f
        );
    } else if (a > 0.01f) {
         
        ImVec4 lineCol = LUI::TextDim;
        lineCol.w = 0.3f * a;
        w->DrawList->AddLine(
            ImVec2(p.x + 10, p.y + totalH + 15),
            ImVec2(p.x + W - 10, p.y + totalH + 15),
            ImGui::GetColorU32(lineCol),
            1.5f
        );
    }
    
     
    if (iconFont && icon) {
        ImGui::PushFont(iconFont);
        ImVec2 iconSize = ImGui::CalcTextSize(icon);
        ImVec4 iconCol = selected ? LUI::Accent : (hov ? LUI::Text : LUI::TextDim);
        w->DrawList->AddText(
            ImVec2(p.x + (W - iconSize.x) / 2, p.y + 8),
            ImGui::GetColorU32(iconCol),
            icon
        );
        ImGui::PopFont();
    }
    
     
    ImVec2 textSize = ImGui::CalcTextSize(label);
    ImVec4 textCol = selected ? LUI::Text : (hov ? LUI::Text : LUI::TextDim);
    w->DrawList->AddText(
        ImVec2(p.x + (W - textSize.x) / 2, p.y + iconH + 10),
        ImGui::GetColorU32(textCol),
        label
    );
    
    return clicked;
}

 
 
 
static void StatusBadge(ImVec2 pos, ProductStatus status) {
    ImDrawList* dl = ImGui::GetWindowDrawList();
    
    const char* text = "";
    ImVec4 color = LUI::Green;
    
    switch (status) {
        case STATUS_UNDETECT:   text = "UNDETECT";   color = LUI::Green;  break;
        case STATUS_ON_UPDATE:  text = "ON UPDATE";  color = LUI::Yellow; break;
        case STATUS_OWN_RISK:   text = "OWN RISK";   color = LUI::Orange; break;
        case STATUS_UNAVAILABLE: text = "OFFLINE";   color = LUI::Red;    break;
    }
    
    ImVec2 textSz = ImGui::CalcTextSize(text);
    float padX = 8, padY = 4;
    float w = textSz.x + padX * 2 + 12;  
    float h = textSz.y + padY * 2;
    
     
    ImVec4 bgCol = color; bgCol.w = 0.15f;
    dl->AddRectFilled(pos, ImVec2(pos.x + w, pos.y + h), ImGui::GetColorU32(bgCol), h/2);
    
     
    dl->AddCircleFilled(ImVec2(pos.x + 8, pos.y + h/2), 4, ImGui::GetColorU32(color));
    
     
    dl->AddText(ImVec2(pos.x + 18, pos.y + padY), ImGui::GetColorU32(color), text);
}

 
 
 
static bool ProductCard(Product& prod, int index, float cardW, float cardH) {
    ImGuiWindow* w = ImGui::GetCurrentWindow();
    if (w->SkipItems) return false;
    
    char idStr[32];
    sprintf_s(idStr, "##prod%d", index);
    ImGuiID id = w->GetID(idStr);
    
    ImVec2 p = w->DC.CursorPos;
    ImRect bb(p, ImVec2(p.x + cardW, p.y + cardH));
    ImGui::ItemSize(bb);
    if (!ImGui::ItemAdd(bb, id)) return false;
    
    bool hov, held, clicked = ImGui::ButtonBehavior(bb, id, &hov, &held);
    bool selected = (g_LS.selectedProduct == index);
    
    float& a = anim[id]; a = lerp(a, (selected || hov) ? 1.f : 0.f, 12.f * ImGui::GetIO().DeltaTime);
    
     
    ImVec4 bgCol = selected ? LUI::CardActive : (hov ? LUI::CardHover : LUI::Card);
    w->DrawList->AddRectFilled(p, ImVec2(p.x + cardW, p.y + cardH), ImGui::GetColorU32(bgCol), 12);
    
     
    if (selected) {
        w->DrawList->AddRect(p, ImVec2(p.x + cardW, p.y + cardH), ImGui::GetColorU32(LUI::Accent), 12, 0, 2);
    }
    
     
    float iconSize = 24;
    w->DrawList->AddCircleFilled(ImVec2(p.x + 20, p.y + 24), iconSize/2, ImGui::GetColorU32(LUI::Border));
    
     
    StatusBadge(ImVec2(p.x + cardW - 100, p.y + 12), prod.status);
    
     
    w->DrawList->AddText(ImGui::GetFont(), 16, ImVec2(p.x + 20, p.y + 50), 
        ImGui::GetColorU32(LUI::Text), prod.name);
    
     
    char companyText[64];
    sprintf_s(companyText, "From the company - %s", prod.company);
    w->DrawList->AddText(ImVec2(p.x + 20, p.y + 72), ImGui::GetColorU32(LUI::TextDim), companyText);
    
     
    float btnY = p.y + cardH - 35;
    w->DrawList->AddText(ImVec2(p.x + 20, btnY), 
        ImGui::GetColorU32(prod.available ? LUI::TextDim : LUI::Red), 
        prod.available ? "Available now" : "Not available");
    
     
    if (prod.available) {
        float btnX = p.x + cardW - 40;
        
         
        ImVec2 btnMin = ImVec2(btnX, btnY - 5);
        ImVec2 btnMax = ImVec2(btnX + 28, btnY + 20);
        ImVec2 mouse = ImGui::GetMousePos();
        bool btnHov = (mouse.x >= btnMin.x && mouse.x <= btnMax.x && 
                       mouse.y >= btnMin.y && mouse.y <= btnMax.y);
        bool btnClick = btnHov && ImGui::IsMouseClicked(0);
        
         
        static std::map<int, float> playBtnScale;
        static std::map<int, float> playBtnClick;
        
        float& btnScale = playBtnScale[index];
        float& clickAnim = playBtnClick[index];
        
         
        if (btnClick) clickAnim = 1.0f;
        clickAnim = lerp(clickAnim, 0.0f, 8.0f * ImGui::GetIO().DeltaTime);
        
         
        float targetScale = btnHov ? 1.15f : 1.0f;
        targetScale += clickAnim * 0.3f;  
        btnScale = lerp(btnScale, targetScale, 15.0f * ImGui::GetIO().DeltaTime);
        
         
        float cx = btnX + 14, cy = btnY + 7;
        float hw = 14 * btnScale, hh = 12.5f * btnScale;
        
         
        if (clickAnim > 0.01f) {
            ImVec4 glowCol = LUI::Accent;
            glowCol.w = clickAnim * 0.3f;
            w->DrawList->AddRectFilled(ImVec2(cx - hw - 4, cy - hh - 4), 
                ImVec2(cx + hw + 4, cy + hh + 4), 
                ImGui::GetColorU32(glowCol), 10 * btnScale);
        }
        
        w->DrawList->AddRectFilled(ImVec2(cx - hw, cy - hh), ImVec2(cx + hw, cy + hh), 
            ImGui::GetColorU32(LUI::Accent), 6 * btnScale);
        
         
        float ts = 5 * btnScale;
        w->DrawList->AddTriangleFilled(
            ImVec2(cx - ts * 0.8f, cy - ts),
            ImVec2(cx - ts * 0.8f, cy + ts),
            ImVec2(cx + ts, cy),
            IM_COL32(255, 255, 255, 255)
        );
    }
    
    if (clicked) g_LS.selectedProduct = index;
    return clicked;
}

 
 
 
static bool GameBarItem(GameInfo& game, int index, bool selected) {
    ImGuiWindow* w = ImGui::GetCurrentWindow();
    if (w->SkipItems) return false;
    
    char idStr[32];
    sprintf_s(idStr, "##game%d", index);
    ImGuiID id = w->GetID(idStr);
    
    float W = 140, H = 55;
    ImVec2 p = w->DC.CursorPos;
    ImRect bb(p, ImVec2(p.x + W, p.y + H));
    ImGui::ItemSize(bb);
    if (!ImGui::ItemAdd(bb, id)) return false;
    
    bool hov, held, clicked = ImGui::ButtonBehavior(bb, id, &hov, &held);
    
    float& a = anim[id]; a = lerp(a, (selected || hov) ? 1.f : 0.f, 12.f * ImGui::GetIO().DeltaTime);
    
     
    if (selected) {
        w->DrawList->AddRectFilled(p, ImVec2(p.x + W, p.y + H), ImGui::GetColorU32(LUI::Card), 8);
        w->DrawList->AddRect(p, ImVec2(p.x + W, p.y + H), ImGui::GetColorU32(LUI::Accent), 8, 0, 1);
    } else if (a > 0.01f) {
        ImVec4 col = LUI::Card; col.w = 0.5f * a;
        w->DrawList->AddRectFilled(p, ImVec2(p.x + W, p.y + H), ImGui::GetColorU32(col), 8);
    }
    
     
    float iconX = p.x + 12;
    float iconY = p.y + 6;
    float iconSize = 36;
    
    LPDIRECT3DTEXTURE9 logo = nullptr;
    if (strcmp(game.name, "Multi Theft Auto") == 0) logo = g_GameLogoMTA;
    else if (strcmp(game.name, "RAGE:MP") == 0) logo = g_GameLogoRageMP;
    else if (strcmp(game.name, "FiveM") == 0) logo = g_GameLogoFiveM;
    else if (strcmp(game.name, "Roblox") == 0) logo = g_GameLogoRoblox;
    
    if (logo) {
        w->DrawList->AddImage(
            (ImTextureID)logo,
            ImVec2(iconX, iconY),
            ImVec2(iconX + iconSize, iconY + iconSize),
            ImVec2(0, 0), ImVec2(1, 1)
        );
    }
    
     
    w->DrawList->AddText(ImVec2(iconX + iconSize + 10, p.y + 10), ImGui::GetColorU32(LUI::Text), game.name);
    
     
    char countText[48];
    sprintf_s(countText, "%d Products", game.productCount);
    w->DrawList->AddText(ImVec2(iconX + iconSize + 10, p.y + 28), ImGui::GetColorU32(LUI::TextDim), countText);
    
    return clicked;
}

 
 
 
static void RenderNotification() {
    if (!g_LS.showNotification) return;
    
    g_LS.notificationTimer -= ImGui::GetIO().DeltaTime;
    if (g_LS.notificationTimer <= 0) {
        g_LS.showNotification = false;
        return;
    }
    
    float alpha = (g_LS.notificationTimer > 0.5f) ? 1.0f : g_LS.notificationTimer * 2.0f;
    
    ImDrawList* dl = ImGui::GetForegroundDrawList();
    ImVec2 textSz = ImGui::CalcTextSize(g_LS.notificationText);
    
    float w = textSz.x + 60;
    float h = 60;
    float x = 20;
    float y = 20;
    
     
    ImVec4 bgCol = LUI::Card; bgCol.w = 0.95f * alpha;
    dl->AddRectFilled(ImVec2(x, y), ImVec2(x + w, y + h), ImGui::GetColorU32(bgCol), 10);
    
     
    dl->AddCircleFilled(ImVec2(x + 25, y + h/2), 12, ImGui::GetColorU32(LUI::Accent));
    
     
    ImVec4 textCol = LUI::Text; textCol.w = alpha;
    dl->AddText(ImVec2(x + 50, y + 12), ImGui::GetColorU32(textCol), "Installing components");
    
    ImVec4 dimCol = LUI::TextDim; dimCol.w = alpha;
    dl->AddText(ImVec2(x + 50, y + 32), ImGui::GetColorU32(dimCol), g_LS.notificationText);
    
     
    float progress = 1.0f - (g_LS.notificationTimer / 3.0f);
    dl->AddRectFilled(ImVec2(x, y + h - 4), ImVec2(x + w * progress, y + h), ImGui::GetColorU32(LUI::Accent), 2);
}

 
 
 
void RenderLoader() {
    static bool init = false;
    if (!init) {
        InitLoaderStyle();
        init = true;
    }
    
    ImGui::SetNextWindowPos(ImVec2(50, 50), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(900, 550));
    ImGui::Begin("##GXDLoader", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoResize);
    
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 wp = ImGui::GetWindowPos();
    ImVec2 ws = ImGui::GetWindowSize();
    
     
    ImVec4 borderCol = LUI::Border;
    borderCol.w = 0.3f;  
    dl->AddRect(wp, ImVec2(wp.x + ws.x, wp.y + ws.y), ImGui::GetColorU32(borderCol), 12, 0, 0.5f);
    
     
    if (g_LoaderBackground) {
        ImVec4 bgTint = ImVec4(1, 1, 1, 0.02f);  
        dl->AddImage(
            (ImTextureID)g_LoaderBackground,
            wp,
            ImVec2(wp.x + ws.x, wp.y + ws.y),
            ImVec2(0, 0),
            ImVec2(1, 1),
            ImGui::GetColorU32(bgTint)
        );
    }
    
     
    static LoaderTab lastTab = TAB_HOME;
    static float tabTransition = 1.0f;
    if (lastTab != g_LS.currentTab) {
        tabTransition = 0.0f;
        lastTab = g_LS.currentTab;
    }
    tabTransition = lerp(tabTransition, 1.0f, 8.0f * ImGui::GetIO().DeltaTime);
    
     
    float navH = 50;
    ImGui::SetCursorPos(ImVec2(20, 10));
    
     
    float logoX = wp.x + 12;
    float logoY = wp.y + 8;
    float logoDisplayH = 34;
    float logoDisplayW = (g_LoaderLogoW > 0) ? (logoDisplayH * g_LoaderLogoW / g_LoaderLogoH) : 34;
    
     
    LPDIRECT3DTEXTURE9 currentLogo = (g_LS.theme == 0) ? g_LoaderLogoBlack : g_LoaderLogoWhite;
    if (currentLogo) {
        dl->AddImage((ImTextureID)currentLogo, ImVec2(logoX, logoY), 
            ImVec2(logoX + logoDisplayW, logoY + logoDisplayH));
    } else {
         
        float hx = wp.x + 30, hy = wp.y + navH/2;
        for (int i = 0; i < 6; i++) {
            float angle1 = (i * 60.0f - 30.0f) * 3.14159f / 180.0f;
            float angle2 = ((i + 1) * 60.0f - 30.0f) * 3.14159f / 180.0f;
            dl->AddLine(ImVec2(hx + cosf(angle1) * 14, hy + sinf(angle1) * 14),
                       ImVec2(hx + cosf(angle2) * 14, hy + sinf(angle2) * 14),
                       ImGui::GetColorU32(LUI::Accent), 2);
        }
    }
    
     
     
    float navTabCount = g_LS.isLoggedIn ? 5 : 4;
    float tabWidth = navTabCount * 80;
    float tabStartX = (ws.x - tabWidth) / 2;
    ImGui::SetCursorPos(ImVec2(tabStartX, 10));
    
    if (NavTab(ICON_FA_HOME, "Home", g_LS.currentTab == TAB_HOME)) g_LS.currentTab = TAB_HOME;
    ImGui::SameLine();
    if (NavTab(ICON_FA_BOX, "Product", g_LS.currentTab == TAB_PRODUCT)) g_LS.currentTab = TAB_PRODUCT;
    ImGui::SameLine();
    
     
    if (g_LS.isLoggedIn) {
        if (NavTab(ICON_FA_BOOK, "Library", g_LS.currentTab == TAB_LIBRARY)) g_LS.currentTab = TAB_LIBRARY;
        ImGui::SameLine();
    }
    
    if (NavTab(ICON_FA_USER, "Account", g_LS.currentTab == TAB_ACCOUNT)) g_LS.currentTab = TAB_ACCOUNT;
    ImGui::SameLine();
    if (NavTab(ICON_FA_COG, "Settings", g_LS.currentTab == TAB_SETTINGS)) g_LS.currentTab = TAB_SETTINGS;
    
     
    if (g_LS.isLoggedIn) {
        float profileX = wp.x + ws.x - 160;
        float profileY = wp.y + 12;
        
         
        float avatarSize = 28;
        ImVec4 avatarBg = LUI::Accent; avatarBg.w = 0.3f;
        dl->AddCircleFilled(ImVec2(profileX + avatarSize/2, profileY + avatarSize/2), avatarSize/2, ImGui::GetColorU32(avatarBg));
        dl->AddCircle(ImVec2(profileX + avatarSize/2, profileY + avatarSize/2), avatarSize/2, ImGui::GetColorU32(LUI::Accent), 16, 1.5f);
        
        char initial[2] = {(char)toupper(g_LS.displayName[0]), 0};
        ImVec2 initSz = ImGui::CalcTextSize(initial);
        dl->AddText(ImVec2(profileX + (avatarSize - initSz.x) / 2, profileY + (avatarSize - initSz.y) / 2),
            ImGui::GetColorU32(LUI::Text), initial);
        
         
        dl->AddText(ImVec2(profileX + avatarSize + 8, profileY + 6),
            ImGui::GetColorU32(LUI::Text), g_LS.displayName);
    }
    
     
    float toggleW = 36, toggleH = 18;
    float toggleX = wp.x + ws.x - (g_LS.isLoggedIn ? 55 : 100);
    float toggleY = wp.y + navH/2 - toggleH/2;
    
     
    ImVec2 mousePos = ImGui::GetMousePos();
    bool themeHov = (mousePos.x >= toggleX && mousePos.x <= toggleX + toggleW && 
                     mousePos.y >= toggleY && mousePos.y <= toggleY + toggleH);
    
    static float toggleAnim = 0.0f;
    toggleAnim = lerp(toggleAnim, g_LS.theme == 0 ? 0.0f : 1.0f, 10.0f * ImGui::GetIO().DeltaTime);
    
     
    ImVec4 toggleBg = g_LS.theme == 0 ? ImVec4(0.25f, 0.25f, 0.3f, 0.8f) : ImVec4(0.6f, 0.6f, 0.65f, 0.8f);
    dl->AddRectFilled(ImVec2(toggleX, toggleY), ImVec2(toggleX + toggleW, toggleY + toggleH),
        ImGui::GetColorU32(toggleBg), toggleH / 2);
    
     
    if (themeHov) {
        dl->AddRect(ImVec2(toggleX, toggleY), ImVec2(toggleX + toggleW, toggleY + toggleH),
            ImGui::GetColorU32(LUI::Accent), toggleH / 2, 0, 1.5f);
    }
    
     
    float knobR = toggleH / 2 - 3;
    float knobX = toggleX + knobR + 4 + toggleAnim * (toggleW - 2 * (knobR + 4));
    float knobY = toggleY + toggleH / 2;
    
    ImVec4 knobCol = ImVec4(1, 1, 1, 0.95f);
    dl->AddCircleFilled(ImVec2(knobX, knobY), knobR, ImGui::GetColorU32(knobCol));
    
     
    if (g_LS.theme == 0) {
         
        dl->AddCircleFilled(ImVec2(knobX, knobY), 2, ImGui::GetColorU32(ImVec4(1, 0.8f, 0.2f, 1)));
    } else {
         
        dl->AddCircleFilled(ImVec2(knobX + 1, knobY - 1), 2, ImGui::GetColorU32(ImVec4(0.4f, 0.4f, 0.6f, 1)));
    }
    
     
    if (themeHov && ImGui::IsMouseClicked(0)) {
        g_LS.theme = 1 - g_LS.theme;
        SetLoaderTheme(g_LS.theme);
    }
    
     
    float contentY = navH + 10;
    float contentH = ws.y - contentY - 70;
    
     
    float slideOffset = (1.0f - ease(tabTransition)) * 30.0f;
    float contentAlpha = ease(tabTransition);
    
    ImGui::SetCursorPos(ImVec2(slideOffset, contentY));
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, contentAlpha);
    ImGui::BeginChild("##Content", ImVec2(ws.x, contentH), false);
    {
         
        if (g_LS.currentTab == TAB_HOME) {
             
            if (g_HomeHero) {
                float heroW = 350;
                float heroH = heroW * g_HomeHeroH / g_HomeHeroW;
                float heroX = wp.x + 40;
                float heroY = wp.y + contentY + 40;
                
                ImVec4 heroTint = ImVec4(1, 1, 1, 0.9f);
                dl->AddImage(
                    (ImTextureID)g_HomeHero,
                    ImVec2(heroX, heroY),
                    ImVec2(heroX + heroW, heroY + heroH),
                    ImVec2(0, 0),
                    ImVec2(1, 1),
                    ImGui::GetColorU32(heroTint)
                );
            }
            
             
            float rightX = wp.x + 420;
            float startY = wp.y + contentY + 80;
            
             
            dl->AddText(ImVec2(rightX, startY), 
                ImGui::GetColorU32(LUI::Accent), "GXDCHEATS PREMIUM");
            
             
            const char* title = "Elevate Your Gaming";
            dl->AddText(ImGui::GetFont(), 36, ImVec2(rightX, startY + 30), 
                ImGui::GetColorU32(LUI::Text), title);
            
             
            const char* subtitle = "Unlock unlimited potential with\nprofessional-grade tools";
            dl->AddText(ImVec2(rightX, startY + 80), 
                ImGui::GetColorU32(LUI::TextDim), subtitle);
            
             
            float featureY = startY + 140;
            const char* features[] = {
                "Undetected performance",
                "Premium support 24/7",
                "Regular updates"
            };
            
            for (int i = 0; i < 3; i++) {
                 
                dl->AddCircleFilled(ImVec2(rightX + 6, featureY + i * 25 + 8), 
                    4, ImGui::GetColorU32(LUI::Accent));
                    
                dl->AddText(ImVec2(rightX + 20, featureY + i * 25), 
                    ImGui::GetColorU32(LUI::Text), features[i]);
            }
            
             
            float btnY = featureY + 100;
            float btnW = 180, btnH = 44;
            
             
            ImVec2 btn1Min = ImVec2(rightX, btnY);
            ImVec2 btn1Max = ImVec2(rightX + btnW, btnY + btnH);
            ImVec2 mouse = ImGui::GetMousePos();
            bool btn1Hov = (mouse.x >= btn1Min.x && mouse.x <= btn1Max.x && 
                           mouse.y >= btn1Min.y && mouse.y <= btn1Max.y);
            
            if (btn1Hov && ImGui::IsMouseClicked(0)) {
                 
                ShellExecuteA(NULL, "open", "https://www.gxdsoftware.com", NULL, NULL, SW_SHOWNORMAL);
            }
            
            ImVec4 btn1Col = btn1Hov ? LUI::AccentGlow : LUI::Accent;
            btn1Col.w = btn1Hov ? 1.0f : 0.9f;
            dl->AddRectFilled(btn1Min, btn1Max, ImGui::GetColorU32(btn1Col), btnH/2);
            
            const char* btn1Text = "Get Started";
            ImVec2 btn1TextSz = ImGui::CalcTextSize(btn1Text);
            dl->AddText(ImVec2(rightX + (btnW - btn1TextSz.x)/2, btnY + (btnH - btn1TextSz.y)/2), 
                IM_COL32(255,255,255,255), btn1Text);
            
             
            ImVec2 btn2Min = ImVec2(rightX + btnW + 15, btnY);
            ImVec2 btn2Max = ImVec2(rightX + btnW + 15 + btnW, btnY + btnH);
            bool btn2Hov = (mouse.x >= btn2Min.x && mouse.x <= btn2Max.x && 
                           mouse.y >= btn2Min.y && mouse.y <= btn2Max.y);
            
            if (btn2Hov && ImGui::IsMouseClicked(0)) {
                 
                g_LS.currentTab = TAB_ACCOUNT;
            }
            
            ImVec4 btn2BorderCol = btn2Hov ? LUI::Text : LUI::TextDim;
            dl->AddRect(btn2Min, btn2Max, ImGui::GetColorU32(btn2BorderCol), btnH/2, 0, 1.5f);
            
            const char* btn2Text = "Sign In";
            ImVec2 btn2TextSz = ImGui::CalcTextSize(btn2Text);
            dl->AddText(ImVec2(btn2Min.x + (btnW - btn2TextSz.x)/2, btnY + (btnH - btn2TextSz.y)/2), 
                ImGui::GetColorU32(LUI::Text), btn2Text);
        }
        
         
        else if (g_LS.currentTab == TAB_PRODUCT) {
            float startY = wp.y + contentY + 20;
            
             
            if (g_LoaderBackground) {
                ImVec4 bgTint = ImVec4(1, 1, 1, 0.08f);
                dl->AddImage(
                    (ImTextureID)g_LoaderBackground,
                    ImVec2(wp.x, wp.y + contentY),
                    ImVec2(wp.x + ws.x, wp.y + ws.y - 70),
                    ImVec2(0, 0), ImVec2(1, 1),
                    ImGui::GetColorU32(bgTint)
                );
            }
            
             
            static std::map<int, float> cardHoverAnim;
            static std::map<int, float> cardScaleAnim;
            static std::map<int, float> playBtnPulse;
            static float sessionCloseAnim = 0.0f;
            static float backdropAnim = 0.0f;
            
             
            float targetAnim = (g_LS.activeSessionProduct >= 0) ? 1.0f : 0.0f;
            g_LS.sessionCardAnim = lerp(g_LS.sessionCardAnim, targetAnim, 8.0f * ImGui::GetIO().DeltaTime);
            backdropAnim = lerp(backdropAnim, targetAnim, 6.0f * ImGui::GetIO().DeltaTime);
            
             
            if (g_LS.activeSessionProduct >= 0 && (ImGui::IsKeyPressed(ImGuiKey_Escape) || ImGui::IsKeyPressed(ImGuiKey_Space))) {
                sessionCloseAnim = 1.0f;   
                g_LS.activeSessionProduct = -1;
            }
            
             
            sessionCloseAnim = lerp(sessionCloseAnim, 0.0f, 10.0f * ImGui::GetIO().DeltaTime);
            
             
            if (backdropAnim > 0.01f) {
                ImVec4 backdrop = ImVec4(0, 0, 0, backdropAnim * 0.5f);
                dl->AddRectFilled(
                    ImVec2(wp.x, wp.y + contentY),
                    ImVec2(wp.x + ws.x, wp.y + ws.y - 70),
                    ImGui::GetColorU32(backdrop),
                    0
                );
            }
            
             
            if (g_LS.sessionCardAnim > 0.01f && g_LS.activeSessionProduct >= 0 && g_LS.activeSessionProduct < g_ProductCount) {
                Product& sessionP = g_Products[g_LS.activeSessionProduct];
                
                float anim = ease(g_LS.sessionCardAnim);
                float sessionCardH = 320;   
                float sessionCardW = ws.x - 80;
                float sessionY = startY + 20;
                
                ImVec2 sessionMin = ImVec2(wp.x + 40, sessionY);
                ImVec2 sessionMax = ImVec2(wp.x + 40 + sessionCardW, sessionY + sessionCardH);
                
                 
                float bounce = sinf(g_LS.sessionCardAnim * 3.14159f) * 0.03f;  
                float scale = 0.80f + (anim * 0.20f) + bounce;
                float centerX = (sessionMin.x + sessionMax.x) / 2;
                float centerY = (sessionMin.y + sessionMax.y) / 2;
                float halfW = sessionCardW / 2 * scale;
                float halfH = sessionCardH / 2 * scale;
                
                sessionMin = ImVec2(centerX - halfW, centerY - halfH);
                sessionMax = ImVec2(centerX + halfW, centerY + halfH);
                
                 
                ImVec4 glowColor = LUI::Accent;
                glowColor.w = anim * 0.15f;
                for (int g = 0; g < 3; g++) {
                    float offset = (3 - g) * 8.0f;
                    glowColor.w = anim * 0.05f * (g + 1);
                    dl->AddRectFilled(
                        ImVec2(sessionMin.x - offset, sessionMin.y - offset),
                        ImVec2(sessionMax.x + offset, sessionMax.y + offset),
                        ImGui::GetColorU32(glowColor), 20
                    );
                }
                
                 
                 
                if (g_SessionGifFrames.size() > 0 && g_SessionGifCurrentFrame < g_SessionGifFrames.size()) {
                    LPDIRECT3DTEXTURE9 currentFrame = g_SessionGifFrames[g_SessionGifCurrentFrame];
                    if (currentFrame) {
                        ImVec4 bgTint = ImVec4(1, 1, 1, anim * 0.55f);   
                        dl->AddImageRounded(
                            (ImTextureID)currentFrame,
                            sessionMin, sessionMax,
                            ImVec2(0, 0), ImVec2(1, 1),
                            ImGui::GetColorU32(bgTint), 18
                        );
                    }
                }
                 
                else if (g_SessionBG) {
                    ImVec4 bgTint = ImVec4(1, 1, 1, anim * 0.35f);
                    dl->AddImageRounded(
                        (ImTextureID)g_SessionBG,
                        sessionMin, sessionMax,
                        ImVec2(0, 0), ImVec2(1, 1),
                        ImGui::GetColorU32(bgTint), 18
                    );
                }
                
                 
                ImVec4 cardBg = LUI::Card;
                cardBg.w = anim * 0.88f;
                dl->AddRectFilled(sessionMin, sessionMax, ImGui::GetColorU32(cardBg), 18);
                
                 
                ImVec4 gradTop = LUI::Accent; gradTop.w = anim * 0.08f;
                ImVec4 gradBottom = LUI::Card; gradBottom.w = 0;
                dl->AddRectFilledMultiColor(
                    sessionMin,
                    ImVec2(sessionMax.x, sessionMin.y + 100),
                    ImGui::GetColorU32(gradTop),
                    ImGui::GetColorU32(gradTop),
                    ImGui::GetColorU32(gradBottom),
                    ImGui::GetColorU32(gradBottom)
                );
                
                 
                static float borderPulse = 0.0f;
                borderPulse += ImGui::GetIO().DeltaTime * 2.0f;
                float pulseAlpha = 0.7f + sinf(borderPulse) * 0.3f;
                ImVec4 borderCol = LUI::Accent;
                borderCol.w = anim * pulseAlpha;
                dl->AddRect(sessionMin, sessionMax, ImGui::GetColorU32(borderCol), 18, 0, 2);
                
                 
                float closeSize = 32;
                float closeX = sessionMax.x - closeSize - 25;
                float closeY = sessionMin.y + 25;
                
                static float closeBtnAnim = 0.0f;
                ImVec2 closeMouse = ImGui::GetMousePos();
                bool closeHov = (closeMouse.x >= closeX && closeMouse.x <= closeX + closeSize &&
                                closeMouse.y >= closeY && closeMouse.y <= closeY + closeSize);
                closeBtnAnim = lerp(closeBtnAnim, closeHov ? 1.0f : 0.0f, 15.0f * ImGui::GetIO().DeltaTime);
                
                 
                if (closeBtnAnim > 0.01f) {
                    ImVec4 closeGlow = ImVec4(1, 0.3f, 0.3f, closeBtnAnim * 0.4f);
                    dl->AddCircleFilled(ImVec2(closeX + closeSize/2, closeY + closeSize/2), closeSize/2 + 4,
                        ImGui::GetColorU32(closeGlow));
                }
                
                 
                ImVec4 closeBg = closeHov ? ImVec4(1, 0.3f, 0.3f, anim * 0.9f) : ImVec4(1, 1, 1, anim * 0.15f);
                dl->AddCircleFilled(ImVec2(closeX + closeSize/2, closeY + closeSize/2), closeSize/2,
                    ImGui::GetColorU32(closeBg));
                
                 
                float xSize = 10 + closeBtnAnim * 2;
                float xCenterX = closeX + closeSize/2;
                float xCenterY = closeY + closeSize/2;
                float rot = closeBtnAnim * 0.2f;   
                dl->AddLine(ImVec2(xCenterX - xSize/2 + rot, xCenterY - xSize/2),
                    ImVec2(xCenterX + xSize/2 - rot, xCenterY + xSize/2),
                    ImGui::GetColorU32(ImVec4(1, 1, 1, anim)), 2.5f);
                dl->AddLine(ImVec2(xCenterX + xSize/2 - rot, xCenterY - xSize/2),
                    ImVec2(xCenterX - xSize/2 + rot, xCenterY + xSize/2),
                    ImGui::GetColorU32(ImVec4(1, 1, 1, anim)), 2.5f);
                
                if (closeHov && ImGui::IsMouseClicked(0)) {
                    sessionCloseAnim = 1.0f;
                    g_LS.activeSessionProduct = -1;
                }
                
                 
                ImVec4 hintCol = LUI::TextMuted;
                hintCol.w = anim * 0.7f;
                dl->AddText(ImVec2(sessionMin.x + 30, sessionMax.y - 25), 
                    ImGui::GetColorU32(hintCol), "Press SPACE or ESC to close");
                
                 
                const char* statusText = "";
                ImVec4 statusCol;
                if (sessionP.status == STATUS_UNDETECT) {
                    statusText = "UNDETECT";
                    statusCol = LUI::Green;
                } else if (sessionP.status == STATUS_ON_UPDATE) {
                    statusText = "ON UPDATE";
                    statusCol = LUI::Yellow;
                } else {
                    statusText = "UNAVAILABLE";
                    statusCol = LUI::Red;
                }
                statusCol.w = anim;
                
                 
                static float statusPulse = 0.0f;
                statusPulse += ImGui::GetIO().DeltaTime * 3.0f;
                float dotSize = 5 + sinf(statusPulse) * 1.5f;
                
                float badgeX = sessionMin.x + 30;
                float badgeY = sessionMin.y + 30;
                
                 
                ImVec2 badgeTextSz = ImGui::CalcTextSize(statusText);
                ImVec4 badgeBg = statusCol; badgeBg.w = anim * 0.15f;
                dl->AddRectFilled(
                    ImVec2(badgeX - 8, badgeY - 4),
                    ImVec2(badgeX + badgeTextSz.x + 25, badgeY + badgeTextSz.y + 6),
                    ImGui::GetColorU32(badgeBg), 6
                );
                
                dl->AddCircleFilled(ImVec2(badgeX + 2, badgeY + badgeTextSz.y/2 + 1), dotSize, ImGui::GetColorU32(statusCol));
                dl->AddText(ImVec2(badgeX + 15, badgeY), ImGui::GetColorU32(statusCol), statusText);
                
                 
                if (sessionP.isPremium) {
                    const char* premText = "★ Premium";
                    ImVec2 premSz = ImGui::CalcTextSize(premText);
                    float premW = premSz.x + 28;
                    float premH = premSz.y + 14;
                    float premX = sessionMax.x - premW - 90;
                    float premY = sessionMin.y + 26;
                    
                     
                    ImVec4 premGlow = ImVec4(1.0f, 0.7f, 0.2f, anim * 0.2f);
                    dl->AddRectFilled(ImVec2(premX - 4, premY - 4), ImVec2(premX + premW + 4, premY + premH + 4),
                        ImGui::GetColorU32(premGlow), 10);
                    
                    ImVec4 premCol = ImVec4(1.0f, 0.75f, 0.25f, anim);
                    ImVec4 premBg = premCol; premBg.w = anim * 0.18f;
                    
                    dl->AddRectFilled(ImVec2(premX, premY), ImVec2(premX + premW, premY + premH),
                        ImGui::GetColorU32(premBg), 8);
                    dl->AddRect(ImVec2(premX, premY), ImVec2(premX + premW, premY + premH),
                        ImGui::GetColorU32(premCol), 8, 0, 1.5f);
                    
                    dl->AddText(ImVec2(premX + 14, premY + 4), ImGui::GetColorU32(premCol), premText);
                }
                
                 
                static float titleSlide = 0.0f;
                titleSlide = lerp(titleSlide, anim, 10.0f * ImGui::GetIO().DeltaTime);
                
                ImVec4 textCol = LUI::Text;
                textCol.w = anim;
                float titleX = sessionMin.x + 30 + (1.0f - titleSlide) * 30;   
                dl->AddText(ImGui::GetFont(), 48, ImVec2(titleX, sessionMin.y + 75),
                    ImGui::GetColorU32(textCol), sessionP.name);
                
                 
                ImVec4 descCol = LUI::TextDim;
                descCol.w = anim * 0.9f;
                dl->AddText(ImVec2(sessionMin.x + 30, sessionMin.y + 140), ImGui::GetColorU32(descCol), sessionP.description);
                
                 
                const char* features[] = {"Undetected", "Premium Support", "Regular Updates"};
                float featureY = sessionMin.y + 175;
                for (int f = 0; f < 3; f++) {
                    float featureAnim = fminf(1.0f, fmaxf(0.0f, (anim - f * 0.1f) * 1.5f));
                    ImVec4 featureCol = LUI::TextDim; featureCol.w = featureAnim;
                    
                     
                    float checkX = sessionMin.x + 30;
                    float checkY = featureY + f * 28;
                    dl->AddCircleFilled(ImVec2(checkX + 6, checkY + 8), 5, ImGui::GetColorU32(ImVec4(LUI::Accent.x, LUI::Accent.y, LUI::Accent.z, featureAnim)));
                    dl->AddText(ImVec2(checkX + 20, checkY), ImGui::GetColorU32(featureCol), features[f]);
                }
                
                 
                float btnW = 200, btnH = 50;
                float btnX = sessionMax.x - btnW - 40;
                float btnY = sessionMax.y - btnH - 50;
                
                ImVec2 btnMin = ImVec2(btnX, btnY);
                ImVec2 btnMax = ImVec2(btnX + btnW, btnY + btnH);
                
                ImVec2 mouse = ImGui::GetMousePos();
                bool btnHov = (mouse.x >= btnMin.x && mouse.x <= btnMax.x &&
                              mouse.y >= btnMin.y && mouse.y <= btnMax.y);
                
                static float startBtnAnim = 0.0f;
                startBtnAnim = lerp(startBtnAnim, btnHov ? 1.0f : 0.0f, 15.0f * ImGui::GetIO().DeltaTime);
                
                 
                if (startBtnAnim > 0.01f) {
                    ImVec4 btnGlow = LUI::Accent;
                    btnGlow.w = anim * startBtnAnim * 0.4f;
                    dl->AddRectFilled(
                        ImVec2(btnMin.x - 6, btnMin.y - 6),
                        ImVec2(btnMax.x + 6, btnMax.y + 6),
                        ImGui::GetColorU32(btnGlow), 16
                    );
                }
                
                 
                ImVec4 btnBg1 = LUI::Accent;
                ImVec4 btnBg2 = LUI::Accent; btnBg2.x *= 0.7f; btnBg2.y *= 0.7f;
                btnBg1.w = anim * (0.7f + startBtnAnim * 0.3f);
                btnBg2.w = btnBg1.w;
                dl->AddRectFilledMultiColor(btnMin, btnMax,
                    ImGui::GetColorU32(btnBg1), ImGui::GetColorU32(btnBg1),
                    ImGui::GetColorU32(btnBg2), ImGui::GetColorU32(btnBg2));
                dl->AddRect(btnMin, btnMax, ImGui::GetColorU32(ImVec4(1, 1, 1, anim * 0.3f)), 12, 0, 1);
                
                const char* btnText = "▶  Start Session";
                ImVec2 btnTextSz = ImGui::CalcTextSize(btnText);
                float textScale = 1.0f + startBtnAnim * 0.05f;
                dl->AddText(ImVec2(btnX + (btnW - btnTextSz.x)/2, btnY + (btnH - btnTextSz.y)/2),
                    ImGui::GetColorU32(ImVec4(1, 1, 1, anim)), btnText);
                
                if (btnHov && ImGui::IsMouseClicked(0)) {
                    strcpy_s(g_LS.notificationText, "Session started!");
                    g_LS.notificationTimer = 3.0f;
                    g_LS.showNotification = true;
                }
                
                 
                if (g_LS.sessionCardAnim > 0.99f) {
                    startY += sessionCardH + 50;
                }
            }
            
             
            if (sessionCloseAnim > 0.01f) {
                float rippleSize = (1.0f - sessionCloseAnim) * 400.0f;
                ImVec4 rippleCol = LUI::Accent;
                rippleCol.w = sessionCloseAnim * 0.3f;
                float centerX = wp.x + ws.x / 2;
                float centerY = wp.y + contentY + 180;
                dl->AddCircle(ImVec2(centerX, centerY), rippleSize, ImGui::GetColorU32(rippleCol), 32, 3);
            }
            
             
            if (g_LS.sessionCardAnim < 0.5f) {
            
             
            ImVec4 sectionTitleCol = LUI::Text;
            sectionTitleCol.w = 1.0f - g_LS.sessionCardAnim;
            dl->AddText(ImGui::GetFont(), 18, ImVec2(wp.x + 30, startY), ImGui::GetColorU32(sectionTitleCol), "Recommended");
            
             
            float cardY = startY + 45;
            float cardW = 260, cardH = 175;
            float cardSpacing = 20;
            
            for (int i = 0; i < g_ProductCount && i < 3; i++) {
                float cardX = wp.x + 30 + i * (cardW + cardSpacing);
                Product& p = g_Products[i];
                
                ImVec2 cardMin = ImVec2(cardX, cardY);
                ImVec2 cardMax = ImVec2(cardX + cardW, cardY + cardH);
                
                ImVec2 mouse = ImGui::GetMousePos();
                bool cardHov = (mouse.x >= cardMin.x && mouse.x <= cardMax.x && 
                               mouse.y >= cardMin.y && mouse.y <= cardMax.y);
                
                 
                float& hoverA = cardHoverAnim[i];
                float& scaleA = cardScaleAnim[i];
                hoverA = lerp(hoverA, cardHov ? 1.0f : 0.0f, 12.0f * ImGui::GetIO().DeltaTime);
                scaleA = lerp(scaleA, cardHov ? 1.03f : 1.0f, 15.0f * ImGui::GetIO().DeltaTime);
                
                 
                float cardCenterX = (cardMin.x + cardMax.x) / 2;
                float cardCenterY = (cardMin.y + cardMax.y) / 2;
                float scaledHalfW = cardW / 2 * scaleA;
                float scaledHalfH = cardH / 2 * scaleA;
                ImVec2 scaledMin = ImVec2(cardCenterX - scaledHalfW, cardCenterY - scaledHalfH);
                ImVec2 scaledMax = ImVec2(cardCenterX + scaledHalfW, cardCenterY + scaledHalfH);
                
                 
                if (hoverA > 0.01f) {
                    ImVec4 cardGlow = LUI::Accent;
                    cardGlow.w = hoverA * 0.15f;
                    dl->AddRectFilled(
                        ImVec2(scaledMin.x - 6, scaledMin.y - 6),
                        ImVec2(scaledMax.x + 6, scaledMax.y + 6),
                        ImGui::GetColorU32(cardGlow), 16
                    );
                }
                
                 
                ImVec4 cardBg = lerp4(LUI::Card, LUI::CardHover, hoverA);
                dl->AddRectFilled(scaledMin, scaledMax, ImGui::GetColorU32(cardBg), 14);
                
                 
                ImVec4 gradTop = LUI::Accent; gradTop.w = hoverA * 0.08f;
                dl->AddRectFilledMultiColor(
                    scaledMin,
                    ImVec2(scaledMax.x, scaledMin.y + 50),
                    ImGui::GetColorU32(gradTop),
                    ImGui::GetColorU32(gradTop),
                    ImGui::GetColorU32(ImVec4(0, 0, 0, 0)),
                    ImGui::GetColorU32(ImVec4(0, 0, 0, 0))
                );
                
                 
                ImVec4 cardBorderCol = LUI::Accent;
                cardBorderCol.w = 0.3f + hoverA * 0.5f;
                dl->AddRect(scaledMin, scaledMax, ImGui::GetColorU32(cardBorderCol), 14, 0, 1 + hoverA);
                
                 
                const char* statusText = "";
                ImVec4 statusCol;
                if (p.status == STATUS_UNDETECT) {
                    statusText = "UNDETECT";
                    statusCol = LUI::Green;
                } else if (p.status == STATUS_ON_UPDATE) {
                    statusText = "ON UPDATE";
                    statusCol = LUI::Yellow;
                } else {
                    statusText = "UNAVAILABLE";
                    statusCol = LUI::Red;
                }
                
                ImVec2 badgeSz = ImGui::CalcTextSize(statusText);
                float badgeW = badgeSz.x + 20;
                float badgeH = badgeSz.y + 10;
                float badgeX = scaledMax.x - badgeW - 15;
                float badgeY = scaledMin.y + 15;
                
                ImVec4 badgeBg = statusCol; badgeBg.w = 0.18f;
                dl->AddRectFilled(ImVec2(badgeX, badgeY), ImVec2(badgeX + badgeW, badgeY + badgeH), 
                    ImGui::GetColorU32(badgeBg), 6);
                dl->AddRect(ImVec2(badgeX, badgeY), ImVec2(badgeX + badgeW, badgeY + badgeH), 
                    ImGui::GetColorU32(statusCol), 6, 0, 1);
                
                 
                float dotPulse = 4 + sinf((float)ImGui::GetTime() * 3.0f + i) * 1.0f;
                dl->AddCircleFilled(ImVec2(badgeX + 10, badgeY + badgeH/2), dotPulse, ImGui::GetColorU32(statusCol));
                dl->AddText(ImVec2(badgeX + 20, badgeY + 5), ImGui::GetColorU32(statusCol), statusText);
                
                 
                dl->AddText(ImGui::GetFont(), 22, ImVec2(scaledMin.x + 20, scaledMin.y + 55), 
                    ImGui::GetColorU32(LUI::Text), p.name);
                
                char companyText[64];
                sprintf_s(companyText, "by %s", p.company);
                dl->AddText(ImVec2(scaledMin.x + 20, scaledMin.y + 85), ImGui::GetColorU32(LUI::TextDim), companyText);
                
                dl->AddText(ImVec2(scaledMin.x + 20, scaledMax.y - 35), 
                    ImGui::GetColorU32(p.available ? LUI::TextDim : LUI::Red), 
                    p.available ? "Available now" : "Not available");
                
                 
                float playSize = 38;
                float playX = scaledMax.x - playSize - 18;
                float playY = scaledMax.y - playSize - 18;
                
                bool playHov = (mouse.x >= playX && mouse.x <= playX + playSize && 
                               mouse.y >= playY && mouse.y <= playY + playSize);
                
                float& playPulse = playBtnPulse[i];
                if (playHov) {
                    playPulse = lerp(playPulse, 1.2f, 12.0f * ImGui::GetIO().DeltaTime);
                } else {
                    playPulse = lerp(playPulse, 1.0f, 15.0f * ImGui::GetIO().DeltaTime);
                }
                
                float finalPlaySize = playSize * playPulse;
                float playCenterX = playX + playSize / 2;
                float playCenterY = playY + playSize / 2;
                
                 
                if (playHov) {
                    ImVec4 glow = LUI::Accent;
                    glow.w = 0.4f;
                    dl->AddCircleFilled(ImVec2(playCenterX, playCenterY), finalPlaySize/2 + 8, ImGui::GetColorU32(glow));
                }
                
                 
                ImVec4 playBg = playHov ? LUI::Accent : LUI::Card;
                dl->AddCircleFilled(ImVec2(playCenterX, playCenterY), finalPlaySize/2, ImGui::GetColorU32(playBg));
                
                 
                ImVec4 playBorderCol = playHov ? ImVec4(1, 1, 1, 0.5f) : LUI::Accent;
                dl->AddCircle(ImVec2(playCenterX, playCenterY), finalPlaySize/2, 
                    ImGui::GetColorU32(playBorderCol), 24, 2);
                
                 
                float triSize = finalPlaySize * 0.35f;
                ImU32 triColor = playHov ? IM_COL32(255,255,255,255) : ImGui::GetColorU32(LUI::Text);
                dl->AddTriangleFilled(
                    ImVec2(playCenterX - triSize/3, playCenterY - triSize/2),
                    ImVec2(playCenterX - triSize/3, playCenterY + triSize/2),
                    ImVec2(playCenterX + triSize*0.65f, playCenterY),
                    triColor
                );
                
                 
                if (playHov && ImGui::IsMouseClicked(0) && p.available) {
                    g_LS.activeSessionProduct = i;
                }
            }
            
             
            float gameY = cardY + cardH + 45;
            dl->AddText(ImGui::GetFont(), 18, ImVec2(wp.x + 30, gameY), ImGui::GetColorU32(LUI::Text), "Selected game");
            
             
            float gameBarY = gameY + 40;
            float gameBarW = 200, gameBarH = 65;
            
            for (int i = 0; i < g_GameCount; i++) {
                float gameX = wp.x + 30 + i * (gameBarW + 15);
                ImVec2 gameMin = ImVec2(gameX, gameBarY);
                ImVec2 gameMax = ImVec2(gameX + gameBarW, gameBarY + gameBarH);
                
                bool selected = (g_LS.selectedGame == i);
                ImVec2 mouse = ImGui::GetMousePos();
                bool gameHov = (mouse.x >= gameMin.x && mouse.x <= gameMax.x && 
                               mouse.y >= gameMin.y && mouse.y <= gameMax.y);
                
                 
                static std::map<int, float> gameHoverAnim;
                float& gHoverA = gameHoverAnim[i];
                gHoverA = lerp(gHoverA, (selected || gameHov) ? 1.0f : 0.0f, 12.0f * ImGui::GetIO().DeltaTime);
                
                 
                ImVec4 gameBg = LUI::Card;
                gameBg.w = 0.3f + gHoverA * 0.7f;
                dl->AddRectFilled(gameMin, gameMax, ImGui::GetColorU32(gameBg), 10);
                
                if (selected) {
                    dl->AddRect(gameMin, gameMax, ImGui::GetColorU32(LUI::Accent), 10, 0, 2);
                } else if (gHoverA > 0.01f) {
                    ImVec4 borderCol = LUI::Accent;
                    borderCol.w = gHoverA * 0.5f;
                    dl->AddRect(gameMin, gameMax, ImGui::GetColorU32(borderCol), 10, 0, 1.5f);
                }
                
                 
                float logoSize = 40;
                float logoX = gameX + 14;
                LPDIRECT3DTEXTURE9 logo = nullptr;
                if (i == 0) logo = g_GameLogoMTA;
                else if (i == 1) logo = g_GameLogoRageMP;
                else if (i == 2) logo = g_GameLogoFiveM;
                else if (i == 3) logo = g_GameLogoRoblox;
                
                if (logo) {
                    dl->AddImage((ImTextureID)logo, ImVec2(logoX, gameBarY + 12),
                        ImVec2(logoX + logoSize, gameBarY + 12 + logoSize), ImVec2(0, 0), ImVec2(1, 1));
                }
                
                 
                dl->AddText(ImVec2(logoX + logoSize + 12, gameBarY + 14), 
                    ImGui::GetColorU32(LUI::Text), g_Games[i].name);
                
                 
                char countText[48];
                sprintf_s(countText, "%d Products", g_Games[i].productCount);
                dl->AddText(ImVec2(logoX + logoSize + 12, gameBarY + 36), 
                    ImGui::GetColorU32(LUI::TextDim), countText);
                
                if (gameHov && ImGui::IsMouseClicked(0)) {
                    g_LS.selectedGame = i;
                }
            }
            
            }  
        }
        
         
        else if (g_LS.currentTab == TAB_LIBRARY) {
            ImDrawList* dl = ImGui::GetWindowDrawList();
            ImVec2 wp = ImGui::GetWindowPos();
            ImVec2 ws = ImGui::GetWindowSize();
            float dt = ImGui::GetIO().DeltaTime;
            ImVec2 mouse = ImGui::GetMousePos();
            
             
            static float libraryCardAnim = 0.0f;
            static float productHoverAnim[10] = {0};
            libraryCardAnim = lerp(libraryCardAnim, 1.0f, 6.0f * dt);
            float anim = ease(libraryCardAnim);
            
             
            bool showDetail = (g_LS.selectedLibraryProduct >= 0);
            g_LS.libraryDetailAnim = lerp(g_LS.libraryDetailAnim, showDetail ? 1.0f : 0.0f, 8.0f * dt);
            
             
            if (g_LS.libraryDetailAnim < 0.1f && !showDetail) {
                 
                float py = 20;
                const char* title = "My Library";
                ImVec4 libTitleCol = LUI::Text; libTitleCol.w = anim;
                dl->AddText(ImGui::GetFont(), 22, ImVec2(wp.x + 30, wp.y + 70 + py),
                    ImGui::GetColorU32(libTitleCol), title);
                
                const char* subtitle = "Select a product to launch";
                ImVec4 libSubCol = LUI::TextDim; libSubCol.w = anim * 0.7f;
                dl->AddText(ImVec2(wp.x + 30, wp.y + 70 + py + 30),
                    ImGui::GetColorU32(libSubCol), subtitle);
                py += 70;
                
                 
                float cardStartY = wp.y + 70 + py;
                float cardW = ws.x - 60;
                float cardH = 100;
                float cardX = wp.x + 30;
                
                for (int i = 0; i < g_OwnedProductCount; i++) {
                    OwnedProduct& prod = g_OwnedProducts[i];
                    float cardY = cardStartY + i * (cardH + 15);
                    
                    ImVec2 cardMin = ImVec2(cardX, cardY);
                    ImVec2 cardMax = ImVec2(cardX + cardW, cardY + cardH);
                    
                    bool cardHov = (mouse.x >= cardMin.x && mouse.x <= cardMax.x &&
                                   mouse.y >= cardMin.y && mouse.y <= cardMax.y);
                    productHoverAnim[i] = lerp(productHoverAnim[i], cardHov ? 1.0f : 0.0f, 12.0f * dt);
                    
                     
                    if (cardHov) {
                        ImVec4 glowCol = LUI::Accent; glowCol.w = productHoverAnim[i] * 0.25f;
                        dl->AddRectFilled(ImVec2(cardMin.x - 4, cardMin.y - 4),
                            ImVec2(cardMax.x + 4, cardMax.y + 4), ImGui::GetColorU32(glowCol), 14);
                    }
                    
                     
                    ImVec4 cardBg = LUI::Card; cardBg.w = anim * 0.95f;
                    dl->AddRectFilled(cardMin, cardMax, ImGui::GetColorU32(cardBg), 12);
                    
                     
                    ImVec4 borderCol = cardHov ? LUI::Accent : LUI::Border;
                    borderCol.w = anim * (0.4f + productHoverAnim[i] * 0.5f);
                    dl->AddRect(cardMin, cardMax, ImGui::GetColorU32(borderCol), 12, 0, 1.5f);
                    
                     
                    float iconSize = 60;
                    float iconX = cardX + 20;
                    float iconY = cardY + (cardH - iconSize) / 2;
                    
                    LPDIRECT3DTEXTURE9 logo = nullptr;
                    if (strcmp(prod.gameName, "Multi Theft Auto") == 0) logo = g_GameLogoMTA;
                    else if (strcmp(prod.gameName, "RAGE:MP") == 0) logo = g_GameLogoRageMP;
                    
                    if (logo) {
                        dl->AddImage((ImTextureID)logo, ImVec2(iconX, iconY),
                            ImVec2(iconX + iconSize, iconY + iconSize));
                    }
                    
                     
                    float infoX = iconX + iconSize + 25;
                    
                     
                    ImVec4 prodNameCol = LUI::Text; prodNameCol.w = anim;
                    dl->AddText(ImGui::GetFont(), 18, ImVec2(infoX, cardY + 22),
                        ImGui::GetColorU32(prodNameCol), prod.name);
                    
                     
                    ImVec4 gameNameCol = LUI::TextDim; gameNameCol.w = anim * 0.7f;
                    dl->AddText(ImVec2(infoX, cardY + 46),
                        ImGui::GetColorU32(gameNameCol), prod.gameName);
                    
                     
                    char daysText[64];
                    sprintf_s(daysText, "%d days remaining", prod.daysRemaining);
                    ImVec4 daysCol = prod.daysRemaining > 30 ? LUI::Green : 
                                    (prod.daysRemaining > 7 ? LUI::Yellow : LUI::Red);
                    daysCol.w = anim;
                    dl->AddText(ImVec2(infoX, cardY + 66),
                        ImGui::GetColorU32(daysCol), daysText);
                    
                     
                    float badgeW = 80, badgeH = 26;
                    float badgeX = cardMax.x - badgeW - 50;
                    float badgeY = cardY + (cardH - badgeH) / 2;
                    
                    ImVec4 statusBg = LUI::Green; statusBg.w = anim * 0.2f;
                    dl->AddRectFilled(ImVec2(badgeX, badgeY), ImVec2(badgeX + badgeW, badgeY + badgeH),
                        ImGui::GetColorU32(statusBg), 5);
                    
                    const char* statusText = "UNDETECT";
                    ImVec2 statusSz = ImGui::CalcTextSize(statusText);
                    dl->AddText(ImVec2(badgeX + (badgeW - statusSz.x) / 2, badgeY + (badgeH - statusSz.y) / 2),
                        ImGui::GetColorU32(ImVec4(LUI::Green.x, LUI::Green.y, LUI::Green.z, anim)), statusText);
                    
                     
                    float arrowX = cardMax.x - 25;
                    float arrowY = cardY + cardH / 2;
                    ImVec4 arrowCol = cardHov ? LUI::Accent : LUI::TextDim;
                    arrowCol.w = anim;
                    dl->AddTriangleFilled(
                        ImVec2(arrowX - 5, arrowY - 8),
                        ImVec2(arrowX - 5, arrowY + 8),
                        ImVec2(arrowX + 7, arrowY),
                        ImGui::GetColorU32(arrowCol)
                    );
                    
                     
                    if (cardHov && ImGui::IsMouseClicked(0)) {
                        g_LS.selectedLibraryProduct = i;
                    }
                }
            }
             
            else if (g_LS.selectedLibraryProduct >= 0) {
                float detailAnim = ease(g_LS.libraryDetailAnim);
                OwnedProduct& prod = g_OwnedProducts[g_LS.selectedLibraryProduct];
                
                 
                float cardW = 380;
                float cardH = 280;
                float cardX = wp.x + (ws.x - cardW) / 2;
                float cardY = wp.y + 90;
                
                 
                float scale = 0.9f + detailAnim * 0.1f;
                float centerX = cardX + cardW / 2;
                float centerY = cardY + cardH / 2;
                cardW *= scale; cardH *= scale;
                cardX = centerX - cardW / 2;
                cardY = centerY - cardH / 2;
                
                ImVec2 cardMin = ImVec2(cardX, cardY);
                ImVec2 cardMax = ImVec2(cardX + cardW, cardY + cardH);
                
                 
                ImVec4 glowCol = LUI::Accent; glowCol.w = detailAnim * 0.2f;
                dl->AddRectFilled(ImVec2(cardMin.x - 4, cardMin.y - 4),
                    ImVec2(cardMax.x + 4, cardMax.y + 4), ImGui::GetColorU32(glowCol), 14);
                
                 
                if (g_SessionGifFrames.size() > 0 && g_SessionGifCurrentFrame < (int)g_SessionGifFrames.size()) {
                    LPDIRECT3DTEXTURE9 currentFrame = g_SessionGifFrames[g_SessionGifCurrentFrame];
                    if (currentFrame) {
                        ImVec4 bgTint = ImVec4(1, 1, 1, detailAnim * 0.4f);
                        dl->AddImageRounded(
                            (ImTextureID)currentFrame,
                            cardMin, cardMax,
                            ImVec2(0, 0), ImVec2(1, 1),
                            ImGui::GetColorU32(bgTint), 16
                        );
                    }
                }
                
                 
                ImVec4 cardBg = LUI::Card; cardBg.w = detailAnim * 0.85f;
                dl->AddRectFilled(cardMin, cardMax, ImGui::GetColorU32(cardBg), 16);
                
                 
                ImVec4 borderCol = LUI::Accent; borderCol.w = detailAnim * 0.6f;
                dl->AddRect(cardMin, cardMax, ImGui::GetColorU32(borderCol), 16, 0, 2);
                
                 
                float backBtnW = 60, backBtnH = 26;
                float backX = cardX + 15;
                float backY = cardY + 15;
                
                ImVec2 backMin = ImVec2(backX, backY);
                ImVec2 backMax = ImVec2(backX + backBtnW, backY + backBtnH);
                bool backHov = (mouse.x >= backMin.x && mouse.x <= backMax.x &&
                               mouse.y >= backMin.y && mouse.y <= backMax.y);
                
                static float backAnim = 0.0f;
                backAnim = lerp(backAnim, backHov ? 1.0f : 0.0f, 12.0f * dt);
                
                ImVec4 backBg = LUI::Card; backBg.w = detailAnim * (0.6f + backAnim * 0.3f);
                dl->AddRectFilled(backMin, backMax, ImGui::GetColorU32(backBg), 6);
                ImVec4 backBorder = LUI::Border; backBorder.w = detailAnim * 0.3f;
                dl->AddRect(backMin, backMax, ImGui::GetColorU32(backBorder), 6, 0, 1);
                
                const char* backText = "< Back";
                ImVec2 backSz = ImGui::CalcTextSize(backText);
                ImVec4 backCol = LUI::Text; backCol.w = detailAnim * 0.8f;
                dl->AddText(ImVec2(backX + (backBtnW - backSz.x) / 2, backY + (backBtnH - backSz.y) / 2),
                    ImGui::GetColorU32(backCol), backText);
                
                if (backHov && ImGui::IsMouseClicked(0)) {
                    g_LS.selectedLibraryProduct = -1;
                }
                
                 
                if (ImGui::IsKeyPressed(ImGuiKey_Escape)) {
                    g_LS.selectedLibraryProduct = -1;
                }
                
                 
                float centerContentY = cardY + 50;
                
                 
                float logoSize = 55;
                float logoX = cardX + (cardW - logoSize) / 2;
                LPDIRECT3DTEXTURE9 logo = nullptr;
                if (strcmp(prod.gameName, "Multi Theft Auto") == 0) logo = g_GameLogoMTA;
                else if (strcmp(prod.gameName, "RAGE:MP") == 0) logo = g_GameLogoRageMP;
                
                if (logo) {
                     
                    ImVec4 logoGlow = LUI::Accent; logoGlow.w = detailAnim * 0.3f;
                    dl->AddCircleFilled(ImVec2(logoX + logoSize/2, centerContentY + logoSize/2), 
                        logoSize/2 + 10, ImGui::GetColorU32(logoGlow));
                    
                    dl->AddImage((ImTextureID)logo, ImVec2(logoX, centerContentY),
                        ImVec2(logoX + logoSize, centerContentY + logoSize));
                }
                centerContentY += logoSize + 15;
                
                 
                ImVec2 nameSz = ImGui::CalcTextSize(prod.name);
                ImVec4 prodNameCol = LUI::Text; prodNameCol.w = detailAnim;
                dl->AddText(ImGui::GetFont(), 18, ImVec2(cardX + (cardW - nameSz.x * 1.3f) / 2, centerContentY),
                    ImGui::GetColorU32(prodNameCol), prod.name);
                centerContentY += 25;
                
                 
                ImVec2 gameSz = ImGui::CalcTextSize(prod.gameName);
                ImVec4 gameNameCol = LUI::TextDim; gameNameCol.w = detailAnim * 0.6f;
                dl->AddText(ImVec2(cardX + (cardW - gameSz.x) / 2, centerContentY),
                    ImGui::GetColorU32(gameNameCol), prod.gameName);
                centerContentY += 22;
                
                 
                char daysText[64];
                sprintf_s(daysText, "%d days", prod.daysRemaining);
                ImVec2 daysSz = ImGui::CalcTextSize(daysText);
                float daysBadgeW = daysSz.x + 20, daysBadgeH = 24;
                float daysBadgeX = cardX + (cardW - daysBadgeW) / 2;
                
                ImVec4 daysCol = prod.daysRemaining > 30 ? LUI::Green : 
                                (prod.daysRemaining > 7 ? LUI::Yellow : LUI::Red);
                ImVec4 daysBg = daysCol; daysBg.w = detailAnim * 0.2f;
                dl->AddRectFilled(ImVec2(daysBadgeX, centerContentY), 
                    ImVec2(daysBadgeX + daysBadgeW, centerContentY + daysBadgeH),
                    ImGui::GetColorU32(daysBg), 6);
                dl->AddRect(ImVec2(daysBadgeX, centerContentY), 
                    ImVec2(daysBadgeX + daysBadgeW, centerContentY + daysBadgeH),
                    ImGui::GetColorU32(ImVec4(daysCol.x, daysCol.y, daysCol.z, detailAnim * 0.6f)), 6, 0, 1);
                dl->AddText(ImVec2(daysBadgeX + 10, centerContentY + 4),
                    ImGui::GetColorU32(ImVec4(daysCol.x, daysCol.y, daysCol.z, detailAnim)), daysText);
                centerContentY += daysBadgeH + 18;
                
                 
                float launchW = 140, launchH = 38;
                float launchX = cardX + (cardW - launchW) / 2;
                
                ImVec2 launchMin = ImVec2(launchX, centerContentY);
                ImVec2 launchMax = ImVec2(launchX + launchW, centerContentY + launchH);
                bool launchHov = (mouse.x >= launchMin.x && mouse.x <= launchMax.x &&
                                 mouse.y >= launchMin.y && mouse.y <= launchMax.y);
                
                static float launchAnim = 0.0f;
                launchAnim = lerp(launchAnim, launchHov ? 1.0f : 0.0f, 12.0f * dt);
                
                 
                if (launchHov) {
                    ImVec4 btnGlow = LUI::Accent; btnGlow.w = launchAnim * 0.5f;
                    dl->AddRectFilled(ImVec2(launchMin.x - 5, launchMin.y - 5),
                        ImVec2(launchMax.x + 5, launchMax.y + 5), ImGui::GetColorU32(btnGlow), 14);
                }
                
                 
                ImVec4 btnTop = prod.isActive ? LUI::Green : LUI::Accent;
                btnTop.w = detailAnim;
                ImVec4 btnBot = btnTop; btnBot.x *= 0.7f; btnBot.y *= 0.7f; btnBot.z *= 0.7f;
                dl->AddRectFilledMultiColor(launchMin, launchMax,
                    ImGui::GetColorU32(btnTop), ImGui::GetColorU32(btnTop),
                    ImGui::GetColorU32(btnBot), ImGui::GetColorU32(btnBot));
                ImVec4 launchBorder = LUI::Border; launchBorder.w = detailAnim * 0.3f;
                dl->AddRect(launchMin, launchMax, ImGui::GetColorU32(launchBorder), 10, 0, 1);
                
                 
                const char* launchText = prod.isActive ? "LAUNCH GAME" : "ACTIVATE";
                ImVec2 launchSz = ImGui::CalcTextSize(launchText);
                float textScale = 1.0f + launchAnim * 0.05f;
                    ImVec4 launchTextCol = (prod.isActive || launchHov) ? ImVec4(1, 1, 1, detailAnim) : LUI::Text;
                    launchTextCol.w = detailAnim;
                    dl->AddText(ImGui::GetFont(), 16 * textScale,
                        ImVec2(launchX + (launchW - launchSz.x * textScale) / 2, centerContentY + (launchH - 16) / 2),
                        ImGui::GetColorU32(launchTextCol), launchText);
                
                 
                if (launchHov && ImGui::IsMouseClicked(0)) {
                    if (!prod.isActive) {
                        prod.isActive = true;
                        strcpy_s(g_LS.loginMessage, "Product activated successfully!");
                        g_LS.loginMsgTimer = 3.0f;
                        g_LS.loginMsgSuccess = true;
                    } else {
                        strcpy_s(g_LS.loginMessage, "Launching game...");
                        g_LS.loginMsgTimer = 2.0f;
                        g_LS.loginMsgSuccess = true;
                    }
                }
            }
        }
        
         
        else if (g_LS.currentTab == TAB_ACCOUNT) {
            ImDrawList* dl = ImGui::GetWindowDrawList();
            ImVec2 wp = ImGui::GetWindowPos();
            ImVec2 ws = ImGui::GetWindowSize();
            float dt = ImGui::GetIO().DeltaTime;
            ImVec2 mouse = ImGui::GetMousePos();
            
             
            if (!g_LS.isLoggedIn) {
                 
                g_LS.loginCardAnim = lerp(g_LS.loginCardAnim, 1.0f, 6.0f * dt);
                float cardAnim = ease(g_LS.loginCardAnim);
                
                float cardW = 320, cardH = 340;
                float cardX = wp.x + (ws.x - cardW) / 2;
                float cardY = wp.y + 30;
                
                 
                float scale = 0.85f + cardAnim * 0.15f;
                float centerX = cardX + cardW / 2;
                float centerY = cardY + cardH / 2;
                cardW *= scale; cardH *= scale;
                cardX = centerX - cardW / 2;
                cardY = centerY - cardH / 2;
                
                ImVec2 cardMin = ImVec2(cardX, cardY);
                ImVec2 cardMax = ImVec2(cardX + cardW, cardY + cardH);
                
                 
                ImVec4 glowCol = LUI::Accent; glowCol.w = cardAnim * 0.15f;
                for (int g = 0; g < 3; g++) {
                    float off = (3 - g) * 6.0f;
                    glowCol.w = cardAnim * 0.05f * (g + 1);
                    dl->AddRectFilled(ImVec2(cardMin.x - off, cardMin.y - off),
                        ImVec2(cardMax.x + off, cardMax.y + off), ImGui::GetColorU32(glowCol), 20);
                }
                
                 
                ImVec4 cardBg = LUI::Card; cardBg.w = cardAnim * 0.95f;
                dl->AddRectFilled(cardMin, cardMax, ImGui::GetColorU32(cardBg), 16);
                
                 
                ImVec4 borderCol = LUI::Accent; borderCol.w = cardAnim * 0.6f;
                dl->AddRect(cardMin, cardMax, ImGui::GetColorU32(borderCol), 16, 0, 1.5f);
                
                 
                float py = cardY + 20;
                
                 
                const char* title = "GXDCHEATS";
                ImVec2 titleSz = ImGui::CalcTextSize(title);
                dl->AddText(ImGui::GetFont(), 22, ImVec2(cardX + (cardW - titleSz.x * 1.6f) / 2, py),
                    ImGui::GetColorU32(ImVec4(LUI::Accent.x, LUI::Accent.y, LUI::Accent.z, cardAnim)), title);
                py += 32;
                
                 
                const char* subtitle = "Welcome back!";
                ImVec2 subSz = ImGui::CalcTextSize(subtitle);
                ImVec4 subCol = LUI::Text; subCol.w = cardAnim * 0.9f;
                dl->AddText(ImVec2(cardX + (cardW - subSz.x) / 2, py),
                    ImGui::GetColorU32(subCol), subtitle);
                py += 18;
                
                const char* hint = "Please sign in to continue";
                ImVec2 hintSz = ImGui::CalcTextSize(hint);
                ImVec4 hintCol = LUI::TextDim; hintCol.w = cardAnim * 0.7f;
                dl->AddText(ImVec2(cardX + (cardW - hintSz.x) / 2, py),
                    ImGui::GetColorU32(hintCol), hint);
                py += 25;
                
                 
                float inputW = cardW - 40, inputH = 36;
                float inputX = cardX + 20;
                
                 
                ImVec2 userMin = ImVec2(inputX, py);
                ImVec2 userMax = ImVec2(inputX + inputW, py + inputH);
                bool userHov = (mouse.x >= userMin.x && mouse.x <= userMax.x && 
                               mouse.y >= userMin.y && mouse.y <= userMax.y);
                g_LS.inputFocusAnim[0] = lerp(g_LS.inputFocusAnim[0], userHov ? 1.0f : 0.0f, 12.0f * dt);
                
                ImVec4 inputBg = LUI::Card; inputBg.w = cardAnim * 0.7f;
                dl->AddRectFilled(userMin, userMax, ImGui::GetColorU32(inputBg), 10);
                ImVec4 inputBorder = userHov ? LUI::Accent : LUI::Border;
                inputBorder.w = cardAnim * (0.5f + g_LS.inputFocusAnim[0] * 0.5f);
                dl->AddRect(userMin, userMax, ImGui::GetColorU32(inputBorder), 10, 0, 1.5f);
                
                 
                if (strlen(g_LS.username) == 0) {
                    ImVec4 phCol = LUI::TextDim; phCol.w = cardAnim * 0.6f;
                    dl->AddText(ImVec2(inputX + 15, py + 11), ImGui::GetColorU32(phCol), "Username");
                }
                
                 
                ImGui::SetCursorScreenPos(ImVec2(userMin.x + 10, userMin.y + 8));
                ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0, 0, 0, 0));
                ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetColorU32(LUI::Text));
                ImGui::SetNextItemWidth(inputW - 20);
                ImGui::InputText("##acc_user", g_LS.username, 64);
                ImGui::PopStyleColor(2);
                py += inputH + 10;
                
                 
                ImVec2 passMin = ImVec2(inputX, py);
                ImVec2 passMax = ImVec2(inputX + inputW, py + inputH);
                bool passHov = (mouse.x >= passMin.x && mouse.x <= passMax.x && 
                               mouse.y >= passMin.y && mouse.y <= passMax.y);
                g_LS.inputFocusAnim[1] = lerp(g_LS.inputFocusAnim[1], passHov ? 1.0f : 0.0f, 12.0f * dt);
                
                dl->AddRectFilled(passMin, passMax, ImGui::GetColorU32(inputBg), 10);
                ImVec4 passBorder = passHov ? LUI::Accent : LUI::Border;
                passBorder.w = cardAnim * (0.5f + g_LS.inputFocusAnim[1] * 0.5f);
                dl->AddRect(passMin, passMax, ImGui::GetColorU32(passBorder), 10, 0, 1.5f);
                
                 
                if (strlen(g_LS.password) == 0) {
                    ImVec4 phCol = LUI::TextDim; phCol.w = cardAnim * 0.6f;
                    dl->AddText(ImVec2(inputX + 15, py + 11), ImGui::GetColorU32(phCol), "Password");
                }
                
                 
                ImGui::SetCursorScreenPos(ImVec2(passMin.x + 10, passMin.y + 8));
                ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0, 0, 0, 0));
                ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetColorU32(LUI::Text));
                ImGui::SetNextItemWidth(inputW - 20);
                ImGui::InputText("##acc_pass", g_LS.password, 64, ImGuiInputTextFlags_Password);
                ImGui::PopStyleColor(2);
                py += inputH + 12;
                
                 
                float checkSize = 18;
                ImVec2 checkMin = ImVec2(inputX, py);
                ImVec2 checkMax = ImVec2(inputX + checkSize, py + checkSize);
                bool checkHov = (mouse.x >= checkMin.x && mouse.x <= checkMax.x + 100 && 
                                mouse.y >= checkMin.y && mouse.y <= checkMax.y);
                g_LS.buttonHoverAnim[2] = lerp(g_LS.buttonHoverAnim[2], checkHov ? 1.0f : 0.0f, 12.0f * dt);
                
                ImVec4 checkBg = g_LS.rememberMe ? LUI::Accent : LUI::Card;
                checkBg.w = cardAnim * 0.8f;
                dl->AddRectFilled(checkMin, checkMax, ImGui::GetColorU32(checkBg), 5);
                ImVec4 checkBorderCol = LUI::Border; checkBorderCol.w = cardAnim * 0.5f;
                dl->AddRect(checkMin, checkMax, ImGui::GetColorU32(checkBorderCol), 5, 0, 1);
                
                if (g_LS.rememberMe) {
                     
                    dl->AddLine(ImVec2(checkMin.x + 5, checkMin.y + 11), 
                        ImVec2(checkMin.x + 9, checkMin.y + 15), IM_COL32(255, 255, 255, 255), 2);
                    dl->AddLine(ImVec2(checkMin.x + 9, checkMin.y + 15), 
                        ImVec2(checkMin.x + 17, checkMin.y + 7), IM_COL32(255, 255, 255, 255), 2);
                }
                
                ImVec4 rememberCol = LUI::Text; rememberCol.w = cardAnim * 0.7f;
                dl->AddText(ImVec2(inputX + checkSize + 10, py + 3),
                    ImGui::GetColorU32(rememberCol), "Remember me");
                
                if (checkHov && ImGui::IsMouseClicked(0)) {
                    g_LS.rememberMe = !g_LS.rememberMe;
                    SaveSettings();   
                }
                py += 28;
                
                 
                float btnW = inputW, btnH = 38;
                ImVec2 loginMin = ImVec2(inputX, py);
                ImVec2 loginMax = ImVec2(inputX + btnW, py + btnH);
                bool loginHov = (mouse.x >= loginMin.x && mouse.x <= loginMax.x && 
                                mouse.y >= loginMin.y && mouse.y <= loginMax.y);
                g_LS.buttonHoverAnim[0] = lerp(g_LS.buttonHoverAnim[0], loginHov ? 1.0f : 0.0f, 12.0f * dt);
                
                 
                if (loginHov) {
                    ImVec4 btnGlow = LUI::Accent; btnGlow.w = g_LS.buttonHoverAnim[0] * 0.4f;
                    dl->AddRectFilled(ImVec2(loginMin.x - 4, loginMin.y - 4), 
                        ImVec2(loginMax.x + 4, loginMax.y + 4), ImGui::GetColorU32(btnGlow), 14);
                }
                
                 
                ImVec4 btnTop = LUI::Accent; btnTop.w = cardAnim;
                ImVec4 btnBot = LUI::Accent; btnBot.x *= 0.8f; btnBot.y *= 0.8f; btnBot.z *= 0.8f; btnBot.w = cardAnim;
                dl->AddRectFilledMultiColor(loginMin, loginMax,
                    ImGui::GetColorU32(btnTop), ImGui::GetColorU32(btnTop),
                    ImGui::GetColorU32(btnBot), ImGui::GetColorU32(btnBot));
                ImVec4 btnBorderCol = LUI::Border; btnBorderCol.w = cardAnim * 0.3f;
                dl->AddRect(loginMin, loginMax, ImGui::GetColorU32(btnBorderCol), 10, 0, 1);
                
                 
                const char* loginText = "Login";
                ImVec2 loginTextSz = ImGui::CalcTextSize(loginText);
                float textScale = 1.0f + g_LS.buttonHoverAnim[0] * 0.05f;
                ImVec4 btnTextCol = loginHov ? ImVec4(1, 1, 1, cardAnim) : LUI::Text;
                btnTextCol.w = cardAnim;
                dl->AddText(ImGui::GetFont(), 16 * textScale,
                    ImVec2(inputX + (btnW - loginTextSz.x * textScale) / 2, py + (btnH - 16) / 2),
                    ImGui::GetColorU32(btnTextCol), loginText);
                
                 
                if (loginHov && ImGui::IsMouseClicked(0)) {
                    if (strcmp(g_LS.username, "asd") == 0 && strcmp(g_LS.password, "asd") == 0) {
                        g_LS.isLoggedIn = true;
                        strcpy_s(g_LS.displayName, g_LS.username);
                        strcpy_s(g_LS.loginMessage, "Login successful! Welcome back.");
                        g_LS.loginMsgTimer = 3.0f;
                        g_LS.loginMsgSuccess = true;
                        g_LS.profileCardAnim = 0.0f;
                        SaveSettings();   
                    } else {
                        strcpy_s(g_LS.loginMessage, "Invalid username or password!");
                        g_LS.loginMsgTimer = 3.0f;
                        g_LS.loginMsgSuccess = false;
                    }
                }
                py += btnH + 20;
                
                 
                const char* createText = "Don't have an account? Create one";
                ImVec2 createSz = ImGui::CalcTextSize(createText);
                float createX = cardX + (cardW - createSz.x) / 2;
                bool createHov = (mouse.x >= createX && mouse.x <= createX + createSz.x && 
                                 mouse.y >= py && mouse.y <= py + 20);
                g_LS.buttonHoverAnim[1] = lerp(g_LS.buttonHoverAnim[1], createHov ? 1.0f : 0.0f, 12.0f * dt);
                
                ImVec4 createCol = createHov ? LUI::Accent : LUI::TextDim;
                createCol.w = cardAnim * (0.6f + g_LS.buttonHoverAnim[1] * 0.4f);
                dl->AddText(ImVec2(createX, py), ImGui::GetColorU32(createCol), createText);
                
                if (createHov && ImGui::IsMouseClicked(0)) {
                    strcpy_s(g_LS.loginMessage, "Registration is currently disabled.");
                    g_LS.loginMsgTimer = 3.0f;
                    g_LS.loginMsgSuccess = false;
                }
            }
             
            else {
                g_LS.profileCardAnim = lerp(g_LS.profileCardAnim, 1.0f, 6.0f * dt);
                float cardAnim = ease(g_LS.profileCardAnim);
                
                float cardW = 340, cardH = 380;
                float cardX = wp.x + (ws.x - cardW) / 2;
                float cardY = wp.y + 20;
                
                 
                float scale = 0.85f + cardAnim * 0.15f;
                float centerX = cardX + cardW / 2;
                float centerY = cardY + cardH / 2;
                cardW *= scale; cardH *= scale;
                cardX = centerX - cardW / 2;
                cardY = centerY - cardH / 2;
                
                ImVec2 cardMin = ImVec2(cardX, cardY);
                ImVec2 cardMax = ImVec2(cardX + cardW, cardY + cardH);
                
                 
                ImVec4 glowCol = LUI::Accent; glowCol.w = cardAnim * 0.15f;
                for (int g = 0; g < 3; g++) {
                    float off = (3 - g) * 6.0f;
                    glowCol.w = cardAnim * 0.05f * (g + 1);
                    dl->AddRectFilled(ImVec2(cardMin.x - off, cardMin.y - off),
                        ImVec2(cardMax.x + off, cardMax.y + off), ImGui::GetColorU32(glowCol), 20);
                }
                
                 
                ImVec4 cardBg = LUI::Card; cardBg.w = cardAnim * 0.95f;
                dl->AddRectFilled(cardMin, cardMax, ImGui::GetColorU32(cardBg), 16);
                dl->AddRect(cardMin, cardMax, ImGui::GetColorU32(ImVec4(LUI::Accent.x, LUI::Accent.y, LUI::Accent.z, cardAnim * 0.5f)), 16, 0, 1.5f);
                
                float py = cardY + 20;
                
                 
                 
                float avatarSize = 60;
                float avatarX = cardX + (cardW - avatarSize) / 2;
                ImVec4 avatarBg = LUI::Accent; avatarBg.w = cardAnim * 0.3f;
                dl->AddCircleFilled(ImVec2(avatarX + avatarSize/2, py + avatarSize/2), avatarSize/2, ImGui::GetColorU32(avatarBg));
                dl->AddCircle(ImVec2(avatarX + avatarSize/2, py + avatarSize/2), avatarSize/2, ImGui::GetColorU32(ImVec4(LUI::Accent.x, LUI::Accent.y, LUI::Accent.z, cardAnim)), 32, 2);
                
                 
                char initial[2] = {(char)toupper(g_LS.displayName[0]), 0};
                ImVec2 initSz = ImGui::CalcTextSize(initial);
                ImVec4 initCol = LUI::Text; initCol.w = cardAnim;
                dl->AddText(ImGui::GetFont(), 28, ImVec2(avatarX + (avatarSize - initSz.x * 2.0f) / 2, py + (avatarSize - 28) / 2),
                    ImGui::GetColorU32(initCol), initial);
                py += avatarSize + 12;
                
                 
                ImVec2 nameSz = ImGui::CalcTextSize(g_LS.displayName);
                ImVec4 nameCol = LUI::Text; nameCol.w = cardAnim;
                dl->AddText(ImGui::GetFont(), 18, ImVec2(cardX + (cardW - nameSz.x * 1.3f) / 2, py),
                    ImGui::GetColorU32(nameCol), g_LS.displayName);
                py += 22;
                
                 
                const char* statusText = "Premium Member";
                ImVec2 statusSz = ImGui::CalcTextSize(statusText);
                float badgeW = statusSz.x + 16, badgeH = statusSz.y + 6;
                float badgeX = cardX + (cardW - badgeW) / 2;
                ImVec4 badgeBg = LUI::Green; badgeBg.w = cardAnim * 0.2f;
                dl->AddRectFilled(ImVec2(badgeX, py), ImVec2(badgeX + badgeW, py + badgeH), ImGui::GetColorU32(badgeBg), 5);
                dl->AddRect(ImVec2(badgeX, py), ImVec2(badgeX + badgeW, py + badgeH), ImGui::GetColorU32(ImVec4(LUI::Green.x, LUI::Green.y, LUI::Green.z, cardAnim * 0.7f)), 5, 0, 1);
                dl->AddText(ImVec2(badgeX + 8, py + 3), ImGui::GetColorU32(ImVec4(LUI::Green.x, LUI::Green.y, LUI::Green.z, cardAnim)), statusText);
                py += badgeH + 20;
                
                 
                float sectionX = cardX + 20;
                float sectionW = cardW - 40;
                
                ImVec4 hwidLabelCol = LUI::TextDim; hwidLabelCol.w = cardAnim * 0.7f;
                dl->AddText(ImVec2(sectionX, py), ImGui::GetColorU32(hwidLabelCol), "Your HWID");
                py += 20;
                
                 
                float hwidH = 32;
                ImVec2 hwidMin = ImVec2(sectionX, py);
                ImVec2 hwidMax = ImVec2(sectionX + sectionW, py + hwidH);
                bool hwidHov = (mouse.x >= hwidMin.x && mouse.x <= hwidMax.x && 
                               mouse.y >= hwidMin.y && mouse.y <= hwidMax.y);
                
                ImVec4 hwidBg = LUI::Card; hwidBg.w = cardAnim * 0.6f;
                dl->AddRectFilled(hwidMin, hwidMax, ImGui::GetColorU32(hwidBg), 8);
                ImVec4 hwidBorderCol = LUI::Border; hwidBorderCol.w = cardAnim * 0.4f;
                dl->AddRect(hwidMin, hwidMax, ImGui::GetColorU32(hwidBorderCol), 8, 0, 1);
                
                ImVec4 hwidTextCol = LUI::Text; hwidTextCol.w = cardAnim * 0.8f;
                dl->AddText(ImVec2(sectionX + 12, py + 11), 
                    ImGui::GetColorU32(hwidTextCol), g_LS.hwid);
                
                 
                const char* copyText = hwidHov ? "Click to copy" : "HWID";
                if (g_LS.hwidCopyAnim > 0) copyText = "Copied!";
                ImVec2 copySz = ImGui::CalcTextSize(copyText);
                dl->AddText(ImVec2(hwidMax.x - copySz.x - 12, py + 11),
                    ImGui::GetColorU32(ImVec4(LUI::Accent.x, LUI::Accent.y, LUI::Accent.z, cardAnim * (hwidHov ? 1.0f : 0.5f))), copyText);
                
                if (hwidHov && ImGui::IsMouseClicked(0)) {
                     
                    if (OpenClipboard(NULL)) {
                        EmptyClipboard();
                        HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, strlen(g_LS.hwid) + 1);
                        if (hg) {
                            memcpy(GlobalLock(hg), g_LS.hwid, strlen(g_LS.hwid) + 1);
                            GlobalUnlock(hg);
                            SetClipboardData(CF_TEXT, hg);
                        }
                        CloseClipboard();
                    }
                    g_LS.hwidCopyAnim = 2.0f;
                }
                if (g_LS.hwidCopyAnim > 0) g_LS.hwidCopyAnim -= dt;
                py += hwidH + 15;
                
                 
                float btnW = sectionW, btnH = 34;
                ImVec2 resetMin = ImVec2(sectionX, py);
                ImVec2 resetMax = ImVec2(sectionX + btnW, py + btnH);
                bool resetHov = (mouse.x >= resetMin.x && mouse.x <= resetMax.x && 
                                mouse.y >= resetMin.y && mouse.y <= resetMax.y);
                
                static float resetHoverAnim = 0.0f;
                resetHoverAnim = lerp(resetHoverAnim, resetHov ? 1.0f : 0.0f, 12.0f * dt);
                
                ImVec4 resetBg = LUI::Yellow; resetBg.w = cardAnim * (0.15f + resetHoverAnim * 0.2f);
                dl->AddRectFilled(resetMin, resetMax, ImGui::GetColorU32(resetBg), 10);
                dl->AddRect(resetMin, resetMax, ImGui::GetColorU32(ImVec4(LUI::Yellow.x, LUI::Yellow.y, LUI::Yellow.z, cardAnim * (0.5f + resetHoverAnim * 0.5f))), 10, 0, 1.5f);
                
                const char* resetText = "Send HWID Reset Request";
                ImVec2 resetSz = ImGui::CalcTextSize(resetText);
                dl->AddText(ImVec2(sectionX + (btnW - resetSz.x) / 2, py + (btnH - resetSz.y) / 2),
                    ImGui::GetColorU32(ImVec4(LUI::Yellow.x, LUI::Yellow.y, LUI::Yellow.z, cardAnim)), resetText);
                
                if (resetHov && ImGui::IsMouseClicked(0)) {
                    strcpy_s(g_LS.loginMessage, "HWID reset request sent!");
                    g_LS.loginMsgTimer = 3.0f;
                    g_LS.loginMsgSuccess = true;
                }
                py += btnH + 12;
                
                 
                ImVec2 logoutMin = ImVec2(sectionX, py);
                ImVec2 logoutMax = ImVec2(sectionX + btnW, py + btnH);
                bool logoutHov = (mouse.x >= logoutMin.x && mouse.x <= logoutMax.x && 
                                 mouse.y >= logoutMin.y && mouse.y <= logoutMax.y);
                
                static float logoutHoverAnim = 0.0f;
                logoutHoverAnim = lerp(logoutHoverAnim, logoutHov ? 1.0f : 0.0f, 12.0f * dt);
                
                ImVec4 logoutBg = LUI::Red; logoutBg.w = cardAnim * (0.15f + logoutHoverAnim * 0.3f);
                dl->AddRectFilled(logoutMin, logoutMax, ImGui::GetColorU32(logoutBg), 10);
                dl->AddRect(logoutMin, logoutMax, ImGui::GetColorU32(ImVec4(LUI::Red.x, LUI::Red.y, LUI::Red.z, cardAnim * (0.5f + logoutHoverAnim * 0.5f))), 10, 0, 1.5f);
                
                const char* logoutText = "Log Out";
                ImVec2 logoutSz = ImGui::CalcTextSize(logoutText);
                dl->AddText(ImVec2(sectionX + (btnW - logoutSz.x) / 2, py + (btnH - logoutSz.y) / 2),
                    ImGui::GetColorU32(ImVec4(LUI::Red.x, LUI::Red.y, LUI::Red.z, cardAnim)), logoutText);
                
                if (logoutHov && ImGui::IsMouseClicked(0)) {
                    g_LS.isLoggedIn = false;
                    g_LS.loginCardAnim = 0.0f;
                    memset(g_LS.password, 0, sizeof(g_LS.password));
                    strcpy_s(g_LS.loginMessage, "You have been logged out.");
                    g_LS.loginMsgTimer = 3.0f;
                    g_LS.loginMsgSuccess = true;
                }
            }
        }
        
         
        else if (g_LS.currentTab == TAB_SETTINGS) {
            ImGui::SetCursorPos(ImVec2(40, 30));
            ImGui::TextColored(LUI::Text, "Settings");
            
            ImGui::SetCursorPos(ImVec2(40, 70));
            ImGui::TextColored(LUI::TextDim, "GXDCHEATS Loader v2.0");
            
            ImGui::SetCursorPos(ImVec2(40, 100));
            ImGui::TextColored(LUI::TextDim, "All settings are saved automatically.");
        }
    }
    ImGui::EndChild();
    ImGui::PopStyleVar();  
    
     
    float bottomBarH = 70;
    ImGui::SetCursorPos(ImVec2(0, ws.y - bottomBarH));
    
     
    dl->AddLine(ImVec2(wp.x, wp.y + ws.y - bottomBarH), 
                ImVec2(wp.x + ws.x, wp.y + ws.y - bottomBarH), 
                ImGui::GetColorU32(LUI::Border), 1);
    
     
    float scrollSpeed = 30.0f;  
    float totalWidth = g_GameCount * 100.0f;  
    g_LS.gameBarOffset += scrollSpeed * ImGui::GetIO().DeltaTime;
    if (g_LS.gameBarOffset > totalWidth) g_LS.gameBarOffset -= totalWidth;
    
    float iconY = wp.y + ws.y - bottomBarH + 25;
    
     
    dl->PushClipRect(ImVec2(wp.x + 20, wp.y + ws.y - bottomBarH), 
                     ImVec2(wp.x + ws.x - 20, wp.y + ws.y));
    
     
    for (int loop = 0; loop < 2; loop++) {
        for (int i = 0; i < g_GameCount; i++) {
            float baseX = loop * totalWidth + i * 100.0f;
            float x = wp.x + 50 + baseX - g_LS.gameBarOffset;
            
             
            if (x < wp.x - 100 || x > wp.x + ws.x + 100) continue;
            
             
            float alpha = 1.0f;
            float fadeZone = 80.0f;
            if (x < wp.x + fadeZone) alpha = (x - wp.x) / fadeZone;
            if (x > wp.x + ws.x - fadeZone - 80) alpha = (wp.x + ws.x - fadeZone - x) / fadeZone;
            alpha = fmaxf(0.0f, fminf(1.0f, alpha));
            
            ImVec4 textCol = LUI::TextDim;
            textCol.w *= alpha;
            
             
            dl->AddText(ImVec2(x, iconY), ImGui::GetColorU32(textCol), g_Games[i].name);
        }
    }
    
    dl->PopClipRect();
    
     
    if (g_LS.loginMsgTimer > 0) {
        g_LS.loginMsgTimer -= ImGui::GetIO().DeltaTime;
        float msgAnim = fminf(g_LS.loginMsgTimer, 1.0f);
        
        ImVec4 msgBg = g_LS.loginMsgSuccess ? ImVec4(0.1f, 0.5f, 0.25f, msgAnim * 0.95f) 
                                            : ImVec4(0.6f, 0.15f, 0.15f, msgAnim * 0.95f);
        ImVec4 msgBorder = g_LS.loginMsgSuccess ? LUI::Green : LUI::Red;
        msgBorder.w = msgAnim;
        
        float msgW = 260, msgH = 42;
        float msgX = wp.x + 20, msgY = wp.y + 60;
        
        dl->AddRectFilled(ImVec2(msgX, msgY), ImVec2(msgX + msgW, msgY + msgH),
            ImGui::GetColorU32(msgBg), 8);
        dl->AddRect(ImVec2(msgX, msgY), ImVec2(msgX + msgW, msgY + msgH),
            ImGui::GetColorU32(msgBorder), 8, 0, 1.5f);
        
         
        const char* icon = g_LS.loginMsgSuccess ? "+" : "!";
        dl->AddText(ImGui::GetFont(), 16, ImVec2(msgX + 12, msgY + 12),
            ImGui::GetColorU32(ImVec4(1, 1, 1, msgAnim)), icon);
        
         
        dl->AddText(ImVec2(msgX + 32, msgY + 13), 
            ImGui::GetColorU32(ImVec4(1, 1, 1, msgAnim * 0.9f)), g_LS.loginMessage);
    }
    
    ImGui::End();
    
     
    RenderNotification();
}
