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

    bool nameSet = false;
    bool capacitySet = false;
    bool startSet = false;
    bool endSet = false;
    bool locationSet = false;

    while (true) {
        std::cout << "\n===== Create Event =====\n";
        std::cout << "[1] Set Event Name\n";
        std::cout << "[2] Set Capacity\n";
        std::cout << "[3] Set Start Time\n";
        std::cout << "[4] Set End Time\n";
        std::cout << "[5] Set Location\n";
        std::cout << "[6] Save Event\n";
        std::cout << "[0] Cancel and Return\n";
        std::cout << "Command: ";

        std::string choice;
        if (!std::getline(std::cin, choice)) {
            return;
        }

        if (choice == "1") {
            setter.setName(event);
            nameSet = true;
        }
        else if (choice == "2") {
            setter.setCapacity(event);
            capacitySet = true;
        }
           else if (choice == "3") {
        if (setter.setStartTime(event)) {
        startSet = true;
                }
        }
        else if (choice == "4") {
        if (setter.setEndTime(event)) {
        endSet = true;
            }
        }
        else if (choice == "5") {
            setter.setLocation(event);
            locationSet = true;
        }
        else if (choice == "6") {
    if (!nameSet || !capacitySet || !startSet ||
        !endSet || !locationSet) {
        std::cout << "Please complete all event details first.\n";
        continue;
    }

    std::tm start = *event.getStartTime();
    std::tm end = *event.getEndTime();

    std::time_t startSeconds = std::mktime(&start);
    std::time_t endSeconds = std::mktime(&end);

    if (startSeconds == -1 || endSeconds == -1 ||
        std::difftime(endSeconds, startSeconds) <= 0) {
        std::cout << "End time must be after start time.\n";
        continue;
    }

    EventVector.push_back(event);
    std::cout << "Event created successfully!\n";
    return;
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

void EventEditInput::setCapacity(Event& event) {
    while (true) {
        std::string entry;
        int capacity;
        std::string extra;

        std::cout << "Set Capacity: ";
        if (!std::getline(std::cin, entry)) {
    return;
}

        std::istringstream input(entry);

        if (!(input >> capacity) || (input >> extra) || capacity <= 0) {
            std::cout << "Invalid capacity. Please enter a positive number.\n";
            continue;
        }

        std::string answer;

        std::cout << "You entered " << capacity
                  << " participants. Is this correct? (y/n): ";

        if (!std::getline(std::cin, answer)) {
    return;
}

        if (answer == "y" || answer == "Y") {
            event.setCapacity(capacity);
            return;
        }

        std::cout << "Okay, let's enter the capacity again.\n";
    }
}
bool EventEditInput::setStartTime(Event& event) {
    while (true) {
        int minute, hour, day, month, year;
        std::string entry, extra;

        std::cout << "Set Start Time [minute hour day month year] (0 to go back): ";

        if (!std::getline(std::cin, entry)) {
            return false;
        }

        if (entry == "0") {
            std::cout << "Returning to the previous menu.\n";
            return false;
        }

        std::istringstream input(entry);

        if (!(input >> minute >> hour >> day >> month >> year)
            || (input >> extra)
            || minute < 0 || minute > 59
            || hour < 0 || hour > 23
            || !isValidDate(day, month, year)) {

            std::cout << "Invalid date or time. Please try again.\n";
            continue;
        }

        event.setStartTime(minute, hour, day, month, year);
        return true;
    }
}


bool EventEditInput::setEndTime(Event& event) {
    while (true) {
        int minute, hour, day, month, year;
        std::string entry, extra;

        std::cout << "Set End Time [minute hour day month year] (0 to go back): ";

        if (!std::getline(std::cin, entry)) {
            return false;
        }

        if (entry == "0") {
            std::cout << "Returning to the previous menu.\n";
            return false;
        }

        std::istringstream input(entry);

        if (!(input >> minute >> hour >> day >> month >> year)
            || (input >> extra)
            || minute < 0 || minute > 59
            || hour < 0 || hour > 23
            || !isValidDate(day, month, year)) {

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
        case 9:
            std::cout << "Returning to main menu.\n";
            return;
        default:
            std::cout << "Invalid option. Please try again.\n";
            break;
        }
    }
}
