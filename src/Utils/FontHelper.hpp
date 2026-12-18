#pragma once
#include <string>
#include <map>
#include <imgui.h>

class FontHelper {
public:
    static inline std::map<std::string, ImFont*> Fonts;
    static void load();
    static void pushPrefFont(bool large, bool bold, bool mForcePSans = false);
    static ImFont* getFont(bool large, bool bold, bool mForcePSans = false);
    static void popPrefFont();
};
