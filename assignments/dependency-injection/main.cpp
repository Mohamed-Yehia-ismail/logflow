#include <exception>
#include <iostream>
#include <string>

#include "ConsoleChannels.hpp"
#include "OrderProcessor.hpp"
#include "SmtpEmailChannel.hpp"

// Usage:
//   ./orders                     -> demo: the same order with EmailChannel, then SmsChannel
//   ./orders email-real ADDRESS  -> sends a REAL email to ADDRESS (needs SMTP_USER, SMTP_PASSWORD)
int main(int argc, char* argv[]) {
    const std::string mode = argc > 1 ? argv[1] : "demo";

    if (mode == "email-real") {
        if (argc < 3) {
            std::cerr << "usage: ./orders email-real you@example.com\n";
            return 2;
        }
        try {
            SmtpEmailChannel realEmail(SmtpSettings::fromEnvironment());
            OrderProcessor processor(realEmail);
            processor.completeOrder({1003, "Mohamed", argv[2], 499.00});
            std::cout << "Real email sent to " << argv[2] << "\n";
        } catch (const std::exception& e) {
            std::cerr << "error: " << e.what() << "\n";
            return 1;
        }
        return 0;
    }

    // Swapping channels at runtime: OrderProcessor's code is the same,
    // only the object passed to its constructor changes.
    EmailChannel email;
    SmsChannel sms;

    OrderProcessor withEmail(email);
    withEmail.completeOrder({1001, "Ali", "ali@example.com", 249.90});

    OrderProcessor withSms(sms);
    withSms.completeOrder({1002, "Ayse", "+90 555 123 45 67", 89.50});

    return 0;
}
