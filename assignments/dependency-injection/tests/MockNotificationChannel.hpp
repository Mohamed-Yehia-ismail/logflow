#pragma once

#include <string>
#include <vector>

#include "../NotificationChannel.hpp"

// Test double: remembers every call instead of sending anything (no real I/O).
class MockNotificationChannel : public NotificationChannel {
public:
    struct Call {
        std::string recipient;
        std::string message;
    };

    void send(const std::string& recipient, const std::string& message) override {
        calls.push_back({recipient, message});
    }

    std::vector<Call> calls;
};
