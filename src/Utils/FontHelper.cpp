#include "FontHelper.hpp"
#include "EmbeddedFonts.hpp"
#include <imgui.h>

static ImFont* addFont(const unsigned char* data, unsigned int size, float px) {
    ImFontConfig cfg;
    cfg.FontDataOwnedByAtlas = false;
    cfg.OversampleH = 2;
    cfg.OversampleV = 2;
    cfg.PixelSnapH = true;
    return ImGui::GetIO().Fonts->AddFontFromMemoryTTF((void*)data, (int)size, px, &cfg);
}

void FontHelper::load() {
    ImGuiIO& io = ImGui::GetIO();

    Fonts["product_sans"] = addFont(product_sans_data, product_sans_size, 20.0f);
    Fonts["product_sans_large"] = addFont(product_sans_data, product_sans_size, 42.0f);
    Fonts["product_sans_bold"] = addFont(product_sans_bold_data, product_sans_bold_size, 20.0f);
    Fonts["product_sans_bold_large"] = addFont(product_sans_bold_data, product_sans_bold_size, 42.0f);

    Fonts["mojangles"] = addFont(mojangles_data, mojangles_size, 20.0f);
    Fonts["mojangles_large"] = addFont(mojangles_data, mojangles_size, 42.0f);
    Fonts["mojangles_bold"] = addFont(mojangles_bold_data, mojangles_bold_size, 20.0f);
    Fonts["mojangles_bold_large"] = addFont(mojangles_bold_data, mojangles_bold_size, 42.0f);

    Fonts["tenacity_icons"] = addFont(tenacity_icons_data, tenacity_icons_size, 20.0f);
    Fonts["tenacity_icons_large"] = addFont(tenacity_icons_data, tenacity_icons_size, 42.0f);

    io.FontDefault = Fonts["product_sans"];
}

void FontHelper::pushPrefFont(bool large, bool bold, bool mForcePSans) {
    ImFont* font = getFont(large, bold, mForcePSans);
    if (font) ImGui::PushFont(font);
}

ImFont* FontHelper::getFont(bool large, bool bold, bool mForcePSans) {
    const char* key = large
        ? (bold ? "product_sans_bold_large" : "product_sans_large")
        : (bold ? "product_sans_bold" : "product_sans");
    auto it = Fonts.find(key);
    return it != Fonts.end() ? it->second : nullptr;
}

void FontHelper::popPrefFont() {
    ImGui::PopFont();
}
