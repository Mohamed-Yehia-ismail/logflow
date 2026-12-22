#pragma once

#include <string>

#include "Subject.hpp"

// ===================== Order (concrete subject) =====================
// When its status changes, it notifies its observers.
class Order : public Subject {
public:
    explicit Order(int id) : id(id) {}

    void setStatus(const std::string& newStatus) {
        if (newStatus == status) return;   // nothing changed, nobody is notified
        status = newStatus;
        notify(id, status);
    }

    const std::string& getStatus() const { return status; }

private:
    int id;
    std::string status = "Created";
};
