#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <chrono>
#include <imgui.h>

#ifndef NOW
#define NOW std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count()
#endif

class ColorUtils {
public:
    static ImColor Rainbow(float seconds, float saturation, float brightness, int index);
    static ImColor LerpColors(float seconds, float index, std::vector<ImColor> colors, uint64_t ms = 0);
    static ImColor getThemedColor(float index, uint64_t ms = 0);
    static std::string removeColorCodes(const std::string& text);
};
