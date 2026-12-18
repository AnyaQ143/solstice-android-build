#include "ColorUtils.hpp"
#include <regex>
#include <Features/FeatureManager.hpp>
#include <Features/Modules/Visual/Interface.hpp>

ImColor ColorUtils::Rainbow(float seconds, float saturation, float brightness, int index) {
    float hue = ((NOW + index) % (int)(seconds * 1000)) / (float)(seconds * 1000);
    return ImColor::HSV(hue, saturation, brightness);
}

ImColor ColorUtils::LerpColors(float seconds, float index, std::vector<ImColor> colors, uint64_t ms) {
    if (colors.empty()) return ImColor(255, 255, 255, 255);
    float time = 10000.0f / seconds;
    auto angle = static_cast<float>(((ms == 0 ? NOW : ms) + static_cast<int>(index)) % static_cast<int>(time));
    float segmentTime = time / colors.size();
    int segmentIndex = static_cast<int>(angle / segmentTime);
    float segmentIndexFloat = angle / segmentTime - segmentIndex;
    ImColor a = colors[segmentIndex % colors.size()];
    ImColor b = colors[(segmentIndex + 1) % colors.size()];
    return ImColor(
        a.Value.x + (b.Value.x - a.Value.x) * segmentIndexFloat,
        a.Value.y + (b.Value.y - a.Value.y) * segmentIndexFloat,
        a.Value.z + (b.Value.z - a.Value.z) * segmentIndexFloat,
        a.Value.w + (b.Value.w - a.Value.w) * segmentIndexFloat
    );
}

ImColor ColorUtils::getThemedColor(float index, uint64_t ms) {
    auto daInterface = gFeatureManager->mModuleManager->getModule<Interface>();
    if (!daInterface) return ImColor(255, 255, 255, 255);
    auto theme = daInterface->mMode.mValue;
    auto colors = Interface::ColorThemes[theme];
    if (theme == Interface::Rainbow)
        return Rainbow(daInterface->mColorSpeed.mValue, daInterface->mSaturation.mValue, 1.f, index);
    if (theme == Interface::Custom)
        colors = daInterface->getCustomColors();
    return LerpColors(daInterface->mColorSpeed.mValue, index, colors, ms);
}

std::string ColorUtils::removeColorCodes(const std::string& text) {
    static std::regex colorCodeRegex("§[0-9a-z]");
    return std::regex_replace(text, colorCodeRegex, "");
}
