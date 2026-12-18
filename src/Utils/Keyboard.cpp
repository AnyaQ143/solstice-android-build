#include "Keyboard.hpp"
#include "StringUtils.hpp"

int Keyboard::getKeyId(const std::string& str) {
    return mKeyMap[StringUtils::toLower(str)];
}

bool Keyboard::isUsingMoveKeys(bool) {
    return false;
}

bool Keyboard::isStrafing() {
    return false;
}

std::string Keyboard::getKey(int keyId) {
    for (const auto& [key, value] : mKeyMap) {
        if (value == keyId) return StringUtils::toUpper(key);
    }
    return "unknown";
}
