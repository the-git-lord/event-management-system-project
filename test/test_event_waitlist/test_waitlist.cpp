#include <iostream>
#include <string>
#include <gtest/gtest.h>
#include "event.hpp"
#include "testEventCreationHelperFunctions.hpp"

TEST(TestWaitlistHandling, WaitlistOverloaded) {
    Event event = createValidEvent();

    User user = Participant("Michael", "A", "1");

    for (int i = 0; i < 10; i++) {
        ASSERT_TRUE(event.Waitlist::addParticipant(user));
    }

    ASSERT_EQ(event.Waitlist::getSize(), 10);

    User extra = Participant("Alex", "B", "2");

    ASSERT_FALSE(event.Waitlist::addParticipant(extra));
    ASSERT_EQ(event.Waitlist::getSize(), 10);
}

TEST(TestWaitlistHandling, WaitlistEmpty) {
    Event event = createValidEvent();

    ASSERT_FALSE(event.Waitlist::hasParticipants());
    ASSERT_EQ(event.Waitlist::getSize(), 0);
}

TEST(TestWaitlistFunctionality, WaitlistParticipantAddition) {
    Event event = createValidEvent();

    User first = Participant("Michael", "A", "1");
    User second = Participant("Alex", "B", "2");

    ASSERT_TRUE(event.Waitlist::addParticipant(first));
    ASSERT_TRUE(event.Waitlist::addParticipant(second));

    ASSERT_EQ(event.Waitlist::getSize(), 2);

    ASSERT_STREQ(
        event.Waitlist::getNextParticipant().getName().c_str(),
        first.getName().c_str()
    );
}

TEST(TestWaitlistFunctionality, WaitlistParticipantRemoval) {
    Event event = createValidEvent();

    User first = Participant("Michael", "A", "1");
    User second = Participant("Alex", "B", "2");
    User third = Participant("Sarah", "C", "3");

    event.Waitlist::addParticipant(first);
    event.Waitlist::addParticipant(second);
    event.Waitlist::addParticipant(third);

    ASSERT_TRUE(event.Waitlist::removeParticipant(second));
    ASSERT_EQ(event.Waitlist::getSize(), 2);

    ASSERT_STREQ(
        event.Waitlist::getNextParticipant().getName().c_str(),
        first.getName().c_str()
    );

    ASSERT_TRUE(event.Waitlist::removeParticipant(first));

    ASSERT_STREQ(
        event.Waitlist::getNextParticipant().getName().c_str(),
        third.getName().c_str()
    );
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
TEST(TestWaitlistFunctionality, WaitlistPromotion) {
    Waitlist waitlist;

    User first = Participant("Michael", "A", "1");
    User second = Participant("John", "B", "2");

    waitlist.addParticipant(first);
    waitlist.addParticipant(second);

    User next = waitlist.promoteParticipant();

    ASSERT_EQ(next.getName(), first.getName());
    ASSERT_EQ(waitlist.getSize(), 1);
}

TEST(TestWaitlistFunctionality, WaitlistPriority) {
    Waitlist waitlist;

    User first = Participant("Michael", "A", "1");
    User second = Participant("John", "B", "2");

    waitlist.addParticipant(first);
    waitlist.addPriorityParticipant(second);

    User next = waitlist.promoteParticipant();

    ASSERT_EQ(next.getName(), second.getName());
    ASSERT_EQ(waitlist.getSize(), 1);
}

TEST(TestWaitlistFunctionality, WaitlistInvalidRemoval) {
    Waitlist waitlist;

    User first = Participant("Michael", "A", "1");

    ASSERT_FALSE(waitlist.removeParticipant(first));
    ASSERT_EQ(waitlist.getSize(), 0);
}

TEST(TestWaitlistFunctionality, UsernameAvailable) {
    Waitlist waitlist;
    std::list<User> users;

    ASSERT_EQ(waitlist.generateUsername(
        "Michael", "", "Smith", users), "MichaelSmith");
}

TEST(TestWaitlistFunctionality, UsernameDuplicate) {
    Waitlist waitlist;
    std::list<User> users;

    users.push_back(Participant("Michael Smith",
                                "MichaelSmith", "123"));

    ASSERT_EQ(waitlist.generateUsername(
        "Michael", "", "Smith", users), "MichaelSmith2");
}

TEST(TestWaitlistFunctionality, UsernameMiddleName) {
    Waitlist waitlist;
    std::list<User> users;

    users.push_back(Participant("Michael Smith",
                                "MichaelSmith", "123"));

    ASSERT_EQ(waitlist.generateUsername(
        "Michael", "James", "Smith", users),
        "MichaelJamesSmith");
}

TEST(TestWaitlistFunctionality, UsernameNumber) {
    Waitlist waitlist;
    std::list<User> users;

    users.push_back(Participant("Michael Smith",
                                "MichaelSmith", "123"));

    users.push_back(Participant("Michael James Smith",
                                "MichaelJamesSmith", "123"));

    ASSERT_EQ(waitlist.generateUsername(
        "Michael", "James", "Smith", users),
        "MichaelJamesSmith2");
}

TEST(TestWaitlistFunctionality, RegularWaitlistPosition) {
    Waitlist waitlist;

    User first = Participant("Michael", "A", "1");
    User second = Participant("Alex", "B", "2");

    waitlist.addParticipant(first);
    waitlist.addParticipant(second);

    ASSERT_EQ(waitlist.getWaitlistPosition("A"), 1);
    ASSERT_EQ(waitlist.getWaitlistPosition("B"), 2);
}

TEST(TestWaitlistFunctionality, PriorityWaitlistPosition) {
    Waitlist waitlist;

    User first = Participant("Michael", "A", "1");
    User second = Participant("Alex", "B", "2");

    waitlist.addParticipant(first);
    waitlist.addPriorityParticipant(second);

    ASSERT_EQ(waitlist.getWaitlistPosition("B"), 1);
    ASSERT_EQ(waitlist.getWaitlistPosition("A"), 2);
}

TEST(TestWaitlistFunctionality, WaitlistPositionNotFound) {
    Waitlist waitlist;

    ASSERT_EQ(waitlist.getWaitlistPosition("A"), 0);
}

TEST(TestWaitlistFunctionality, RegisteredParticipant) {
    Event event = createValidEvent();

    User user = Participant("Michael", "A", "1");

    event.addParticipant(user);

    ASSERT_TRUE(event.isEnrolled("A"));
    ASSERT_FALSE(event.isEnrolled("B"));
}

TEST(TestWaitlistFunctionality, CancellationHistory) {
    Waitlist waitlist;

    User user = Participant("Michael", "A", "1");

    waitlist.trackCancellation(user);

    ASSERT_EQ(waitlist.getCancelledParticipants().size(), 1);

    ASSERT_STREQ(
        waitlist.getCancelledParticipants().front().getUsername().c_str(),
        user.getUsername().c_str()
    );
}