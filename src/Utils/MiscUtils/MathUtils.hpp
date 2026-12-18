#pragma once
#include <cmath>
#include <algorithm>
#include <glm/glm.hpp>
#include <imgui.h>

class MathUtils {
public:
    static inline glm::vec2 fov = {0, 0};
    static inline glm::vec2 displaySize = {1080, 1920};
    static inline glm::vec3 origin = {0, 0, 0};
    static float animate(float endPoint, float current, float speed) {
        float delta = ImGui::GetIO().DeltaTime;
        return current + (endPoint - current) * std::min(1.0f, speed * delta);
    }
    static float lerp(float a, float b, float t) { return a + (b - a) * t; }
    static glm::vec3 lerp(glm::vec3& a, glm::vec3& b, float t) { return a + (b - a) * t; }
    static ImVec4 lerp(ImVec4& a, ImVec4& b, float t) { return ImVec4(lerp(a.x,b.x,t), lerp(a.y,b.y,t), lerp(a.z,b.z,t), lerp(a.w,b.w,t)); }
    static ImVec2 lerp(ImVec2& a, ImVec2& b, float t) { return ImVec2(lerp(a.x,b.x,t), lerp(a.y,b.y,t)); }
    static ImColor lerpImColor(ImColor& a, ImColor& b, float t) { return ImColor(lerp(a.Value.x,b.Value.x,t), lerp(a.Value.y,b.Value.y,t), lerp(a.Value.z,b.Value.z,t), lerp(a.Value.w,b.Value.w,t)); }
    template <typename T> static T clamp(T value, T min, T max) { return std::max(min, std::min(value, max)); }
    static float clamp(float value, float min, float max) { return std::max(min, std::min(value, max)); }
    static float random(float min, float max);
    static int random(int min, int max);
    static float randomFloat(float min, float max) { return random(min, max); }
    static float wrap(float val, float min, float max) {
        float range = max - min;
        return min + std::fmod(std::fmod(val - min, range) + range, range);
    }
};
