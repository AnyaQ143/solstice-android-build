#pragma once
#include <string>
#include <unordered_map>

class Keyboard {
public:
    static inline std::unordered_map<std::string, int> mKeyMap;
    static inline bool mPressedKeys[256] = {};
    static int getKeyId(const std::string& str);
    static bool isUsingMoveKeys(bool includeSpaceShift = true);
    static bool isStrafing();
    static std::string getKey(int keyId);
};
