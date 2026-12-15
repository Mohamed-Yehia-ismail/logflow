#pragma once

#include <iostream>
#include <string>

#include "NotificationChannel.hpp"

// ===================== EmailChannel =====================
// Prints the email to the console (no real email is sent).
class EmailChannel : public NotificationChannel {
public:
    explicit EmailChannel(std::ostream& out = std::cout) : out(out) {}

    void send(const std::string& recipient, const std::string& message) override {
        out << "[EMAIL] To: " << recipient << "\n"
            << "        Subject: Order confirmation\n"
            << "        " << message << "\n";
    }

private:
    std::ostream& out;
};


// ===================== SmsChannel =====================
// Prints the SMS to the console (no real SMS is sent).
class SmsChannel : public NotificationChannel {
public:
    explicit SmsChannel(std::ostream& out = std::cout) : out(out) {}

    void send(const std::string& recipient, const std::string& message) override {
        out << "[SMS] To: " << recipient << " | " << message << "\n";
    }

private:
    std::ostream& out;
};
