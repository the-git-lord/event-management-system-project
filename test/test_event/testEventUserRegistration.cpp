#include <vector>
#include <forward_list>
#include <gtest/gtest.h>

#include "event.hpp"
#include "user.hpp"
#include "testEventCreationHelperFunctions.hpp"
#include "testEventUserRegistrationHelperFunctions.hpp"

TEST(Event_User_Registration, Over_Capacity) {
	Event event = createValidEventOneCapacity();
	Participant user1 = Participant("Steve", "steve001", "1234");
	Participant user2 = Participant("John", "john025", "5678");

	ASSERT_EQ(event.addParticipant(user1), RegisterCode::ADDED_TO_EVENT);
	ASSERT_EQ(event.addParticipant(user2), RegisterCode::ADDED_TO_WAITLIST);
}

TEST(Event_User_Registration, Within_Capacity) {
	Event event = createValidEvent();
	Participant user1 = Participant("Steve", "steve001", "1234");
	Participant user2 = Participant("John", "john025", "5678");

	ASSERT_EQ(event.addParticipant(user1), RegisterCode::ADDED_TO_EVENT);
	ASSERT_EQ(event.addParticipant(user2), RegisterCode::ADDED_TO_EVENT);
}

TEST(Event_User_Registration, Event_Enrolled_User_Count_Match) {
	int enrolled = 0;
	
	Event event = createValidEvent();
	std::vector<User> fiveUsers = createFiveParticipants();
	for (User user : fiveUsers) {
		event.addParticipant(user);
	}

	std::forward_list<User> participants = event.getParticipants();
	for (User user : participants) {
		enrolled++;
	}

	ASSERT_EQ(event.getEnrolledSize(), enrolled);
}

TEST(TestEventUserRegistration, Duplicate_Registration) {
    Event event = createValidEvent();
    Participant user("Aditi", "aditi001", "1234");

    // Register the participant for the first time.
    ASSERT_EQ(event.addParticipant(user), RegisterCode::ADDED_TO_EVENT);

    // Registering the same participant again should be rejected.
    ASSERT_EQ(event.addParticipant(user),
              RegisterCode::REJECTED_ALREADY_ENROLLED);

    // The participant should only occupy one seat.
    ASSERT_EQ(event.getEnrolledSize(), 1u);
    ASSERT_TRUE(event.isEnrolled("aditi001"));
}
TEST(Event_User_Registration, Full_Waitlist_Rejects_Registration) {
	Event event = createValidEventOneCapacity();
	ASSERT_EQ(event.addParticipant(Participant("Steve", "steve001", "1234")), RegisterCode::ADDED_TO_EVENT);

	// Fill the waitlist (it holds 10 people)
	for (int i = 1; i <= 10; i++) {
		Participant waiting("Waiting", "wait" + std::to_string(i), "1234");
		ASSERT_EQ(event.addParticipant(waiting), RegisterCode::ADDED_TO_WAITLIST);
	}

	Participant oneTooMany("John", "john025", "5678");
	ASSERT_EQ(event.addParticipant(oneTooMany), RegisterCode::REJECTED_NO_AVAILABLE_SPACE);
	ASSERT_EQ(event.getSize(), 10);
}
TEST(Event_User_Registration, Cancellation_Promotes_Next_Waitlisted) {
	Event event = createValidEventOneCapacity();
	Participant steve("Steve", "steve001", "1234");
	Participant john("John", "john025", "5678");

	event.addParticipant(steve);
	ASSERT_EQ(event.addParticipant(john), RegisterCode::ADDED_TO_WAITLIST);

	ASSERT_TRUE(event.removeEnrolledParticipant("steve001"));

	// John moves from the waitlist into the event
	ASSERT_FALSE(event.isEnrolled("steve001"));
	ASSERT_TRUE(event.isEnrolled("john025"));
	ASSERT_EQ(event.getEnrolledSize(), 1u);
	ASSERT_EQ(event.getSize(), 0);
}
TEST(Event_User_Registration, Cancellation_Promotes_Priority_First) {
	Event event = createValidEventOneCapacity();
	Participant steve("Steve", "steve001", "1234");
	Participant john("John", "john025", "5678");
	Participant aditi("Aditi", "aditi001", "1234");

	event.addParticipant(steve);
	event.addParticipant(john);
	event.addPriorityParticipant(aditi);

	ASSERT_TRUE(event.removeEnrolledParticipant("steve001"));

	// The priority waitlist goes before the regular one
	ASSERT_TRUE(event.isEnrolled("aditi001"));
	ASSERT_FALSE(event.isEnrolled("john025"));
	ASSERT_EQ(event.getSize(), 1);
}
TEST(Event_User_Registration, Cancellation_With_Empty_Waitlist_Frees_Seat) {
	Event event = createValidEventOneCapacity();
	Participant steve("Steve", "steve001", "1234");

	event.addParticipant(steve);
	ASSERT_TRUE(event.removeEnrolledParticipant("steve001"));

	ASSERT_EQ(event.getEnrolledSize(), 0u);
	ASSERT_EQ(event.getRemainingCapacity(), 1);
}
TEST(Event_User_Registration, Event_Workshop_Users) {

}

TEST(Event_User_Registration, Event_Conference_Users) {

}

TEST(Event_User_Registration, Event_Training_Users) {

}

TEST(Event_User_Registration, Event_Community_Users) {

}

int main(int argc, char **argv) {
	testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}
