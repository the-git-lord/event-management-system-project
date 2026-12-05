#include <iostream>
#include "event.hpp"

Waitlist::Waitlist() {
    waitlistCapacity = 10;
}

bool Waitlist::addParticipant(const User name) {
    if (isFull()) {
        std::cout << "The waitlist is full." << std::endl;
        return false;
    }

    participants.push_back(name);
    return true;
}

bool Waitlist::addPriorityParticipant(const User name) {
    if (isFull()) {
        std::cout << "The waitlist is full." << std::endl;
        return false;
    }

    priorityParticipants.push_back(name);
    return true;
}

bool Waitlist::removeParticipant(const User name) {
    for (std::list<User>::iterator it = priorityParticipants.begin();
         it != priorityParticipants.end(); it++) {

        if (it->getName() == name.getName()) {
            priorityParticipants.erase(it);
            return true;
        }
    }

    for (std::list<User>::iterator it = participants.begin();
         it != participants.end(); it++) {

        if (it->getName() == name.getName()) {
            participants.erase(it);
            return true;
        }
    }

    return false;
}

bool Waitlist::hasParticipants() const {
    return !priorityParticipants.empty() || !participants.empty();
}

User Waitlist::getNextParticipant() const {
    if (!priorityParticipants.empty()) {
        return priorityParticipants.front();
    }

    if (!participants.empty()) {
        return participants.front();
    }

    Participant blank = Participant(" ", " ", " ");
    return blank;
}

int Waitlist::getSize() const {
    return participants.size() + priorityParticipants.size();
}

bool Waitlist::isFull() const {
    return getSize() >= waitlistCapacity;
}

User Waitlist::promoteParticipant() {
    if (hasParticipants()) {
        User next = getNextParticipant();
        removeParticipant(next);
        return next;
    }

    Participant blank = Participant(" ", " ", " ");
    return blank;
}
void Waitlist::cancelWaitlistMenu() {
    std::string name;

    std::cout << "Enter the participant's name: ";
    std::cin >> name;

    Participant user = Participant(name, " ", " ");

    if (removeParticipant(user)) {
        trackCancellation(user);
        std::cout << name << " has cancelled." << std::endl;
    } else {
        std::cout << "Participant was not found on the waitlist."
                  << std::endl;
    }
}

void Waitlist::trackCancellation(const User name) {
    cancelledParticipants.push_back(name);
}

void Waitlist::joinWaitlistMenu() {
    std::string name;

    std::cout << "Enter your name: ";
    std::cin >> name;

    Participant user = Participant(name, " ", " ");

    if (addParticipant(user)) {
        std::cout << name << " was added to the waitlist."
                  << std::endl;
    }
}

void Waitlist::registerMenu(Event& event) {
    std::string name;

    std::cout << "Enter your name: ";
    std::cin >> name;

    Participant user = Participant(name, " ", " ");

    if (event.addParticipant(user) == RegisterCode::ADDED_TO_EVENT) {
        std::cout << name << " was registered for the event." << std::endl;
    }
}
const std::list<User>& Waitlist::getRegularParticipants() const {
    return participants;
}

const std::list<User>& Waitlist::getPriorityParticipants() const {
    return priorityParticipants;
}