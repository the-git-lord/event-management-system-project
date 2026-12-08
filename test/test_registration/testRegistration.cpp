#include <gtest/gtest.h>
#include <iostream>
#include <sstream>
#include "registration_input.hpp"

class RegistrationTest : public testing::Test {
protected:
    std::streambuf* originalInput;

    void SetUp() override {
        originalInput = std::cin.rdbuf();
    }

    void TearDown() override {
        std::cin.rdbuf(originalInput);
        std::cin.clear();
    }

    Event createEvent() {
        Event event;
        event.setName("Python Workshop");
        event.setCapacity(1);
        event.setStartTime(0, 10, 8, 12, 2026);
        event.setEndTime(0, 12, 8, 12, 2026);
        event.setLocation("University Hall", "201");
        return event;
    }
};

TEST_F(RegistrationTest, RegisterLoggedInParticipant) {
    std::vector<Event> events{createEvent()};

    Participant user("Alice Brown", "alice", "1234");
    ASSERT_TRUE(user.login("alice", "1234"));

    std::istringstream input("0\n");
    std::cin.rdbuf(input.rdbuf());

    RegistrationInput::registerParticipant(events, user);

    EXPECT_TRUE(events[0].isEnrolled("alice"));
    EXPECT_EQ(events[0].getEnrolledSize(), 1u);
}

TEST_F(RegistrationTest, RejectLoggedOutParticipant) {
    std::vector<Event> events{createEvent()};

    Participant user("Alice Brown", "alice", "1234");

    RegistrationInput::registerParticipant(events, user);

    EXPECT_FALSE(events[0].isEnrolled("alice"));
    EXPECT_EQ(events[0].getEnrolledSize(), 0u);
}

TEST_F(RegistrationTest, FullEventAddsToWaitlist) {
    std::vector<Event> events{createEvent()};

    Participant first("Alice Brown", "alice", "1234");
    Participant second("John Smith", "john", "1234");

    ASSERT_TRUE(first.login("alice", "1234"));
    ASSERT_TRUE(second.login("john", "1234"));

    std::istringstream input("0\n0\n");
    std::cin.rdbuf(input.rdbuf());

    RegistrationInput::registerParticipant(events, first);
    RegistrationInput::registerParticipant(events, second);

    EXPECT_EQ(events[0].getEnrolledSize(), 1u);
    ASSERT_EQ(events[0].getRegularParticipants().size(), 1u);

    EXPECT_EQ(
        events[0].getRegularParticipants().front().getUsername(),
        "john"
    );
}
TEST_F(RegistrationTest, RejectDuplicateRegistration) {
    std::vector<Event> events{createEvent()};

    Participant user("Alice Brown", "alice", "1234");
    ASSERT_TRUE(user.login("alice", "1234"));

    std::istringstream input("0\n0\n");
    std::cin.rdbuf(input.rdbuf());

    RegistrationInput::registerParticipant(events, user);
    RegistrationInput::registerParticipant(events, user);

    EXPECT_EQ(events[0].getEnrolledSize(), 1u);
    EXPECT_EQ(events[0].getSize(), 0);
}
TEST_F(RegistrationTest, RejectDuplicateWaitlistRegistration) {
    std::vector<Event> events{createEvent()};

    Participant first("Alice Brown", "alice", "1234");
    Participant second("John Smith", "john", "1234");

    ASSERT_TRUE(first.login("alice", "1234"));
    ASSERT_TRUE(second.login("john", "1234"));

    std::istringstream input("0\n0\n0\n");
    std::cin.rdbuf(input.rdbuf());

    RegistrationInput::registerParticipant(events, first);
    RegistrationInput::registerParticipant(events, second);
    RegistrationInput::registerParticipant(events, second);

    EXPECT_EQ(events[0].getEnrolledSize(), 1u);
    EXPECT_EQ(events[0].getSize(), 1);
}
TEST_F(RegistrationTest, CancellationPromotesParticipant) {
    std::vector<Event> events{createEvent()};

    Participant first("Alice Brown", "alice", "1234");
    Participant second("John Smith", "john", "1234");

    ASSERT_TRUE(first.login("alice", "1234"));
    ASSERT_TRUE(second.login("john", "1234"));

    std::istringstream input("0\n0\n0\n");
    std::cin.rdbuf(input.rdbuf());

    RegistrationInput::registerParticipant(events, first);
    RegistrationInput::registerParticipant(events, second);
    RegistrationInput::cancelRegistration(events, first);

    EXPECT_FALSE(events[0].isEnrolled("alice"));
    EXPECT_TRUE(events[0].isEnrolled("john"));
    EXPECT_EQ(events[0].getSize(), 0);
}
TEST_F(RegistrationTest, CancelWaitlistRegistration) {
    std::vector<Event> events{createEvent()};

    Participant first("Alice Brown", "alice", "1234");
    Participant second("John Smith", "john", "1234");

    ASSERT_TRUE(first.login("alice", "1234"));
    ASSERT_TRUE(second.login("john", "1234"));

    std::istringstream input("0\n0\n0\n");
    std::cin.rdbuf(input.rdbuf());

    RegistrationInput::registerParticipant(events, first);
    RegistrationInput::registerParticipant(events, second);
    RegistrationInput::cancelRegistration(events, second);

    EXPECT_TRUE(events[0].isEnrolled("alice"));
    EXPECT_FALSE(events[0].isEnrolled("john"));
    EXPECT_EQ(events[0].getSize(), 0);
}
TEST_F(RegistrationTest, DisplayParticipants) {
    std::vector<Event> events{createEvent()};

    Participant first("Alice Brown", "alice", "1234");
    Participant second("John Smith", "john", "1234");

    ASSERT_EQ(events[0].addParticipant(first),
              RegisterCode::ADDED_TO_EVENT);

    ASSERT_EQ(events[0].addParticipant(second),
              RegisterCode::ADDED_TO_WAITLIST);

    std::istringstream input("0\n");
    std::cin.rdbuf(input.rdbuf());

    std::ostringstream output;
    std::streambuf* originalOutput = std::cout.rdbuf();
    std::cout.rdbuf(output.rdbuf());

    RegistrationInput::displayParticipants(events);

    std::cout.rdbuf(originalOutput);

    EXPECT_NE(output.str().find("Alice Brown"),
              std::string::npos);

    EXPECT_NE(output.str().find("John Smith"),
              std::string::npos);

    EXPECT_NE(output.str().find("Total waiting: 1"),
              std::string::npos);
}