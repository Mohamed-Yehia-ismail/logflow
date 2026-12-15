#pragma once

#include <string>

// ===================== Abstraction =====================
// Every way of notifying a customer (email, SMS, push, ...) implements this.
// OrderProcessor only knows this interface, never a concrete channel.
class NotificationChannel {
public:
    virtual ~NotificationChannel() = default;
    virtual void send(const std::string& recipient, const std::string& message) = 0;
};
