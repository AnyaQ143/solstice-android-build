#pragma once
#include <string>
class ClientInstance {
public:
    static ClientInstance* get() { static ClientInstance inst; return &inst; }
    void playUi(const std::string&, float, float) {}
    void grabMouse() {}
    void releaseMouse() {}
    bool getMouseGrabbed() const { return false; }
};
