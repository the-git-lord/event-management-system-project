#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include "event.hpp"
#include "ui.hpp"
#include "input.hpp"

int main() {
	std::vector<Event> EventsList = {};

	while (true) {
		int option = -1;
		
		std::cout << "[1] Display Events" << std::endl;
		std::cout << "[2] Create Event" << std::endl;
		std::cout << "[3] Edit Event" << std::endl;
		std::cout << "[9] Exit" << std::endl;
		std::cout << std::endl;
		std::cout << "Command: ";
		if (!(std::cin >> option)) {
    if (std::cin.eof()) {
        return 0;
    }

    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Invalid input. Please enter a number.\n";
    continue;
}

std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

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
    std::cout << "Exiting" << std::endl;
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
