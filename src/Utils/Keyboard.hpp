#pragma once
#include <string>
#include <unordered_map>

#ifndef VK_ESCAPE
#define VK_ESCAPE 0x1B
#define VK_SHIFT 0x10
#define VK_TAB 0x09
#endif

class Keyboard {
public:
    static inline std::unordered_map<std::string, int> mKeyMap = {
        {"a", 'A'}, {"b", 'B'}, {"c", 'C'}, {"d", 'D'}, {"e", 'E'},
        {"f", 'F'}, {"g", 'G'}, {"h", 'H'}, {"i", 'I'}, {"j", 'J'},
        {"k", 'K'}, {"l", 'L'}, {"m", 'M'}, {"n", 'N'}, {"o", 'O'},
        {"p", 'P'}, {"q", 'Q'}, {"r", 'R'}, {"s", 'S'}, {"t", 'T'},
        {"u", 'U'}, {"v", 'V'}, {"w", 'W'}, {"x", 'X'}, {"y", 'Y'},
        {"z", 'Z'}, {"none", 0}
    };
    static inline std::unordered_map<int, bool> mPressedKeys;
    static int getKeyId(const std::string& str);
    static bool isUsingMoveKeys(bool includeSpaceShift = false);
    static bool isStrafing();
    static std::string getKey(int keyId);
};
