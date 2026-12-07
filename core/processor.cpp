#include "../include/processor.hpp"
#include <iostream>
#include <algorithm>

using std::pair;

pair<map<string, vector<EventBase*> >::iterator, bool> getResponse(const string & name, map<string, vector<EventBase*>> * proc) {
    pair<const string, vector<EventBase*>> data = std::make_pair(name, vector<EventBase*>());

    return proc->insert(data);
}

void EventProcessor::registerEvent(const string& name, EventBase* event) {
    if (!event) {
        return;
    }

    auto res = getResponse(name, &(this->_events));

    res.first->second.push_back(event);
}

EventProcessor::~EventProcessor() {
    for (auto & entry : this->_events) {
        vector<EventBase*> events = entry.second;

        for (EventBase *& event : events) {
            delete event;
        }

    }

    this->_events.clear();
}

void EventProcessor::run(std::string name) {
    auto registeredListeners = this->_events[name];

    if (registeredListeners.empty()) {
        return;
    }

    vector<EventBase*> sortedEvents = registeredListeners;
    std::sort(sortedEvents.begin(), sortedEvents.end(), [](EventBase* a, EventBase* b) {
        if (!a) return false;
        if (!b) return true;
        
        return a->getPriority() < b->getPriority();
    });

    for (auto& event : sortedEvents) {
        event->run();
    }
   
}