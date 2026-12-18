#pragma once
#include <Features/Modules/Module.hpp>
#include <Features/Modules/Setting.hpp>
#include <unordered_map>
#include <vector>
#include <imgui.h>
#include <Utils/MiscUtils/MathUtils.hpp>

class Interface : public ModuleBase<Interface>
{
public:
    enum ColorTheme {
        Trans, Rainbow, Bubblegum, Watermelon, Sunset, Poison, Custom
    };
    enum class FontType { Mojangles, ProductSans };

    EnumSettingT<NamingStyle> mNamingStyle = EnumSettingT<NamingStyle>("Naming", "The style of the module names.", NamingStyle::NormalSpaced, "lowercase", "lower spaced", "Normal", "Spaced");
    EnumSettingT<ColorTheme> mMode = EnumSettingT<ColorTheme>("Theme", "The mode of the interface.", Bubblegum, "Trans", "Rainbow", "Bubblegum", "Watermelon", "Sunset", "Poison", "Custom");
    EnumSettingT<FontType> mFont = EnumSettingT<FontType>("Font", "The font of the interface.", FontType::ProductSans, "Mojangles", "Product Sans");
    NumberSetting mColors = NumberSetting("Colors", "The amount of colors in the interface.", 3, 1, 6, 1);
    ColorSetting mColor1 = ColorSetting("Color 1", "The first color of the interface.", 0xFFFF0000);
    ColorSetting mColor2 = ColorSetting("Color 2", "The second color of the interface.", 0xFFFF7F00);
    ColorSetting mColor3 = ColorSetting("Color 3", "The third color of the interface.", 0xFFFFD600);
    ColorSetting mColor4 = ColorSetting("Color 4", "The fourth color of the interface.", 0xFF00FF00);
    ColorSetting mColor5 = ColorSetting("Color 5", "The fifth color of the interface.", 0xFF0000FF);
    ColorSetting mColor6 = ColorSetting("Color 6", "The sixth color of the interface.", 0xFF8B00FF);
    NumberSetting mColorSpeed = NumberSetting("Color Speed", "The speed of the color change.", 3.f, 0.01f, 20.f, 0.01);
    NumberSetting mSaturation = NumberSetting("Saturation", "The saturation of the interface.", 1.f, 0.f, 1.f, 0.01);

    Interface();
    std::vector<ImColor> getCustomColors();

    static inline std::unordered_map<int, std::vector<ImColor>> ColorThemes = {
        {Trans, { ImColor(91,206,250,255), ImColor(245,169,184,255), ImColor(255,255,255,255), ImColor(245,169,184,255) }},
        {Rainbow, { ImColor(255,0,0,255), ImColor(255,255,0,255), ImColor(0,255,0,255), ImColor(0,0,255,255) }},
        {Bubblegum, { ImColor(255,99,202,255), ImColor(255,195,195,255), ImColor(146,245,255,255), ImColor(249,255,148,255), ImColor(135,255,176,255) }},
        {Watermelon, { ImColor(255,0,100,255), ImColor(0,255,100,255) }},
        {Sunset, { ImColor(255,100,0,255), ImColor(255,0,150,255) }},
        {Poison, { ImColor(100,255,0,255), ImColor(0,200,100,255) }},
        {Custom, {}}
    };
};
