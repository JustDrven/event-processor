#include "../include/base.hpp"
#include <iostream>

class TestEvent : public EventBase {

public:
    void run() override {
        std::cout << "Hello world from event" << std::endl;
    }

};

class HeheEvent : public EventBase {

public:
    void run() override {
        std::cout << "Michael Jackson Hehe" << std::endl;
    }

    EventPriority getPriority() override {
        return EventPriority::Higth;
    }

};

#define TEST_NAMESPACE "System\\Test"

int main() {
    EventProcessor * processor = new EventProcessor();

    processor->registerEvent(TEST_NAMESPACE, new TestEvent());
    processor->registerEvent(TEST_NAMESPACE, new HeheEvent());

    processor->run(TEST_NAMESPACE);

    delete processor;

    return 0;
}

