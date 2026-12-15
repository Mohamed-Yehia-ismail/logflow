#include "OrderProcessor.hpp"

#include <cstdio>

bool OrderProcessor::completeOrder(const Order& order) {
    if (order.total <= 0 || order.recipient.empty()) return false;

    // ... here the order would be saved, payment taken, etc. ...

    channel.send(order.recipient, confirmationMessage(order));
    return true;
}

std::string OrderProcessor::confirmationMessage(const Order& order) {
    char total[32];
    std::snprintf(total, sizeof total, "%.2f", order.total);
    return "Hello " + order.customerName + ", your order #" + std::to_string(order.id) +
           " is confirmed. Total: " + total + " TL";
}
