#pragma once

#include <map>
#include <vector>
#include <functional>
#include "event.hpp"

using std::string;
using std::map;
using std::vector;

class EventProcessor {

private:
    map<string, vector<EventBase*>> _events{};

public:
    ~EventProcessor();
    void registerEvent(const std::string& name, EventBase * event);

    void run(string name);
};

