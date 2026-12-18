#include "Interface.hpp"
Interface::Interface() : ModuleBase("Interface", "Customize the visuals!", ModuleCategory::Visual, 0, true) {
    addSettings(&mNamingStyle, &mMode, &mFont, &mColors, &mColor1, &mColor2, &mColor3, &mColor4, &mColor5, &mColor6, &mColorSpeed, &mSaturation);
    mNames = { {Lowercase,"interface"}, {LowercaseSpaced,"interface"}, {Normal,"Interface"}, {NormalSpaced,"Interface"} };
}
std::vector<ImColor> Interface::getCustomColors() {
    std::vector<ImColor> colors;
    colors.push_back(mColor1.getAsImColor());
    if (mColors.mValue >= 2) colors.push_back(mColor2.getAsImColor());
    if (mColors.mValue >= 3) colors.push_back(mColor3.getAsImColor());
    if (mColors.mValue >= 4) colors.push_back(mColor4.getAsImColor());
    if (mColors.mValue >= 5) colors.push_back(mColor5.getAsImColor());
    if (mColors.mValue >= 6) colors.push_back(mColor6.getAsImColor());
    return colors;
}
