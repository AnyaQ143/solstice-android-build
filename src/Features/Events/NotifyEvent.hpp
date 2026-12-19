#pragma once
#include "Event.hpp"
#include <Features/Modules/Visual/Notifications.hpp>

class NotifyEvent : public Event {
public:
    Notification mNotification;
    NotifyEvent(const Notification& n) : mNotification(n) {}
};
