#pragma once

enum class EventPriority {
    Higth = 1,
    Normal,
    Low,
};

class EventBase {

public:
    virtual EventPriority getPriority() {
        return EventPriority::Normal;
    };

    virtual void run() {};

};
