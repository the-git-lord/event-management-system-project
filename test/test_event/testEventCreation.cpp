#include <vector>
#include <gtest/gtest.h>

#include "event.hpp"
#include "workshop.hpp"
#include "conference.hpp"
#include "training.hpp"
#include "community.hpp"
#include "testEventCreationHelperFunctions.hpp"
#include "testEventCheckHelperFunctions.hpp"

TEST(Event_Creation, Event_Time_Parameter_Boundaries) {
	Event event = Event();
	struct tm *startTime = (struct tm *)malloc(sizeof(struct tm));
	struct tm *endTime = (struct tm *)malloc(sizeof(struct tm));
	
	event = createEventOutOfBounds();
	startTime = event.getStartTime();
	endTime = event.getEndTime();

	ASSERT_TRUE(checkCapacityIsDefault(event));
	ASSERT_TRUE(checkTimeEqualDefault(startTime));
	ASSERT_TRUE(checkTimeEqualDefault(endTime));
}

TEST(Event_Creation, Event_Setters_And_Getters) {
	Event event = Event();
	Event temp = Event();

	event = createValidEvent();
	temp = createValidEventCopy(event);
	
	ASSERT_TRUE(checkEventEqual(event, temp));
}
TEST(TestEventCreation, Correct_Month) {
    Event event;

    // November should be stored as 10 in C++.
    event.setStartTime(0, 10, 24, 11, 2026);
    ASSERT_EQ(event.getStartTime()->tm_mon, 10);

    // December should be stored as 11.
    event.setStartTime(0, 10, 24, 12, 2026);
    ASSERT_EQ(event.getStartTime()->tm_mon, 11);
}

TEST(TestEventCreation, Correct_Duration) {
    Event event;

    // Workshop starts at 10 AM.
    event.setStartTime(0, 10, 24, 11, 2026);

    // Workshop ends at 12 PM.
    event.setEndTime(0, 12, 24, 11, 2026);

    // Two hours should equal 2/24 days.
    ASSERT_NEAR(event.getDurationDays(), 2.0 / 24.0, 0.0001);
}
TEST(Event_Type, Default_Type_Is_Workshop) {
	Event event;
	ASSERT_EQ(event.getType(), EventType::WORKSHOP);
}

TEST(Event_Type, Set_And_Get_Type) {
	Event event;
	event.setType(EventType::TRAINING);
	ASSERT_EQ(event.getType(), EventType::TRAINING);
}

TEST(Event_Type, Subclasses_Set_Their_Own_Type) {
	ASSERT_EQ(Workshop().getType(), EventType::WORKSHOP);
	ASSERT_EQ(Conference().getType(), EventType::CONFERENCE);
	ASSERT_EQ(Training().getType(), EventType::TRAINING);
	ASSERT_EQ(Community().getType(), EventType::COMMUNITY);
}

TEST(Event_Type, Type_Survives_Copy_Into_Event_Vector) {
	// Copying a subclass into vector<Event> slices it to a plain Event,
	// but the type is stored as data, so it is kept
	std::vector<Event> events;
	events.push_back(Conference());
	events.push_back(Community());

	ASSERT_EQ(events[0].getType(), EventType::CONFERENCE);
	ASSERT_EQ(events[1].getType(), EventType::COMMUNITY);
}

TEST(Event_Type, Type_Converts_To_Text_And_Back) {
	std::vector<EventType> types = {
		EventType::WORKSHOP, EventType::CONFERENCE,
		EventType::TRAINING, EventType::COMMUNITY
	};

	for (EventType original : types) {
		EventType loaded;
		ASSERT_TRUE(eventTypeFromString(eventTypeToString(original), loaded));
		ASSERT_EQ(loaded, original);
	}
}

TEST(Event_Type, Unknown_Text_Is_Rejected) {
	EventType type = EventType::TRAINING;

	ASSERT_FALSE(eventTypeFromString("BANANA", type));
	ASSERT_FALSE(eventTypeFromString("", type));
	ASSERT_EQ(type, EventType::TRAINING);
}

int main(int argc, char **argv) {
	testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}
