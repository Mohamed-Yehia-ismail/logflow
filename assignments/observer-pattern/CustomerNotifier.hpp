#pragma once

#include <iostream>
#include <string>

#include "Observer.hpp"

// ===================== CustomerNotifier (concrete observer) =====================
// Tells the customer about every change.
class CustomerNotifier : public Observer {
public:
    explicit CustomerNotifier(const std::string& name) : name(name) {}

    void update(int orderId, const std::string& status) override {
        std::cout << "  [Customer]  Dear " << name << ", your order #" << orderId
                  << " is now: " << status << std::endl;
    }

private:
    std::string name;
};
