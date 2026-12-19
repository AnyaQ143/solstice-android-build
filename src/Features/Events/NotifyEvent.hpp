#pragma once
#include "Event.hpp"
#include <string>

struct Notification {
    enum class Type {
        Info,
        Warning,
        Error
    };

    std::string mMessage;
    Type mType = Type::Info;
    float mDuration = 3.0f;
    float mTimeShown = 0.0f;
    float mCurrentDuration = 0.0f;
    bool mIsTimeUp = false;

    Notification() = default;
    Notification(std::string message, Type type, float duration)
        : mMessage(std::move(message)), mType(type), mDuration(duration) {}
};

class NotifyEvent : public Event {
public:
    Notification mNotification;
    NotifyEvent(const Notification& n) : mNotification(n) {}
};
