#include <iostream>
#include <vector>
#include <sstream>
#include <ctime>
#include <limits>
#include "event.hpp"
#include "input.hpp"
bool isValidDate(int day, int month, int year) {
    if (month < 1 || month > 12 || year < 1900) {
        return false;
    }

    int daysInMonth[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    bool leapYear = (year % 400 == 0) ||
                    (year % 4 == 0 && year % 100 != 0);

    if (month == 2 && leapYear) {
        return day >= 1 && day <= 29;
    }

    return day >= 1 && day <= daysInMonth[month - 1];
}

void EventEditInput::createEvent(std::vector<Event>& EventVector) {
    Event event;
    EventEditInput setter;

    std::cout << "\n===== Create Event =====\n";

    setter.setName(event);
    if (!std::cin) return;

    setter.setType(event);
    if (!std::cin) return;

    setter.setCapacity(event);
    if (!std::cin) return;

    if (!setter.setStartTime(event)) {
        return;
    }

    if (!setter.setEndTime(event)) {
        return;
    }

    setter.setLocation(event);
    if (!std::cin) return;

    while (true) {
        Location location = event.getLocation();

        std::tm start = *event.getStartTime();
        std::tm end = *event.getEndTime();
        std::mktime(&start);
        std::mktime(&end);

        std::cout << "\n===== Review Event =====\n";
        std::cout << "Event Name: " << event.getName() << "\n";
        std::cout << "Type: " << eventTypeToString(event.getType()) << "\n";
        std::cout << "Capacity: " << event.getCapacity() << "\n";
        std::cout << "Start Time: " << std::asctime(&start);
        std::cout << "End Time: " << std::asctime(&end);
        std::cout << "Building: " << location.building << "\n";
        std::cout << "Room: " << location.room << "\n";

        std::cout << "\n[1] Confirm and Save\n";
        std::cout << "[2] Edit Event Details\n";
        std::cout << "[0] Cancel Event Creation\n";
        std::cout << "Command: ";

        std::string choice;

        if (!std::getline(std::cin, choice)) {
            return;
        }

        if (choice == "1") {
            if (event.getName().empty() ||
                event.getCapacity() == 0 ||
                location.building.empty() ||
                location.room.empty()) {
                std::cout << "Please complete all event details.\n";
                continue;
            }

            std::time_t startSeconds = std::mktime(&start);
            std::time_t endSeconds = std::mktime(&end);

            if (startSeconds == -1 ||
                endSeconds == -1 ||
                std::difftime(endSeconds, startSeconds) <= 0) {
                std::cout << "End time must be after start time.\n";
                continue;
            }

            EventVector.push_back(event);
            std::cout << "Event created successfully!\n";
            return;
        }
        else if (choice == "2") {
            editEvent(event);
        }
        else if (choice == "0") {
            std::cout << "Event creation cancelled.\n";
            return;
        }
        else {
            std::cout << "Invalid option. Please try again.\n";
        }
    }
}

void EventEditInput::setName(Event& event) {
    std::string name;

    std::cout << "Set Name: ";
    getline(std::cin, name);
    event.setName(name);
}

void EventEditInput::setType(Event& event) {
    while (true) {
        std::cout << "Event Type:\n";
        std::cout << "[1] Workshop\n";
        std::cout << "[2] Conference\n";
        std::cout << "[3] Training\n";
        std::cout << "[4] Community\n";
        std::cout << "Choose Type: ";

        std::string choice;

        if (!std::getline(std::cin, choice)) {
            return;
        }

        if (choice == "1") {
            event.setType(EventType::WORKSHOP);
            return;
        } else if (choice == "2") {
            event.setType(EventType::CONFERENCE);
            return;
        } else if (choice == "3") {
            event.setType(EventType::TRAINING);
            return;
        } else if (choice == "4") {
            event.setType(EventType::COMMUNITY);
            return;
        }

        std::cout << "Invalid option. Please enter a number from 1 and 4.\n";
    }
}

void EventEditInput::setCapacity(Event& event) {
    while (true) {
        std::string entry;
        int capacity;
        std::string extra;

        std::cout << "Enter Capacity: ";

        if (!std::getline(std::cin, entry)) {
            return;
        }

        std::istringstream input(entry);

        if (!(input >> capacity) ||
            (input >> extra) ||
            capacity <= 0) {
            std::cout << "Invalid capacity. Please enter a positive number.\n";
            continue;
        }

        if (capacity < event.getEnrolledSize()) {
            std::cout << "Capacity cannot be less than current enrollment.\n";
            continue;
        }

        event.setCapacity(capacity);
        return;
    }
}


bool EventEditInput::setStartTime(Event& event) {
    while (true) {
        int month, day, year, hour, minute;
        char slash1, slash2, colon;
        std::string entry, extra;

        std::cout << "Enter Start Date and Time "
                  << "(MM/DD/YYYY HH:MM, 24-hour format, 0 to cancel): ";

        if (!std::getline(std::cin, entry)) {
            return false;
        }

        if (entry == "0") {
            return false;
        }

        std::istringstream input(entry);

        if (!(input >> month >> slash1 >> day >> slash2
                    >> year >> hour >> colon >> minute) ||
            (input >> extra) ||
            slash1 != '/' ||
            slash2 != '/' ||
            colon != ':' ||
            hour < 0 || hour > 23 ||
            minute < 0 || minute > 59 ||
            year > 9999 ||
            !isValidDate(day, month, year)) {

            std::cout << "Invalid date or time. Please try again.\n";
            continue;
        }

        event.setStartTime(minute, hour, day, month, year);
        return true;
    }
}





bool EventEditInput::setEndTime(Event& event) {
    while (true) {
        int month, day, year, hour, minute;
        char slash1, slash2, colon;
        std::string entry, extra;

        std::cout << "Enter End Date and Time "
                  << "(MM/DD/YYYY HH:MM, 24-hour format, 0 to cancel): ";

        if (!std::getline(std::cin, entry)) {
            return false;
        }

        if (entry == "0") {
            return false;
        }

        std::istringstream input(entry);

        if (!(input >> month >> slash1 >> day >> slash2
                    >> year >> hour >> colon >> minute) ||
            (input >> extra) ||
            slash1 != '/' ||
            slash2 != '/' ||
            colon != ':' ||
            hour < 0 || hour > 23 ||
            minute < 0 || minute > 59 ||
            year > 9999 ||
            !isValidDate(day, month, year)) {

            std::cout << "Invalid date or time. Please try again.\n";
            continue;
        }

        event.setEndTime(minute, hour, day, month, year);
        return true;
    }
}




void EventEditInput::setLocation(Event& event) {
    std::string building, room;

    std::cout << "Set Location [Building]: ";
    std::getline(std::cin, building);

    std::cout << "Set Location [Room]: ";
    std::getline(std::cin, room);
    event.setLocation(building, room);
}


Event* EventEditInput::selectEvent(
    std::vector<Event>& EventVector) {

    if (EventVector.empty()) {
        std::cout << "No events available.\n";
        return nullptr;
    }

    while (true) {
        std::cout << "\n===== Select Event =====\n";

        for (size_t i = 0; i < EventVector.size(); i++) {
            std::cout << "[" << i << "] "
                      << EventVector[i].getName() << "\n";
        }

        std::cout << "Enter event number (-1 to go back): ";

        std::string entry, extra;
        int choice;

        if (!std::getline(std::cin, entry)) {
            return nullptr;
        }

        std::istringstream input(entry);

        if (!(input >> choice) || (input >> extra)) {
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == -1) {
            return nullptr;
        }

        if (choice < 0 ||
            static_cast<size_t>(choice) >= EventVector.size()) {
            std::cout << "Invalid event number. Try again.\n";
            continue;
        }

        return &EventVector.at(choice);
    }
}

void EventEditInput::chooseEventToEdit(
    std::vector<Event>& EventVector) {

    Event* event = selectEvent(EventVector);

    if (event != nullptr) {
        editEvent(*event);
    }
}


void EventEditInput::editEvent(Event& event) {
    EventEditInput setter;

    while (true) {
        std::cout << "\n===== Edit Event =====\n";
        std::cout << "[1] Set Name\n";
        std::cout << "[2] Set Capacity\n";
        std::cout << "[3] Set Start Time\n";
        std::cout << "[4] Set End Time\n";
        std::cout << "[5] Set Location\n";
        std::cout << "[6] Set Type\n";
        std::cout << "[9] Finish and Return\n";
        std::cout << "Command: ";

        std::string entry, extra;
        int option;

        if (!std::getline(std::cin, entry)) {
            return;
        }

        std::istringstream input(entry);

        if (!(input >> option) || (input >> extra)) {
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (option) {
        case 1:
            setter.setName(event);
            break;
        case 2:
            setter.setCapacity(event);
            break;
        case 3:
            setter.setStartTime(event);
            break;
        case 4:
            setter.setEndTime(event);
            break;
        case 5:
            setter.setLocation(event);
            break;
        case 6:
            setter.setType(event);
            break;
        case 9:
            std::cout << "Finished editing event details.\n";
            return;
        default:
            std::cout << "Invalid option. Please try again.\n";
            break;
        }
    }
}
