# Assignment: Dependency Injection (Multi-Channel Notification Service)

`OrderProcessor` completes an order and notifies the customer. It does not create its
notification channel: the channel is passed to its constructor (constructor injection), and
`OrderProcessor` only knows the `NotificationChannel` interface. Adding SMS, push or real
email means adding a class, not changing `OrderProcessor`.

| Requirement | Where |
|-------------|-------|
| Abstraction `NotificationChannel` with `send(recipient, message)` | `NotificationChannel.hpp` |
| Two concrete channels printing formatted output | `EmailChannel`, `SmsChannel` in `ConsoleChannels.hpp` |
| `OrderProcessor` with constructor injection | `OrderProcessor.hpp`, `OrderProcessor.cpp` |
| Tests with a mock, no real I/O | `tests/MockNotificationChannel.hpp`, `tests/OrderProcessorTest.cpp` (GoogleTest) |
| Swapping channels at runtime | `main.cpp` |
| Sending a real email | `SmtpEmailChannel` (SMTP over libcurl): just another `NotificationChannel` |

![Class diagram](class-diagram.png)

## Build, run, test

```bash
make
./orders            # the same OrderProcessor with EmailChannel, then SmsChannel
make test           # 5 tests, all with MockNotificationChannel
```

## Send a real email

The password is never in the code; it is read from environment variables
(for Gmail, use an app password):

```bash
export SMTP_USER="you@gmail.com"
export SMTP_PASSWORD="your-app-password"
./orders email-real someone@example.com
```

The submitted document (Turkish) is `DependencyInjection_2304040472.pdf`.
