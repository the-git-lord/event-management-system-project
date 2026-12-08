#include "storage.hpp"
#include <tinyxml2.h>
#include <chrono>
#include <tuple>
#include <filesystem>
#include <system_error>
#include <optional>
#include <set>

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

    if (month < 1 || month > 12 ||
        year < 1900 || year > 9999) {
        return false;
    }

    std::tm time{};

    time.tm_min = minute;
    time.tm_hour = hour;
    time.tm_mday = day;
    time.tm_mon = month - 1;
    time.tm_year = year - 1900;

    if (!validTime(&time)) {
        return false;
    }

    if (isStart) {
        event.setStartTime(minute, hour, day, month, year);
    } else {
        event.setEndTime(minute, hour, day, month, year);
    }

    return true;
}

void saveParticipant(XMLDocument& doc,
                     XMLElement* parent,
                     const User& user) {

    XMLElement* element = doc.NewElement("Participant");

    element->SetAttribute("name",
                          user.getName().c_str());

    element->SetAttribute("username",
                          user.getUsername().c_str());

    element->SetAttribute("salt",
                          user.getPasswordSalt().c_str());

    element->SetAttribute("hash",
                          user.getPasswordHash().c_str());

    element->SetAttribute("role",
                          static_cast<int>(user.getRole()));

    element->SetAttribute("warnings",
                          user.getWarningCount());

    element->SetAttribute("banned",
                          user.isBanned());

    parent->InsertEndChild(element);
}

std::optional<User> loadParticipant(
    const XMLElement* element) {

    const char* name = element->Attribute("name");
    const char* username = element->Attribute("username");
    const char* salt = element->Attribute("salt");
    const char* hash = element->Attribute("hash");

    int role;
    int warnings;
    bool banned;

    if (name == nullptr || name[0] == '\0' ||
        username == nullptr || username[0] == '\0' ||
        salt == nullptr || hash == nullptr) {
        return std::nullopt;
    }

    if (element->QueryIntAttribute("role", &role) != XML_SUCCESS ||
        element->QueryIntAttribute("warnings", &warnings) != XML_SUCCESS ||
        element->QueryBoolAttribute("banned", &banned) != XML_SUCCESS) {
        return std::nullopt;
    }

    if (role != static_cast<int>(Role::PARTICIPANT) ||
        warnings < 0) {
        return std::nullopt;
    }

    std::string saltValue = salt;
    std::string hashValue = hash;

    if (saltValue.size() != 32 ||
        hashValue.size() != 64 ||
        saltValue.find_first_not_of("0123456789abcdef") != std::string::npos ||
        hashValue.find_first_not_of("0123456789abcdef") != std::string::npos ||
        std::string(username).find_first_of(" \t\r\n") != std::string::npos) {
        return std::nullopt;
    }

    return User::restoreUser(
        name, username, salt, hash,
        static_cast<Role>(role),
        warnings, banned
    );
}

bool validParticipant(const User& user) {
    if (user.getName().empty() ||
        user.getUsername().empty() ||
        user.getRole() != Role::PARTICIPANT ||
        user.getWarningCount() < 0) {
        return false;
    }

    if (user.getUsername().find_first_of(" \t\r\n")
        != std::string::npos) {
        return false;
    }

    std::string salt = user.getPasswordSalt();
    std::string hash = user.getPasswordHash();

    if (salt.size() != 32 ||
        hash.size() != 64 ||
        salt.find_first_not_of("0123456789abcdef")
            != std::string::npos ||
        hash.find_first_not_of("0123456789abcdef")
            != std::string::npos) {
        return false;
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
        element->SetAttribute("type",
            eventTypeToString(event.getType()).c_str());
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


        std::set<std::string> usernames;

        if (event.getEnrolledSize() > event.getCapacity()) {
            return false;
        }

        XMLElement* registered = doc.NewElement("RegisteredParticipants");

        for (const User& user : event.getParticipants()) {
            if (!validParticipant(user) ||
                user.isBanned() ||
                !usernames.insert(user.getUsername()).second) {
                return false;
            }

            saveParticipant(doc, registered, user);
        }

        element->InsertEndChild(registered);

        XMLElement* regular = doc.NewElement("RegularWaitlist");

        for (const User& user : event.getRegularParticipants()) {
            if (!validParticipant(user) ||
                !usernames.insert(user.getUsername()).second) {
                return false;
            }

            saveParticipant(doc, regular, user);
        }

        element->InsertEndChild(regular);

        XMLElement* priority = doc.NewElement("PriorityWaitlist");

        for (const User& user : event.getPriorityParticipants()) {
            if (!validParticipant(user) ||
                !usernames.insert(user.getUsername()).second) {
                return false;
            }

            saveParticipant(doc, priority, user);
        }

        element->InsertEndChild(priority);

        XMLElement* cancelled = doc.NewElement("CancelledParticipants");

        for (const User& user : event.getCancelledParticipants()) {
            if (!validParticipant(user)) {
                return false;
            }

            saveParticipant(doc, cancelled, user);
        }

        element->InsertEndChild(cancelled);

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
        EventType type = EventType::WORKSHOP;
        const char* typeText = element->Attribute("type");

        if (typeText != nullptr) {
            eventTypeFromString(typeText, type);
        }

        event.setType(type);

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

std::set<std::string> usernames;

bool hasRegistered =
    element->FirstChildElement("RegisteredParticipants") != nullptr;

bool hasRegular =
    element->FirstChildElement("RegularWaitlist") != nullptr;

bool hasPriority =
    element->FirstChildElement("PriorityWaitlist") != nullptr;

if (hasRegistered || hasRegular || hasPriority) {
    if (!hasRegistered || !hasRegular || !hasPriority) {
        return false;
    }
}

const char* sections[] = {
    "RegisteredParticipants",
    "RegularWaitlist",
    "PriorityWaitlist",
    "CancelledParticipants"
};

for (const char* section : sections) {
    XMLElement* list = element->FirstChildElement(section);

    if (list == nullptr) {
        continue;
    }

    if (list->NextSiblingElement(section) != nullptr) {
        return false;
    }

    for (XMLElement* entry = list->FirstChildElement();
         entry != nullptr;
         entry = entry->NextSiblingElement()) {

        if (std::string(entry->Name()) != "Participant") {
            return false;
        }
    }
}

XMLElement* registered =
    element->FirstChildElement("RegisteredParticipants");

if (registered != nullptr) {
    std::vector<User> users;

    for (XMLElement* entry =
             registered->FirstChildElement("Participant");
         entry != nullptr;
         entry = entry->NextSiblingElement("Participant")) {

        auto user = loadParticipant(entry);

        if (!user.has_value() ||
            !usernames.insert(user->getUsername()).second) {
            return false;
        }

        users.push_back(*user);
    }

    if (users.size() > event.getCapacity()) {
        return false;
    }

    for (auto it = users.rbegin(); it != users.rend(); ++it) {
        if (event.addParticipant(*it) !=
            RegisterCode::ADDED_TO_EVENT) {
            return false;
        }
    }
}




XMLElement* regular =
    element->FirstChildElement("RegularWaitlist");

if (regular != nullptr) {
    for (XMLElement* entry =
             regular->FirstChildElement("Participant");
         entry != nullptr;
         entry = entry->NextSiblingElement("Participant")) {

        auto user = loadParticipant(entry);

        if (!user.has_value() ||
            !usernames.insert(user->getUsername()).second) {
            return false;
        }

        if (!event.Waitlist::addParticipant(*user)) {
            return false;
        }
    }
}

XMLElement* priority =
    element->FirstChildElement("PriorityWaitlist");

if (priority != nullptr) {
    for (XMLElement* entry =
             priority->FirstChildElement("Participant");
         entry != nullptr;
         entry = entry->NextSiblingElement("Participant")) {

        auto user = loadParticipant(entry);

        if (!user.has_value() ||
            !usernames.insert(user->getUsername()).second) {
            return false;
        }

        if (!event.addPriorityParticipant(*user)) {
            return false;
        }
    }
}
XMLElement* cancelled =
    element->FirstChildElement("CancelledParticipants");

if (cancelled != nullptr) {
    for (XMLElement* entry =
             cancelled->FirstChildElement("Participant");
         entry != nullptr;
         entry = entry->NextSiblingElement("Participant")) {

        auto user = loadParticipant(entry);

        if (!user.has_value()) {
            return false;
        }

        event.trackCancellation(*user);
    }
}
            loadedEvents.push_back(event);
    }

    events.swap(loadedEvents);

    return true;
}
