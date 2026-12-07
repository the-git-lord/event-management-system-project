#include <iostream>
#include "event.hpp"

Waitlist::Waitlist() {
    waitlistCapacity = 10;
}

bool Waitlist::addParticipant(const User name) {
    if (isFull()) {
        std::cout << "The waitlist is full.\n";
        return false;
    }
    participants.push_back(name);
    return true;
}

bool Waitlist::addPriorityParticipant(const User name) {
    if (isFull()) {
        std::cout << "The waitlist is full.\n";
        return false;
    }
    priorityParticipants.push_back(name);
    return true;
}

bool Waitlist::removeParticipant(const User name) {
    for (std::list<User>::iterator it = priorityParticipants.begin();
         it != priorityParticipants.end(); it++) {
        if (it->getUsername() == name.getUsername()) {
            priorityParticipants.erase(it);
            return true;
        }
    }
    for (std::list<User>::iterator it = participants.begin();
         it != participants.end(); it++) {
        if (it->getUsername() == name.getUsername()) {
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
    if (!priorityParticipants.empty())
        return priorityParticipants.front();
    if (!participants.empty())
        return participants.front();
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
    if (!priorityParticipants.empty())
        priorityParticipants.pop_front();
    else if (!participants.empty())
        participants.pop_front();
    return next;
}

void Waitlist::cancelWaitlistMenu() {
    std::string username;
    std::cout << "Enter username: ";
    std::cin >> username;

    for (const User& user : priorityParticipants) {
        if (user.getUsername() == username) {
            trackCancellation(user);
            removeParticipant(user);
            std::cout << "Participant cancelled.\n";
            return;
        }
    }
    for (const User& user : participants) {
        if (user.getUsername() == username) {
            trackCancellation(user);
            removeParticipant(user);
            std::cout << "Participant cancelled.\n";
            return;
        }
    }
    std::cout << "Participant not found.\n";
}

void Waitlist::trackCancellation(const User name) {
    cancelledParticipants.push_back(name);
}

void Waitlist::joinWaitlistMenu(const std::list<User>& users) {
    Participant user = createParticipant(users);
    if (addParticipant(user))
        std::cout << "Added to the waitlist.\n" << user.getUsername() << "\n";
}

void Waitlist::registerMenu(Event& event, const std::list<User>& users) {
    Participant user = createParticipant(users);
    RegisterCode result = event.addParticipant(user);

    if (result == RegisterCode::ADDED_TO_EVENT)
        std::cout << "Registered for the event.\n";
    else if (result == RegisterCode::ADDED_TO_WAITLIST)
        std::cout << "Added to the waitlist.\n";
    else if (result == RegisterCode::REJECTED_NO_AVAILABLE_SPACE)
        std::cout << "Event and waitlist are full.\n";
    else if (result == RegisterCode::REJECTED_BANNED)
        std::cout << "Participant is banned.\n";
    else if (result == RegisterCode::REJECTED_ALREADY_ENROLLED)
        std::cout << "Participant is already enrolled.\n";

    if (result == RegisterCode::ADDED_TO_EVENT ||
        result == RegisterCode::ADDED_TO_WAITLIST)
        std::cout << "Username: " << user.getUsername() << "\n";
}

const std::list<User>& Waitlist::getRegularParticipants() const {
    return participants;
}

const std::list<User>& Waitlist::getPriorityParticipants() const {
    return priorityParticipants;
}

const std::list<User>& Waitlist::getCancelledParticipants() const {
    return cancelledParticipants;
}

bool Waitlist::usernameExists(std::string username, const std::list<User>& users) {
    for (const User& user : users)
        if (user.getUsername() == username)
            return true;
    return false;
}

std::string Waitlist::generateUsername(
    std::string firstName, std::string middleName,
    std::string lastName, const std::list<User>& users) {

    std::string username = firstName + lastName;
    if (!usernameExists(username, users))
        return username;

    std::string base = firstName + middleName + lastName;
    username = base;
    int number = 2;

    while (usernameExists(username, users)) {
        username = base + std::to_string(number);
        number++;
    }
    return username;
}

Participant Waitlist::createParticipant(const std::list<User>& users) {
    std::string first, middle, last, password;
    std::cout << "Enter first name: ";
    std::cin >> first;
    std::cout << "Enter middle name (- for none): ";
    std::cin >> middle;
    std::cout << "Enter last name: ";
    std::cin >> last;
    std::cout << "Enter password: ";
    std::cin >> password;

    if (middle == "-")
        middle = "";

    return Participant(first + " " + last,
                       generateUsername(first, middle, last, users),
                       password);
}

void Waitlist::viewRegisteredEvents(std::vector<Event>& events, std::string username) {
    bool found = false;
    std::cout << "Your Registered Events:\n";

    for (Event& event : events) {
        if (event.isEnrolled(username)) {
            std::cout << event.getName() << "\n";
            found = true;
        }
    }
    if (!found)
        std::cout << "No registered events.\n";
}

int Waitlist::getWaitlistPosition(std::string username) const {
    int position = 1;
    for (const User& user : priorityParticipants) {
        if (user.getUsername() == username)
            return position;
        position++;
    }
    for (const User& user : participants) {
        if (user.getUsername() == username)
            return position;
        position++;
    }
    return 0;
}

void Waitlist::viewWaitlistPosition(std::vector<Event>& events, std::string username) {
    bool found = false;
    for (Event& event : events) {
        int position = event.getWaitlistPosition(username);
        if (position > 0) {
            std::cout << "Event: " << event.getName()
                      << "\nWaitlist Position: " << position << "\n";
            found = true;
        }
    }
    if (!found)
        std::cout << "You are not on any waitlist.\n";
}

void Waitlist::viewCancellationHistory(std::vector<Event>& events, std::string username) {
    bool found = false;
    std::cout << "Your Cancellation History:\n";

    for (Event& event : events) {
        for (const User& user : event.getCancelledParticipants()) {
            if (user.getUsername() == username) {
                std::cout << event.getName() << "\n";
                found = true;
            }
        }
    }
    if (!found)
        std::cout << "No cancellation history.\n";
}