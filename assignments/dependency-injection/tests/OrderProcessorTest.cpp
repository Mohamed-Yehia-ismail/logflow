#include <gtest/gtest.h>

#include <sstream>

#include "../ConsoleChannels.hpp"
#include "../OrderProcessor.hpp"
#include "MockNotificationChannel.hpp"

TEST(OrderProcessorTest, SendsTheConfirmationToTheCustomer) {
    MockNotificationChannel mock;
    OrderProcessor processor(mock);

    EXPECT_TRUE(processor.completeOrder({1001, "Ali", "ali@example.com", 249.90}));

    ASSERT_EQ(mock.calls.size(), 1u);
    EXPECT_EQ(mock.calls[0].recipient, "ali@example.com");
    EXPECT_EQ(mock.calls[0].message, "Hello Ali, your order #1001 is confirmed. Total: 249.90 TL");
}

TEST(OrderProcessorTest, SendsOneMessagePerOrder) {
    MockNotificationChannel mock;
    OrderProcessor processor(mock);

    processor.completeOrder({1, "A", "a@example.com", 10});
    processor.completeOrder({2, "B", "b@example.com", 20});

    ASSERT_EQ(mock.calls.size(), 2u);
    EXPECT_EQ(mock.calls[1].recipient, "b@example.com");
}

TEST(OrderProcessorTest, InvalidOrderSendsNothing) {
    MockNotificationChannel mock;
    OrderProcessor processor(mock);

    EXPECT_FALSE(processor.completeOrder({1, "A", "a@example.com", 0}));      // no total
    EXPECT_FALSE(processor.completeOrder({2, "B", "", 15}));                  // no recipient
    EXPECT_TRUE(mock.calls.empty());
}

TEST(ChannelTest, EmailAndSmsChannelsFormatTheirOutput) {
    std::ostringstream emailOut, smsOut;
    EmailChannel email(emailOut);
    SmsChannel sms(smsOut);

    email.send("ali@example.com", "Hi");
    sms.send("+90 555", "Hi");

    EXPECT_NE(emailOut.str().find("[EMAIL] To: ali@example.com"), std::string::npos);
    EXPECT_EQ(smsOut.str(), "[SMS] To: +90 555 | Hi\n");
}

TEST(ChannelTest, ProcessorWorksWithAnyChannel) {
    std::ostringstream out;
    SmsChannel sms(out);
    OrderProcessor processor(sms);    // same processor code, different channel

    processor.completeOrder({7, "Ayse", "+90 555", 5});

    EXPECT_EQ(out.str(), "[SMS] To: +90 555 | Hello Ayse, your order #7 is confirmed. Total: 5.00 TL\n");
}
