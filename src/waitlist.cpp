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
    return getSize() > 0;
}

User Waitlist::getNextParticipant() const {
    if (!priorityParticipants.empty()) {
        return priorityParticipants.front();
    }

    if (!participants.empty()) {
        return participants.front();
    }

    return Participant(" ", " ", " ");
}

int Waitlist::getSize() const {
    return participants.size() + priorityParticipants.size();
}

bool Waitlist::isFull() const {
    return getSize() >= waitlistCapacity;
}

User Waitlist::promoteParticipant() {
    User next = getNextParticipant();

    if (!priorityParticipants.empty()) {
        priorityParticipants.pop_front();
    } else if (!participants.empty()) {
        participants.pop_front();
    }

    return next;
}

void Waitlist::cancelWaitlistMenu() {
    std::string username;

    std::cout << "Enter username: ";
    std::cin >> username;

    for (std::list<User>::iterator it = priorityParticipants.begin();
         it != priorityParticipants.end(); it++) {
        if (it->getUsername() == username) {
            trackCancellation(*it);
            priorityParticipants.erase(it);
            std::cout << "Participant cancelled." << std::endl;
            return;
        }
    }

    for (std::list<User>::iterator it = participants.begin();
         it != participants.end(); it++) {
        if (it->getUsername() == username) {
            trackCancellation(*it);
            participants.erase(it);
            std::cout << "Participant cancelled." << std::endl;
            return;
        }
    }

    std::cout << "Participant not found." << std::endl;
}

void Waitlist::trackCancellation(const User name) {
    cancelledParticipants.push_back(name);
}

void Waitlist::joinWaitlistMenu(const std::list<User>& users) {
    Participant user = createParticipant(users);

    if (addParticipant(user)) {
        std::cout << "Added to the waitlist." << std::endl;
        std::cout << user.getUsername() << std::endl;
    }
}

void Waitlist::registerMenu(Event& event,
                            const std::list<User>& users) {
    Participant user = createParticipant(users);

    if (event.registerParticipant(user) == 0) {
        std::cout << "Registered for the event." << std::endl;
        std::cout << user.getUsername() << std::endl;
    }
}

std::list<User> Waitlist::getRegularParticipants() const {
    return participants;
}

std::list<User> Waitlist::getPriorityParticipants() const {
    return priorityParticipants;
}
bool Waitlist::usernameExists(std::string username,
                              const std::list<User>& users) {
    for (User user : users) {
        if (user.getUsername() == username) {
            return true;
        }
    }

    return false;
}
std::string Waitlist::generateUsername(
    std::string firstName,
    std::string middleName,
    std::string lastName,
    const std::list<User>& users) {

    std::string username = firstName + lastName;

    if (usernameExists(username, users)) {
        return username;
    }

    std::string base = firstName + middleName + lastName;
    username = base;
    int number = 2;

    while (usernameExists(username, users)) {
        username = base + std::to_string(number);
        number++;
    }

    return username;
}
Participant Waitlist::createParticipant(
    const std::list<User>& users) {

    std::string first, middle, last;

    std::cout << "Enter first name: ";
    std::cin >> first;

    std::cout << "Enter middle name (- for none): ";
    std::cin >> middle;

    std::cout << "Enter last name: ";
    std::cin >> last;

    if (middle == "-") {
        middle = "";
    }
    return Participant(first + " " + last,
                       generateUsername(first, middle, last, users),
                       " ");
}