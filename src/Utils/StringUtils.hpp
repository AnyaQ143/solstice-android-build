#pragma once
#include <string>
#include <algorithm>
#include <cctype>

class StringUtils {
public:
    static std::string toLower(const std::string& str) {
        std::string out = str;
        std::transform(out.begin(), out.end(), out.begin(), [](unsigned char c){ return std::tolower(c); });
        return out;
    }
    static std::string toUpper(const std::string& str) {
        std::string out = str;
        std::transform(out.begin(), out.end(), out.begin(), [](unsigned char c){ return std::toupper(c); });
        return out;
    }
    static bool contains(const std::string& str, const std::string& sub) {
        return str.find(sub) != std::string::npos;
    }
    static bool equalsIgnoreCase(const std::string& a, const std::string& b) {
        return toLower(a) == toLower(b);
    }
};
