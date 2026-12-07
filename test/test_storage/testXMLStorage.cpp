#include <gtest/gtest.h>
#include <cstdio>
#include <fstream>
#include <tinyxml2.h>
#include "storage.hpp"

class XMLStorageTest : public testing::Test {
protected:
    const std::string filename = "test_events.xml";

    void TearDown() override {
        std::remove(filename.c_str());
    }

    Event createSampleEvent() {
        Event event;

        event.setName("Python Workshop");
        event.setCapacity(30);
        event.setStartTime(0, 10, 8, 12, 2026);
        event.setEndTime(0, 12, 8, 12, 2026);
        event.setLocation("University Hall", "201");

        return event;
    }
};

TEST_F(XMLStorageTest, SaveEvents) {
    std::vector<Event> events;
    events.push_back(createSampleEvent());

    ASSERT_TRUE(XMLStorage::saveEvents(events, filename));

    std::ifstream file(filename);
    ASSERT_TRUE(file.good());
}

TEST_F(XMLStorageTest, SaveAndLoadEvent) {
    std::vector<Event> events;
    events.push_back(createSampleEvent());

    ASSERT_TRUE(XMLStorage::saveEvents(events, filename));

    std::vector<Event> loaded;

    ASSERT_TRUE(XMLStorage::loadEvents(loaded, filename));
    ASSERT_EQ(loaded.size(), 1u);

    EXPECT_EQ(loaded[0].getName(), "Python Workshop");
    EXPECT_EQ(loaded[0].getCapacity(), 30u);

    EXPECT_EQ(loaded[0].getStartTime()->tm_hour, 10);
    EXPECT_EQ(loaded[0].getEndTime()->tm_hour, 12);
    EXPECT_EQ(loaded[0].getStartTime()->tm_mon, 11);
    EXPECT_EQ(loaded[0].getStartTime()->tm_mday, 8);
    EXPECT_EQ(loaded[0].getStartTime()->tm_year, 126);

    EXPECT_EQ(loaded[0].getLocation().building,
              "University Hall");

    EXPECT_EQ(loaded[0].getLocation().room, "201");
}

TEST_F(XMLStorageTest, MultipleEvents) {
    std::vector<Event> events;

    Event first = createSampleEvent();
    Event second = createSampleEvent();

    second.setName("Training Session");

    events.push_back(first);
    events.push_back(second);

    ASSERT_TRUE(XMLStorage::saveEvents(events, filename));

    std::vector<Event> loaded;

    ASSERT_TRUE(XMLStorage::loadEvents(loaded, filename));
    ASSERT_EQ(loaded.size(), 2u);

    EXPECT_EQ(loaded[0].getName(), "Python Workshop");
    EXPECT_EQ(loaded[1].getName(), "Training Session");
}

TEST_F(XMLStorageTest, EmptyEventList) {
    std::vector<Event> events;

    ASSERT_TRUE(XMLStorage::saveEvents(events, filename));
    ASSERT_TRUE(XMLStorage::loadEvents(events, filename));

    EXPECT_TRUE(events.empty());
}

TEST_F(XMLStorageTest, MissingFile) {
    std::remove(filename.c_str());

    std::vector<Event> events;

    EXPECT_FALSE(XMLStorage::loadEvents(events, filename));
}

TEST_F(XMLStorageTest, InvalidXML) {
    std::ofstream file(filename);
    file << "<Invalid>";
    file.close();

    std::vector<Event> events;
    events.push_back(createSampleEvent());

    EXPECT_FALSE(XMLStorage::loadEvents(events, filename));

    ASSERT_EQ(events.size(), 1u);
    EXPECT_EQ(events[0].getName(), "Python Workshop");
}

TEST_F(XMLStorageTest, RejectEmptyEventName) {
    Event event = createSampleEvent();
    event.setName("");

    std::vector<Event> events{event};

    EXPECT_FALSE(XMLStorage::saveEvents(events, filename));
}

TEST_F(XMLStorageTest, RejectZeroCapacityInXML) {
    std::ofstream file(filename);

    file << R"(
        <Events>
            <Event name="Python Workshop" capacity="0">
                <StartTime minute="0" hour="10"
                    day="8" month="12" year="2026"/>
                <EndTime minute="0" hour="12"
                    day="8" month="12" year="2026"/>
                <Location building="University Hall" room="201"/>
            </Event>
        </Events>
    )";

    file.close();

    std::vector<Event> loaded;

    EXPECT_FALSE(XMLStorage::loadEvents(loaded, filename));
    EXPECT_TRUE(loaded.empty());
}

TEST_F(XMLStorageTest, RejectEndBeforeStart) {
    Event event = createSampleEvent();
    event.setEndTime(0, 9, 8, 12, 2026);

    std::vector<Event> events{event};

    EXPECT_FALSE(XMLStorage::saveEvents(events, filename));
}

TEST_F(XMLStorageTest, RejectSameStartAndEndTime) {
    Event event = createSampleEvent();
    event.setEndTime(0, 10, 8, 12, 2026);

    std::vector<Event> events{event};

    EXPECT_FALSE(XMLStorage::saveEvents(events, filename));
}

TEST_F(XMLStorageTest, RejectEmptyLocation) {
    Event event = createSampleEvent();
    event.setLocation("", "");

    std::vector<Event> events{event};

    EXPECT_FALSE(XMLStorage::saveEvents(events, filename));
}

TEST_F(XMLStorageTest, FailedSavePreservesExistingFile) {
    std::vector<Event> events{createSampleEvent()};

    ASSERT_TRUE(XMLStorage::saveEvents(events, filename));

    events[0].setName("");

    EXPECT_FALSE(XMLStorage::saveEvents(events, filename));

    std::vector<Event> loaded;

    ASSERT_TRUE(XMLStorage::loadEvents(loaded, filename));
    ASSERT_EQ(loaded.size(), 1u);
    EXPECT_EQ(loaded[0].getName(), "Python Workshop");
}

TEST_F(XMLStorageTest, SpecialCharactersInXML) {
    Event event = createSampleEvent();
    event.setName("Research & Development <Workshop>");

    std::vector<Event> events{event};

    ASSERT_TRUE(XMLStorage::saveEvents(events, filename));

    std::vector<Event> loaded;

    ASSERT_TRUE(XMLStorage::loadEvents(loaded, filename));
    ASSERT_EQ(loaded.size(), 1u);

    EXPECT_EQ(loaded[0].getName(),
              "Research & Development <Workshop>");
}

TEST_F(XMLStorageTest, RejectInvalidCalendarDate) {
    Event event = createSampleEvent();

    event.setStartTime(0, 10, 30, 2, 2026);
    event.setEndTime(0, 12, 30, 2, 2026);

    std::vector<Event> events{event};

    EXPECT_FALSE(XMLStorage::saveEvents(events, filename));
}

TEST_F(XMLStorageTest, AcceptLeapYearDate) {
    Event event = createSampleEvent();

    event.setStartTime(0, 10, 29, 2, 2028);
    event.setEndTime(0, 12, 29, 2, 2028);

    std::vector<Event> events{event};

    ASSERT_TRUE(XMLStorage::saveEvents(events, filename));

    std::vector<Event> loaded;

    ASSERT_TRUE(XMLStorage::loadEvents(loaded, filename));
    ASSERT_EQ(loaded.size(), 1u);

    EXPECT_EQ(loaded[0].getStartTime()->tm_mday, 29);
}


TEST_F(XMLStorageTest, SaveAndLoadRegisteredParticipants) {
    Event event = createSampleEvent();

    Participant alice("Alice Brown", "alicebrown", "test123");
    Participant john("John Smith", "johnsmith", "test456");

    ASSERT_EQ(event.addParticipant(alice),
              RegisterCode::ADDED_TO_EVENT);

    ASSERT_EQ(event.addParticipant(john),
              RegisterCode::ADDED_TO_EVENT);

    std::vector<Event> events{event};
    ASSERT_TRUE(XMLStorage::saveEvents(events, filename));

    std::vector<Event> loaded;
    ASSERT_TRUE(XMLStorage::loadEvents(loaded, filename));

    ASSERT_EQ(loaded.size(), 1u);
    EXPECT_EQ(loaded[0].getEnrolledSize(), 2u);
    EXPECT_TRUE(loaded[0].isEnrolled("alicebrown"));
    EXPECT_TRUE(loaded[0].isEnrolled("johnsmith"));
}

TEST_F(XMLStorageTest, SaveAndLoadWaitlists) {
    Event event = createSampleEvent();
    event.setCapacity(1);

    Participant alice("Alice Brown", "alicebrown", "test123");
    Participant bob("Bob Smith", "bobsmith", "test123");
    Participant charlie("Charlie Green", "charliegreen", "test123");
    Participant sarah("Sarah Jones", "sarahjones", "test123");

    ASSERT_EQ(event.addParticipant(alice),
              RegisterCode::ADDED_TO_EVENT);

    ASSERT_EQ(event.addParticipant(bob),
              RegisterCode::ADDED_TO_WAITLIST);

    ASSERT_EQ(event.addParticipant(charlie),
              RegisterCode::ADDED_TO_WAITLIST);

    ASSERT_TRUE(event.addPriorityParticipant(sarah));

    std::vector<Event> events{event};
    ASSERT_TRUE(XMLStorage::saveEvents(events, filename));

    std::vector<Event> loaded;
    ASSERT_TRUE(XMLStorage::loadEvents(loaded, filename));

    ASSERT_EQ(loaded.size(), 1u);

    EXPECT_EQ(loaded[0].getEnrolledSize(), 1u);
    EXPECT_EQ(loaded[0].getSize(), 3);

    const auto& regular = loaded[0].getRegularParticipants();
    const auto& priority = loaded[0].getPriorityParticipants();

    ASSERT_EQ(regular.size(), 2u);
    ASSERT_EQ(priority.size(), 1u);

    EXPECT_EQ(regular.front().getUsername(), "bobsmith");
    EXPECT_EQ(regular.back().getUsername(), "charliegreen");
    EXPECT_EQ(priority.front().getUsername(), "sarahjones");

    EXPECT_EQ(loaded[0].getNextParticipant().getUsername(),
              "sarahjones");
}

TEST_F(XMLStorageTest, PreservePasswordCredentials) {
    Event event = createSampleEvent();

    Participant alice("Alice Brown", "alicebrown", "test123");

    ASSERT_EQ(event.addParticipant(alice),
              RegisterCode::ADDED_TO_EVENT);

    std::vector<Event> events{event};
    ASSERT_TRUE(XMLStorage::saveEvents(events, filename));

    std::vector<Event> loaded;
    ASSERT_TRUE(XMLStorage::loadEvents(loaded, filename));

    ASSERT_EQ(loaded.size(), 1u);

    auto participants = loaded[0].getParticipants();
    ASSERT_FALSE(participants.empty());

    User restored = participants.front();

    EXPECT_EQ(restored.getPasswordSalt(),
              alice.getPasswordSalt());

    EXPECT_EQ(restored.getPasswordHash(),
              alice.getPasswordHash());

    EXPECT_FALSE(restored.isLoggedIn());
    EXPECT_FALSE(restored.login("alicebrown", "wrongpassword"));
    EXPECT_TRUE(restored.login("alicebrown", "test123"));
}

TEST_F(XMLStorageTest, RejectInvalidParticipantUsername) {
    Event event = createSampleEvent();

    Participant user("Alice Brown", "", "test123");

    ASSERT_EQ(event.addParticipant(user),
              RegisterCode::ADDED_TO_EVENT);

    std::vector<Event> events{event};

    EXPECT_FALSE(XMLStorage::saveEvents(events, filename));
}

TEST_F(XMLStorageTest, RejectDuplicateWaitlistUsernames) {
    Event event = createSampleEvent();

    Participant user("Alice Brown", "alicebrown", "test123");

    ASSERT_TRUE(event.Waitlist::addParticipant(user));
    ASSERT_TRUE(event.addPriorityParticipant(user));

    std::vector<Event> events{event};

    EXPECT_FALSE(XMLStorage::saveEvents(events, filename));
}

TEST_F(XMLStorageTest, RejectDuplicateEnrolledAndWaitlistedUser) {
    Event event = createSampleEvent();

    Participant user("Alice Brown", "alicebrown", "test123");

    ASSERT_EQ(event.addParticipant(user),
              RegisterCode::ADDED_TO_EVENT);

    ASSERT_TRUE(event.Waitlist::addParticipant(user));

    std::vector<Event> events{event};

    EXPECT_FALSE(XMLStorage::saveEvents(events, filename));
}

TEST_F(XMLStorageTest, RejectMissingParticipantSection) {
    std::vector<Event> events{createSampleEvent()};
    ASSERT_TRUE(XMLStorage::saveEvents(events, filename));

    tinyxml2::XMLDocument doc;
    ASSERT_EQ(doc.LoadFile(filename.c_str()),
              tinyxml2::XML_SUCCESS);

    auto* event = doc.RootElement()->FirstChildElement("Event");
    ASSERT_NE(event, nullptr);

    auto* regular = event->FirstChildElement("RegularWaitlist");
    ASSERT_NE(regular, nullptr);

    event->DeleteChild(regular);

    ASSERT_EQ(doc.SaveFile(filename.c_str()),
              tinyxml2::XML_SUCCESS);

    std::vector<Event> loaded;
    EXPECT_FALSE(XMLStorage::loadEvents(loaded, filename));
}

TEST_F(XMLStorageTest, RejectDuplicateParticipantSection) {
    std::vector<Event> events{createSampleEvent()};
    ASSERT_TRUE(XMLStorage::saveEvents(events, filename));

    tinyxml2::XMLDocument doc;
    ASSERT_EQ(doc.LoadFile(filename.c_str()),
              tinyxml2::XML_SUCCESS);

    auto* event = doc.RootElement()->FirstChildElement("Event");
    ASSERT_NE(event, nullptr);

    event->InsertEndChild(doc.NewElement("RegularWaitlist"));

    ASSERT_EQ(doc.SaveFile(filename.c_str()),
              tinyxml2::XML_SUCCESS);

    std::vector<Event> loaded;
    EXPECT_FALSE(XMLStorage::loadEvents(loaded, filename));
}

TEST_F(XMLStorageTest, RejectUnexpectedParticipantElement) {
    std::vector<Event> events{createSampleEvent()};
    ASSERT_TRUE(XMLStorage::saveEvents(events, filename));

    tinyxml2::XMLDocument doc;
    ASSERT_EQ(doc.LoadFile(filename.c_str()),
              tinyxml2::XML_SUCCESS);

    auto* event = doc.RootElement()->FirstChildElement("Event");
    ASSERT_NE(event, nullptr);

    auto* regular = event->FirstChildElement("RegularWaitlist");
    ASSERT_NE(regular, nullptr);

    regular->InsertEndChild(doc.NewElement("InvalidEntry"));

    ASSERT_EQ(doc.SaveFile(filename.c_str()),
              tinyxml2::XML_SUCCESS);

    std::vector<Event> loaded;
    EXPECT_FALSE(XMLStorage::loadEvents(loaded, filename));
}
TEST_F(XMLStorageTest, SaveAndLoadEventTypes) {
    std::vector<EventType> types = {
        EventType::WORKSHOP,
        EventType::CONFERENCE,
        EventType::TRAINING,
        EventType::COMMUNITY
    };

    std::vector<Event> events;

    for (EventType type : types) {
        Event event = createSampleEvent();
        event.setType(type);
        events.push_back(event);
    }

    ASSERT_TRUE(XMLStorage::saveEvents(events, filename));

    std::vector<Event> loaded;

    ASSERT_TRUE(XMLStorage::loadEvents(loaded, filename));
    ASSERT_EQ(loaded.size(), types.size());

    for (size_t i = 0; i < types.size(); i++) {
        EXPECT_EQ(loaded[i].getType(), types[i]);
    }
}
TEST_F(XMLStorageTest, MissingEventTypeDefaultsToWorkshop) {
    std::vector<Event> events{createSampleEvent()};
    ASSERT_TRUE(XMLStorage::saveEvents(events, filename));

    tinyxml2::XMLDocument doc;
    ASSERT_EQ(doc.LoadFile(filename.c_str()),
              tinyxml2::XML_SUCCESS);

    auto* event = doc.RootElement()->FirstChildElement("Event");
    ASSERT_NE(event, nullptr);

    event->DeleteAttribute("type");

    ASSERT_EQ(doc.SaveFile(filename.c_str()),
              tinyxml2::XML_SUCCESS);

    std::vector<Event> loaded;

    ASSERT_TRUE(XMLStorage::loadEvents(loaded, filename));
    ASSERT_EQ(loaded.size(), 1u);

    EXPECT_EQ(loaded[0].getType(), EventType::WORKSHOP);
}
TEST_F(XMLStorageTest, UnknownEventTypeDefaultsToWorkshop) {
    std::vector<Event> events{createSampleEvent()};
    ASSERT_TRUE(XMLStorage::saveEvents(events, filename));

    tinyxml2::XMLDocument doc;
    ASSERT_EQ(doc.LoadFile(filename.c_str()),
              tinyxml2::XML_SUCCESS);

    auto* event = doc.RootElement()->FirstChildElement("Event");
    ASSERT_NE(event, nullptr);

    event->SetAttribute("type", "INVALID");

    ASSERT_EQ(doc.SaveFile(filename.c_str()),
              tinyxml2::XML_SUCCESS);

    std::vector<Event> loaded;

    ASSERT_TRUE(XMLStorage::loadEvents(loaded, filename));
    ASSERT_EQ(loaded.size(), 1u);

    EXPECT_EQ(loaded[0].getType(), EventType::WORKSHOP);
}
TEST_F(XMLStorageTest, SaveAndLoadCancellationHistory) {
    std::vector<Event> events{createSampleEvent()};

    Participant user("Alice Brown", "alice", "1234");

    ASSERT_EQ(events[0].addParticipant(user),
              RegisterCode::ADDED_TO_EVENT);

    ASSERT_TRUE(events[0].removeEnrolledParticipant("alice"));

    ASSERT_TRUE(XMLStorage::saveEvents(events, filename));

    std::vector<Event> loaded;
    ASSERT_TRUE(XMLStorage::loadEvents(loaded, filename));
    ASSERT_EQ(loaded.size(), 1u);

    ASSERT_EQ(loaded[0].getCancelledParticipants().size(), 1u);

    EXPECT_EQ(
        loaded[0].getCancelledParticipants().front().getUsername(),
        "alice"
    );

    EXPECT_FALSE(loaded[0].isEnrolled("alice"));
}
TEST_F(XMLStorageTest, PreserveRepeatedCancellations) {
    std::vector<Event> events{createSampleEvent()};

    Participant user("Alice Brown", "alice", "1234");

    for (int i = 0; i < 2; i++) {
        ASSERT_EQ(events[0].addParticipant(user),
                  RegisterCode::ADDED_TO_EVENT);

        ASSERT_TRUE(events[0].removeEnrolledParticipant("alice"));
    }

    ASSERT_EQ(events[0].addParticipant(user),
              RegisterCode::ADDED_TO_EVENT);

    ASSERT_TRUE(XMLStorage::saveEvents(events, filename));

    std::vector<Event> loaded;
    ASSERT_TRUE(XMLStorage::loadEvents(loaded, filename));
    ASSERT_EQ(loaded.size(), 1u);

    EXPECT_EQ(loaded[0].getCancelledParticipants().size(), 2u);
    EXPECT_TRUE(loaded[0].isEnrolled("alice"));
}
TEST_F(XMLStorageTest, MissingCancellationSection) {
    std::vector<Event> events{createSampleEvent()};

    ASSERT_TRUE(XMLStorage::saveEvents(events, filename));

    tinyxml2::XMLDocument doc;
    ASSERT_EQ(doc.LoadFile(filename.c_str()),
              tinyxml2::XML_SUCCESS);

    auto* event = doc.RootElement()->FirstChildElement("Event");
    ASSERT_NE(event, nullptr);

    auto* cancelled =
        event->FirstChildElement("CancelledParticipants");

    ASSERT_NE(cancelled, nullptr);
    event->DeleteChild(cancelled);

    ASSERT_EQ(doc.SaveFile(filename.c_str()),
              tinyxml2::XML_SUCCESS);

    std::vector<Event> loaded;

    ASSERT_TRUE(XMLStorage::loadEvents(loaded, filename));
    ASSERT_EQ(loaded.size(), 1u);

    EXPECT_TRUE(loaded[0].getCancelledParticipants().empty());
}
TEST_F(XMLStorageTest, SaveAndLoadWaitlistCancellation) {
    std::vector<Event> events{createSampleEvent()};

    Participant first("Alice Brown", "alice", "1234");
    Participant second("John Smith", "john", "1234");

    ASSERT_TRUE(events[0].Waitlist::addParticipant(first));
    ASSERT_TRUE(events[0].addPriorityParticipant(second));

    ASSERT_TRUE(events[0].removeParticipant(first));
    ASSERT_TRUE(events[0].removeParticipant(second));

    ASSERT_TRUE(XMLStorage::saveEvents(events, filename));

    std::vector<Event> loaded;
    ASSERT_TRUE(XMLStorage::loadEvents(loaded, filename));
    ASSERT_EQ(loaded.size(), 1u);

    ASSERT_EQ(loaded[0].getCancelledParticipants().size(), 2u);

    EXPECT_EQ(
        loaded[0].getCancelledParticipants().front().getUsername(),
        "alice"
    );

    EXPECT_EQ(
        loaded[0].getCancelledParticipants().back().getUsername(),
        "john"
    );

    EXPECT_EQ(loaded[0].getSize(), 0);
}