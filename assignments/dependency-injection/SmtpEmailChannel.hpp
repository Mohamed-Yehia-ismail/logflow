#pragma once

#include <string>

#include "NotificationChannel.hpp"

// SMTP server settings. The password is never written in the code:
// it is read from environment variables.
struct SmtpSettings {
    std::string host = "smtp.gmail.com";
    int port = 465;
    std::string user;       // the sender address, e.g. name@gmail.com
    std::string password;   // for Gmail: an "app password"

    // Reads SMTP_USER and SMTP_PASSWORD (and optionally SMTP_HOST, SMTP_PORT).
    // Throws std::runtime_error if user or password is missing.
    static SmtpSettings fromEnvironment();
};


// ===================== SmtpEmailChannel =====================
// Sends a REAL email over SMTP (using libcurl).
// It is just another NotificationChannel, so OrderProcessor does not change.
class SmtpEmailChannel : public NotificationChannel {
public:
    explicit SmtpEmailChannel(SmtpSettings settings) : settings(std::move(settings)) {}

    void send(const std::string& recipient, const std::string& message) override;

private:
    SmtpSettings settings;
};
