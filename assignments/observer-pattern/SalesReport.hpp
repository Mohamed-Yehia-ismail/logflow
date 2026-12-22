#pragma once

#include <iostream>
#include <string>

#include "Observer.hpp"

// ===================== SalesReport (concrete observer) =====================
// Counts the delivered orders.
class SalesReport : public Observer {
public:
    void update(int /*orderId*/, const std::string& status) override {
        if (status == "Delivered") {
            delivered++;
            std::cout << "  [Report]    Delivered orders so far: " << delivered << std::endl;
        }
    }

    int getDelivered() const { return delivered; }

private:
    int delivered = 0;
};
