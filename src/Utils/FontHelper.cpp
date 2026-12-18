#include "FontHelper.hpp"
#include <imgui.h>

void FontHelper::load() {
    if (ImGui::GetIO().Fonts->Fonts.empty())
        ImGui::GetIO().Fonts->AddFontDefault();
    ImFont* f = ImGui::GetIO().Fonts->Fonts[0];
    const char* keys[] = {
        "product_sans", "product_sans_bold", "product_sans_large", "product_sans_bold_large",
        "mojangles", "mojangles_bold", "mojangles_large", "mojangles_bold_large",
        "tenacity_icons", "tenacity_icons_large"
    };
    for (const char* k : keys) Fonts[k] = f;
}

void FontHelper::pushPrefFont(bool large, bool bold, bool mForcePSans) {
    ImFont* font = getFont(large, bold, mForcePSans);
    if (font) ImGui::PushFont(font);
}

ImFont* FontHelper::getFont(bool, bool, bool) {
    if (ImGui::GetIO().Fonts->Fonts.empty()) return nullptr;
    return ImGui::GetIO().Fonts->Fonts[0];
}

void FontHelper::popPrefFont() {
    ImGui::PopFont();
}
