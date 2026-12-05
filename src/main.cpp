#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <limits>

#include "event.hpp"
#include "ui.hpp"
#include "input.hpp"
#include "storage.hpp"

int main() {
    std::vector<Event> EventsList = {};
    const std::string filename = "events.xml";

    if (std::filesystem::exists(filename)) {
        if (XMLStorage::loadEvents(EventsList, filename)) {
            std::cout << "Saved events loaded successfully.\n";
        } else {
            std::cerr << "Failed to load saved events.\n";
            return 1;
        }
    }

    while (true) {
        int option = -1;

        std::cout << "[1] Display Events\n";
        std::cout << "[2] Create Event\n";
        std::cout << "[3] Edit Event\n";
        std::cout << "[9] Exit\n";
        std::cout << "\nCommand: ";

        if (!(std::cin >> option)) {
            if (std::cin.eof()) {
                std::cerr << "Input closed. Unsaved changes may be lost.\n";
                return 0;
            }

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        switch (option) {
            case 1: {
                DisplayEvent::EventListTable(EventsList);
                break;
            }

            case 2: {
                EventEditInput::createEvent(EventsList);
                break;
            }

            case 3: {
                EventEditInput::chooseEventToEdit(EventsList);
                break;
            }

            case 9: {
                if (!XMLStorage::saveEvents(EventsList, filename)) {
                    std::cerr << "Failed to save events.\n";
                    break;
                }

                std::cout << "Events saved successfully.\n";
                std::cout << "Exiting\n";
                return 0;
            }

            default: {
                std::cout << "Invalid option. Please try again.\n";
                break;
            }
        }
    }

    return 0;
}
