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

        if (it->getUsername() == name.getUsername()) {
            trackCancellation(*it);
            priorityParticipants.erase(it);
            return true;
        }
    }

    for (std::list<User>::iterator it = participants.begin();
         it != participants.end(); it++) {

        if (it->getUsername() == name.getUsername()) {
            trackCancellation(*it);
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

const std::list<User>& Waitlist::getCancelledParticipants() const {
    return cancelledParticipants;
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

    RegisterCode result = event.addParticipant(user);

    if (result == RegisterCode::ADDED_TO_EVENT) {
        std::cout << "Registered for the event." << std::endl;
    }
    else if (result == RegisterCode::ADDED_TO_WAITLIST) {
        std::cout << "Added to the waitlist." << std::endl;
    }
    else if (result == RegisterCode::REJECTED_NO_AVAILABLE_SPACE) {
        std::cout << "Event and waitlist are full." << std::endl;
    }
    else if (result == RegisterCode::REJECTED_BANNED) {
        std::cout << "Participant is banned." << std::endl;
    }
    else if (result == RegisterCode::REJECTED_ALREADY_ENROLLED) {
        std::cout << "Participant is already enrolled." << std::endl;
    }

    if (result == RegisterCode::ADDED_TO_EVENT ||
        result == RegisterCode::ADDED_TO_WAITLIST) {
        std::cout << "Username: " << user.getUsername() << std::endl;
    }
}

const std::list<User>& Waitlist::getRegularParticipants() const {
    return participants;
}

const std::list<User>& Waitlist::getPriorityParticipants() const {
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

    if (!usernameExists(username, users)) {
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

    std::string first, middle, last, password;

    std::cout << "Enter first name: ";
    std::cin >> first;

    std::cout << "Enter middle name (- for none): ";
    std::cin >> middle;

    std::cout << "Enter last name: ";
    std::cin >> last;

    std::cout << "Enter password: ";
    std::cin >> password;

    if (middle == "-") {
        middle = "";
    }

    return Participant(first + " " + last,
                       generateUsername(first, middle, last, users),
                       password);
}