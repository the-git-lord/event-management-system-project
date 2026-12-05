#include <gtest/gtest.h>
#include <cstdio>
#include <fstream>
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