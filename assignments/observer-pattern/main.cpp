#include <iostream>
#include <string>

#include "CustomerNotifier.hpp"
#include "Order.hpp"
#include "SalesReport.hpp"
#include "WarehouseScreen.hpp"

void changeStatus(Order& order, const std::string& status) {
    std::cout << "Order status -> " << status << std::endl;
    order.setStatus(status);
}

int main() {
    CustomerNotifier customer("Ali");
    WarehouseScreen warehouse;
    SalesReport report;

    Order order(1001);

    // 1. The observers subscribe to the order.
    order.attach(&customer);
    order.attach(&warehouse);
    order.attach(&report);

    // 2. One change, and every observer is notified automatically.
    changeStatus(order, "Paid");
    changeStatus(order, "Shipped");

    // 3. An observer can unsubscribe at runtime.
    std::cout << "(the customer turns notifications off)" << std::endl;
    order.detach(&customer);

    changeStatus(order, "Delivered");

    return 0;
}
