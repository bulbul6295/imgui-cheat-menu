#include "gui.h"
#include <cmath>
#include <vector>
#include <string>
#include <map>

 
 
 
Config g_C;
ImFont* g_IconFont = nullptr;

 
 
 
static std::map<int, float> g_TabHoverAnim;

 
 
 
float lerp(float a, float b, float t) {
    return a + (b - a) * t;
}

ImVec4 lerp(const ImVec4& a, const ImVec4& b, float t) {
    return ImVec4(lerp(a.x, b.x, t), lerp(a.y, b.y, t), lerp(a.z, b.z, t), lerp(a.w, b.w, t));
}

float easeOut(float x) {
    return 1.0f - (1.0f - x) * (1.0f - x);
}

 
 
 
const char* TR(const char* text) {
    if (!text) return "";
    if (g_C.Language == 0) return text;
    static std::map<std::string, std::string> tr = {
        {"Aimbot", "Aimbot"}, {"Visual", "Gorsel"}, {"Player", "Oyuncu"},
        {"Network", "Ag"}, {"Lua", "Lua"}, {"Settings", "Ayarlar"},
        {"Enable", "Aktif"}, {"Bone", "Bolge"}, {"Head", "Kafa"},
        {"Chest", "Gogus"}
    };
    auto it = tr.find(text);
    return (it != tr.end()) ? it->second.c_str() : text;
}

 
 
 
void ApplyStyle() {
    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowPadding = ImVec2(0, 0);
    s.FramePadding = ImVec2(12, 6);
    s.ItemSpacing = ImVec2(8, 8);
    s.IndentSpacing = 20.0f;
    s.WindowBorderSize = 0.0f;
    s.ChildBorderSize = 0.0f;
    s.FrameBorderSize = 0.0f;
    s.WindowRounding = 8.0f;
    s.ChildRounding = 6.0f;
    s.FrameRounding = 4.0f;
    s.ScrollbarRounding = 4.0f;
    s.GrabRounding = 4.0f;
    s.ScrollbarSize = 6.0f;
    s.AntiAliasedLines = true;
    s.AntiAliasedFill = true;
}

void SetTheme(int theme) {
    if (theme == 0) {
        UI::BG = ImVec4(0.06f, 0.06f, 0.08f, 1.00f);
        UI::Card = ImVec4(0.11f, 0.11f, 0.13f, 1.00f);
        UI::CardHover = ImVec4(0.15f, 0.15f, 0.17f, 1.00f);
        UI::Accent = ImVec4(0.00f, 0.44f, 0.80f, 1.00f);
        UI::AccentHover = ImVec4(0.00f, 0.54f, 1.00f, 1.00f);
        UI::Text = ImVec4(0.95f, 0.95f, 0.96f, 1.00f);
        UI::TextDim = ImVec4(0.55f, 0.55f, 0.58f, 1.00f);
        UI::Border = ImVec4(0.18f, 0.18f, 0.20f, 1.00f);
        UI::Glow = ImVec4(0.00f, 0.85f, 1.00f, 0.5f);
    } else {
        UI::BG = ImVec4(0.96f, 0.96f, 0.97f, 1.00f);
        UI::Card = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
        UI::CardHover = ImVec4(0.96f, 0.96f, 0.97f, 1.00f);
        UI::Accent = ImVec4(0.00f, 0.44f, 0.80f, 1.00f);
        UI::AccentHover = ImVec4(0.00f, 0.54f, 1.00f, 1.00f);
        UI::Text = ImVec4(0.10f, 0.10f, 0.12f, 1.00f);
        UI::TextDim = ImVec4(0.50f, 0.50f, 0.52f, 1.00f);
        UI::Border = ImVec4(0.85f, 0.85f, 0.87f, 1.00f);
        UI::Glow = ImVec4(0.00f, 0.70f, 0.90f, 0.4f);
    }
    ApplyStyle();
}

 
 
 
bool PS5Tab(const char* icon, const char* label, int idx, bool active) {
    ImGui::PushID(idx);
    
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 p = ImGui::GetCursorScreenPos();
    float w = 110.0f;
    float h = 70.0f;
    
    bool clicked = ImGui::InvisibleButton("##tab", ImVec2(w, h));
    bool hovered = ImGui::IsItemHovered();
    
    float dt = ImGui::GetIO().DeltaTime;
    float& anim = g_TabHoverAnim[idx];
    anim = lerp(anim, (active || hovered) ? 1.0f : 0.0f, 10.0f * dt);
    float scale = 1.0f + easeOut(anim) * 0.05f;
    
     
    float pad = (1.0f - scale) * w / 2;
    ImVec2 p0(p.x + pad, p.y + pad);
    ImVec2 p1(p.x + w - pad, p.y + h - pad);
    
    ImVec4 bg = active ? UI::Accent : lerp(UI::Card, UI::CardHover, anim);
    dl->AddRectFilled(p0, p1, ImGui::GetColorU32(bg), 6.0f);
    
     
    if (active && anim > 0.5f) {
        float glowPad = -4.0f * anim;
        ImVec4 glowCol = UI::Glow;
        glowCol.w *= anim;
        dl->AddRect(
            ImVec2(p0.x + glowPad, p0.y + glowPad),
            ImVec2(p1.x - glowPad, p1.y - glowPad),
            ImGui::GetColorU32(glowCol),
            6.0f,
            0,
            2.0f
        );
    }
    
     
    if (g_IconFont && icon) {
        ImGui::PushFont(g_IconFont);
        ImVec2 iconSize = ImGui::CalcTextSize(icon);
        ImVec4 iconCol = active ? UI::Text : lerp(UI::TextDim, UI::Text, anim);
        float iconY = p.y + 18;
        dl->AddText(
            ImVec2(p.x + (w - iconSize.x) / 2, iconY),
            ImGui::GetColorU32(iconCol),
            icon
        );
        ImGui::PopFont();
    }
    
     
    ImVec2 labelSize = ImGui::CalcTextSize(label);
    ImVec4 labelCol = active ? UI::Text : lerp(UI::TextDim, UI::Text, anim);
    float labelY = p.y + h - labelSize.y - 8;
    dl->AddText(
        ImVec2(p.x + (w - labelSize.x) / 2, labelY),
        ImGui::GetColorU32(labelCol),
        label
    );
    
    ImGui::PopID();
    return clicked;
}

 
 
 
bool Toggle(const char* label, bool* v) {
    ImGui::PushID(label);
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 p = ImGui::GetCursorScreenPos();
    float h = 32.0f;
    float w = ImGui::GetContentRegionAvail().x;
    
    bool changed = ImGui::InvisibleButton("##tgl", ImVec2(w, h));
    if (changed) *v = !*v;
    
    bool hovered = ImGui::IsItemHovered();
    ImVec4 bg = hovered ? UI::CardHover : UI::Card;
    dl->AddRectFilled(p, ImVec2(p.x + w, p.y + h), ImGui::GetColorU32(bg), 4.0f);
    
    dl->AddText(ImVec2(p.x + 12, p.y + (h - ImGui::CalcTextSize(label).y) / 2),
                ImGui::GetColorU32(UI::Text), label);
    
    float sw = 40.0f, sh = 20.0f;
    float sx = p.x + w - sw - 12;
    float sy = p.y + (h - sh) / 2;
    
    ImVec4 switchBg = *v ? UI::Accent : ImVec4(0.2f, 0.2f, 0.22f, 1.0f);
    dl->AddRectFilled(ImVec2(sx, sy), ImVec2(sx + sw, sy + sh),
                      ImGui::GetColorU32(switchBg), sh / 2);
    
    float knobX = sx + 2 + (*v ? sw - sh : 0);
    float knobY = sy + 2;
    float knobR = (sh - 4) / 2;
    dl->AddCircleFilled(ImVec2(knobX + knobR, knobY + knobR), knobR,
                       ImGui::GetColorU32(UI::Text));
    
    ImGui::Dummy(ImVec2(0, 4));
    ImGui::PopID();
    return changed;
}

bool Slider(const char* label, float* v, float min, float max) {
    ImGui::PushID(label);
    ImGui::Text("%s", label);
    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImGui::GetColorU32(UI::Card));
    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImGui::GetColorU32(UI::CardHover));
    ImGui::PushStyleColor(ImGuiCol_SliderGrab, ImGui::GetColorU32(UI::Accent));
    ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, ImGui::GetColorU32(UI::AccentHover));
    ImGui::SetNextItemWidth(-1);
    bool changed = ImGui::SliderFloat("##sld", v, min, max, "%.1f");
    ImGui::PopStyleColor(4);
    ImGui::Dummy(ImVec2(0, 4));
    ImGui::PopID();
    return changed;
}

bool Combo(const char* label, int* v, const char* items[], int count) {
    if (!items || count <= 0) return false;
    if (*v < 0 || *v >= count) *v = 0;
    ImGui::PushID(label);
    ImGui::Text("%s", label);
    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImGui::GetColorU32(UI::Card));
    ImGui::PushStyleColor(ImGuiCol_Header, ImGui::GetColorU32(UI::Accent));
    ImGui::SetNextItemWidth(-1);
    bool changed = ImGui::Combo("##cmb", v, items, count);
    ImGui::PopStyleColor(2);
    ImGui::Dummy(ImVec2(0, 4));
    ImGui::PopID();
    return changed;
}

 
 
 
void DrawAimbotContent() {
    ImGui::Text("SILENT AIM");
    ImGui::Separator();
    Toggle("Silent Enable", &g_C.Silent);
    const char* bones[] = {"Head", "Chest", "Neck", "Stomach"};
    Combo("Bone", &g_C.Bone, bones, 4);
    Slider("Hit Chance", &g_C.HitChance, 0, 100);
    
    ImGui::Dummy(ImVec2(0, 12));
    ImGui::Text("NORMAL AIM");
    ImGui::Separator();
    Toggle("Normal Enable", &g_C.Normal);
    Slider("FOV", &g_C.FOV, 1, 180);
}

void DrawVisualContent() {
    ImGui::Text("PLAYER ESP");
    ImGui::Separator();
    Toggle("Enable Box", &g_C.Box);
    Toggle("Names", &g_C.Names);
    Toggle("Health", &g_C.Health);
    Toggle("Weapon", &g_C.Weapon);
    Toggle("Skeleton", &g_C.Skeleton);
}

void DrawPlayerContent() {
    ImGui::Text("SELF");
    ImGui::Separator();
    Slider("Game Speed", &g_C.Speed, 0.1f, 5.0f);
    Toggle("God Mode", &g_C.God);
    Toggle("Air Brake", &g_C.Air);
    
    ImGui::Dummy(ImVec2(0, 12));
    ImGui::Text("WEAPON");
    ImGui::Separator();
    Toggle("Rapid Fire", &g_C.Rapid);
    Toggle("No Spread", &g_C.NoSpread);
}

void DrawNetworkContent() {
    ImGui::Text("BYPASS");
    ImGui::Separator();
    Toggle("Network Mode", &g_C.Net);
    Toggle("Fake Crash", &g_C.Crash);
    
    ImGui::Dummy(ImVec2(0, 12));
    ImGui::Text("SPOOFER");
    ImGui::Separator();
    Toggle("Serial", &g_C.SpfSerial);
    Toggle("GPU", &g_C.SpfGPU);
}

void DrawLuaContent() {
    ImGui::Text("LUA ENGINE");
    ImGui::Separator();
    Toggle("Execution", &g_C.Exec);
    Toggle("Block Scripts", &g_C.Block);
}

void DrawSettingsContent() {
    ImGui::Text("APPEARANCE");
    ImGui::Separator();
    const char* langs[] = {"English", "Turkce"};
    Combo("Language", &g_C.Language, langs, 2);
    const char* themes[] = {"Dark", "Light"};
    if (Combo("Theme", &g_C.Theme, themes, 2)) {
        SetTheme(g_C.Theme);
    }
}

 
 
 
void Render() {
    static int lastTheme = -1;
    if (g_C.Theme != lastTheme) {
        SetTheme(g_C.Theme);
        lastTheme = g_C.Theme;
    }
    
    ImVec2 windowSize = ImVec2(750, 520);
    ImVec2 windowPos = ImVec2(
        (ImGui::GetIO().DisplaySize.x - windowSize.x) / 2,
        (ImGui::GetIO().DisplaySize.y - windowSize.y) / 2
    );
    
    ImGui::SetNextWindowSize(windowSize, ImGuiCond_Always);
    ImGui::SetNextWindowPos(windowPos, ImGuiCond_FirstUseEver);
    
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImGui::GetColorU32(UI::BG));
    ImGui::Begin("##GXDMain", nullptr,
        ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar);
    ImGui::PopStyleColor();
    
    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImVec2 winPos = ImGui::GetWindowPos();
    
     
    const char* title = "GXD MENU";
    ImVec2 titleSize = ImGui::CalcTextSize(title);
    dl->AddText(
        ImVec2(winPos.x + (windowSize.x - titleSize.x) / 2, winPos.y + 15),
        ImGui::GetColorU32(UI::Accent),
        title
    );
    
     
    ImGui::SetCursorPos(ImVec2(20, 50));
    ImGui::BeginGroup();
    {
        if (PS5Tab(ICON_FA_TARGET, TR("Aimbot"), 0, g_C.Tab == 0)) g_C.Tab = 0;
        ImGui::SameLine();
        if (PS5Tab(ICON_FA_EYE, TR("Visual"), 1, g_C.Tab == 2)) g_C.Tab = 2;
        ImGui::SameLine();
        if (PS5Tab(ICON_FA_USER, TR("Player"), 2, g_C.Tab == 3)) g_C.Tab = 3;
        ImGui::SameLine();
        if (PS5Tab(ICON_FA_WIFI, TR("Network"), 3, g_C.Tab == 5)) g_C.Tab = 5;
        ImGui::SameLine();
        if (PS5Tab(ICON_FA_CODE, "Lua", 4, g_C.Tab == 6)) g_C.Tab = 6;
        ImGui::SameLine();
        if (PS5Tab(ICON_FA_COG, TR("Settings"), 5, g_C.Tab == 9)) g_C.Tab = 9;
    }
    ImGui::EndGroup();
    
     
    ImGui::SetCursorPos(ImVec2(20, 140));
    ImGui::BeginChild("##Content", ImVec2(windowSize.x - 40, windowSize.y - 160), false, ImGuiWindowFlags_AlwaysVerticalScrollbar);
    {
        switch (g_C.Tab) {
            case 0: DrawAimbotContent(); break;
            case 2: DrawVisualContent(); break;
            case 3: DrawPlayerContent(); break;
            case 5: DrawNetworkContent(); break;
            case 6: DrawLuaContent(); break;
            case 9: DrawSettingsContent(); break;
        }
    }
    ImGui::EndChild();
    
    ImGui::End();
}