#pragma once

#include <string>

#include "NotificationChannel.hpp"

struct Order {
    int id;
    std::string customerName;
    std::string recipient;   // email address or phone number, depending on the channel
    double total;
};


// ===================== OrderProcessor (high-level) =====================
// Completes orders and notifies the customer.
// The channel is given from outside, in the constructor (constructor injection):
// OrderProcessor never creates an EmailChannel or SmsChannel itself.
class OrderProcessor {
public:
    explicit OrderProcessor(NotificationChannel& channel) : channel(channel) {}

    // Returns false (and sends nothing) if the order is not valid.
    bool completeOrder(const Order& order);

    static std::string confirmationMessage(const Order& order);

private:
    NotificationChannel& channel;
};
