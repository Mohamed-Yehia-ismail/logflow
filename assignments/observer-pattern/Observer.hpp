#pragma once

#include <string>

// ===================== Observer (interface) =====================
// Everyone who wants to know about changes implements this.
class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(int orderId, const std::string& status) = 0;
};
