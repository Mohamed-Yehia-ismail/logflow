#pragma once

#include <algorithm>
#include <string>
#include <vector>

#include "Observer.hpp"

// ===================== Subject =====================
// Keeps the list of observers and notifies all of them.
// It only knows the Observer interface, never a concrete observer.
class Subject {
public:
    virtual ~Subject() = default;

    void attach(Observer* observer) {
        const bool known = std::find(observers.begin(), observers.end(), observer) != observers.end();
        if (observer != nullptr && !known) observers.push_back(observer);
    }

    void detach(Observer* observer) {
        observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
    }

protected:
    void notify(int orderId, const std::string& status) const {
        // A copy, so an observer may detach itself while it is being notified.
        const std::vector<Observer*> current = observers;
        for (Observer* observer : current) observer->update(orderId, status);
    }

private:
    std::vector<Observer*> observers;   // not owned
};
