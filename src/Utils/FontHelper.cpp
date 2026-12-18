#include "FontHelper.hpp"
#include <imgui.h>
void FontHelper::load() {
    if (ImGui::GetIO().Fonts->Fonts.empty()) ImGui::GetIO().Fonts->AddFontDefault();
}
void FontHelper::pushPrefFont(bool large, bool bold, bool mForcePSans) {
    ImFont* font = getFont(large, bold, mForcePSans);
    if (font) ImGui::PushFont(font);
}
ImFont* FontHelper::getFont(bool, bool, bool) {
    return ImGui::GetFont();
}
void FontHelper::popPrefFont() {
    ImGui::PopFont();
}
