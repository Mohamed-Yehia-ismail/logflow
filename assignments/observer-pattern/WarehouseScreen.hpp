#pragma once

#include <iostream>
#include <string>

#include "Observer.hpp"

// ===================== WarehouseScreen (concrete observer) =====================
// Only interested in paid orders: they must be packed.
class WarehouseScreen : public Observer {
public:
    void update(int orderId, const std::string& status) override {
        if (status == "Paid") {
            std::cout << "  [Warehouse] Pack order #" << orderId << std::endl;
        }
    }
};
