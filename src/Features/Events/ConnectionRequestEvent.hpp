#pragma once
#include "Event.hpp"
#include <string>

class ConnectionRequestEvent : public Event {
public:
    std::string* mServerAddress = nullptr;
};
