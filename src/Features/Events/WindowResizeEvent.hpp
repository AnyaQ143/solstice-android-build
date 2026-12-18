#pragma once
#include "Event.hpp"

class WindowResizeEvent : public Event {
public:
    int mWidth = 0;
    int mHeight = 0;

    explicit WindowResizeEvent(int width, int height)
        : mWidth(width), mHeight(height) {}
};
