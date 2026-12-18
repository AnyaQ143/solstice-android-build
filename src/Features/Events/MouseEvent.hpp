#include <cstdint>
//
// Created by vastrakai on 6/29/2024.
//

#pragma once
#include "Event.hpp"

class MouseEvent : public CancelableEvent {
    // void* _this, char actionButtonId, char buttonData, int16_t x, int16_t y, int16_t dx, int16_t dy, bool forceMotionlessPointer);
public:
    void* mThis;
    char mActionButtonId;
    char mButtonData;
    int16_t mX;
    int16_t mY;
    int16_t mDx;
    int16_t mDy;
    bool mForceMotionlessPointer;

    explicit MouseEvent(void* _this, char actionButtonId, char buttonData, int16_t x, int16_t y, int16_t dx, int16_t dy, bool forceMotionlessPointer) {
        this->mThis = _this;
        this->mActionButtonId = actionButtonId;
        this->mButtonData = buttonData;
        this->mX = x;
        this->mY = y;
        this->mDx = dx;
        this->mDy = dy;
        this->mForceMotionlessPointer = forceMotionlessPointer;
    }
};
