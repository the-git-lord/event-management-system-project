#include "storage.hpp"
#include <tinyxml2.h>
#include <chrono>
#include <tuple>
#include <filesystem>
#include <system_error>

using tinyxml2::XMLDocument;
using tinyxml2::XMLElement;
using tinyxml2::XML_SUCCESS;

namespace {
    bool validTime(const std::tm* time) {
    if (time == nullptr) {
        return false;
    }

    if (time->tm_min < 0 || time->tm_min > 59 ||
        time->tm_hour < 0 || time->tm_hour > 23 ||
        time->tm_mday < 1 || time->tm_mday > 31 ||
        time->tm_mon < 0 || time->tm_mon > 11 ||
        time->tm_year < 0 || time->tm_year > 8099) {
        return false;
    }

    std::chrono::year_month_day date{
        std::chrono::year{time->tm_year + 1900},
        std::chrono::month{
            static_cast<unsigned int>(time->tm_mon + 1)
        },
        std::chrono::day{
            static_cast<unsigned int>(time->tm_mday)
        }
    };

    return date.ok();
}

void saveTime(XMLDocument& doc, XMLElement* event,
              const char* label, const std::tm* time) {
    XMLElement* element = doc.NewElement(label);

    element->SetAttribute("minute", time->tm_min);
    element->SetAttribute("hour", time->tm_hour);
    element->SetAttribute("day", time->tm_mday);
    element->SetAttribute("month", time->tm_mon + 1);
    element->SetAttribute("year", time->tm_year + 1900);

    event->InsertEndChild(element);
}

bool loadTime(const XMLElement* element,
              Event& event, bool isStart) {
    if (element == nullptr) {
        return false;
    }

    int minute, hour, day, month, year;

    if (element->QueryIntAttribute("minute", &minute) != XML_SUCCESS ||
        element->QueryIntAttribute("hour", &hour) != XML_SUCCESS ||
        element->QueryIntAttribute("day", &day) != XML_SUCCESS ||
        element->QueryIntAttribute("month", &month) != XML_SUCCESS ||
        element->QueryIntAttribute("year", &year) != XML_SUCCESS) {
        return false;
    }

    if (minute < 0 || minute > 59 ||
        hour < 0 || hour > 23 ||
        day < 1 || day > 31 ||
        month < 1 || month > 12 ||
        year < 1900 || year > 9999) {
        return false;
    }

    std::chrono::year_month_day date{
        std::chrono::year{year},
        std::chrono::month{static_cast<unsigned int>(month)},
        std::chrono::day{static_cast<unsigned int>(day)}
    };

    if (!date.ok()) {
        return false;
    }

    if (isStart) {
        event.setStartTime(minute, hour, day, month, year);
    } else {
        event.setEndTime(minute, hour, day, month, year);
    }

    return true;
}

auto timeKey(const std::tm* time) {
    return std::make_tuple(
        time->tm_year,
        time->tm_mon,
        time->tm_mday,
        time->tm_hour,
        time->tm_min
    );
}

}

bool XMLStorage::saveEvents(
    std::vector<Event>& events,
    const std::string& filename) {

    XMLDocument doc;
    doc.InsertEndChild(doc.NewDeclaration());

    XMLElement* root = doc.NewElement("Events");
    doc.InsertEndChild(root);

    for (Event& event : events) {
    if (event.getName().empty() ||
        event.getCapacity() == 0 ||
        !validTime(event.getStartTime()) ||
        !validTime(event.getEndTime())) {
        return false;
    }

    if (timeKey(event.getEndTime()) <=
        timeKey(event.getStartTime())) {
        return false;
    }

        XMLElement* element = doc.NewElement("Event");

        element->SetAttribute("name", event.getName().c_str());
        element->SetAttribute("capacity", event.getCapacity());

        saveTime(doc, element, "StartTime", event.getStartTime());
        saveTime(doc, element, "EndTime", event.getEndTime());

        Location location = event.getLocation();
        if (location.building.empty() ||
        location.room.empty()) {
        return false;
    }

        XMLElement* locationElement = doc.NewElement("Location");

        locationElement->SetAttribute(
            "building", location.building.c_str()
        );

        locationElement->SetAttribute(
            "room", location.room.c_str()
        );

        element->InsertEndChild(locationElement);
        root->InsertEndChild(element);
    }

    const std::string tempFile = filename + ".tmp";

if (doc.SaveFile(tempFile.c_str()) != XML_SUCCESS) {
    return false;
}

std::error_code error;
std::filesystem::rename(tempFile, filename, error);

if (error) {
    std::error_code cleanupError;
    std::filesystem::remove(tempFile, cleanupError);
    return false;
}

return true;
}

bool XMLStorage::loadEvents(
    std::vector<Event>& events,
    const std::string& filename) {

    XMLDocument doc;

    if (doc.LoadFile(filename.c_str()) != XML_SUCCESS) {
        return false;
    }

    XMLElement* root = doc.FirstChildElement("Events");

    if (root == nullptr) {
        return false;
    }

    std::vector<Event> loadedEvents;

    for (XMLElement* element = root->FirstChildElement("Event");
         element != nullptr;
         element = element->NextSiblingElement("Event")) {

        const char* name = element->Attribute("name");
        int capacity;

        if (name == nullptr || name[0] == '\0' ||
            element->QueryIntAttribute("capacity", &capacity)
                != XML_SUCCESS ||
            capacity <= 0) {
            return false;
        }

        Event event;

        event.setName(name);
        event.setCapacity(capacity);

        if (!loadTime(element->FirstChildElement("StartTime"),
                      event, true) ||
            !loadTime(element->FirstChildElement("EndTime"),
                      event, false)) {
            return false;
        }

        if (timeKey(event.getEndTime()) <=
            timeKey(event.getStartTime())) {
            return false;
        }

        XMLElement* location =
            element->FirstChildElement("Location");

        if (location == nullptr) {
            return false;
        }

        const char* building = location->Attribute("building");
        const char* room = location->Attribute("room");

        if (building == nullptr || building[0] == '\0' ||
         room == nullptr || room[0] == '\0') {
            return false;
        }

        event.setLocation(building, room);

        loadedEvents.push_back(event);
    }

    events.swap(loadedEvents);

    return true;
}
