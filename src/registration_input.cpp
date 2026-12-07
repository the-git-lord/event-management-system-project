#include "registration_input.hpp"
#include "input.hpp"
#include <iostream>

void RegistrationInput::registerParticipant(
    std::vector<Event>& events, const User& user) {

    if (!user.isLoggedIn()) {
        std::cout << "Please log in first.\n";
        return;
    }

    if (user.getRole() != Role::PARTICIPANT) {
        std::cout << "Only participants can register.\n";
        return;
    }

    if (user.isBanned()) {
        std::cout << "Your account is banned.\n";
        return;
    }

    Event* event = EventEditInput::selectEvent(events);

    if (event == nullptr) {
        return;
    }

    for (const User& waiting : event->getRegularParticipants()) {
        if (waiting.getUsername() == user.getUsername()) {
            std::cout << "You are already on the waitlist.\n";
            return;
        }
    }

    for (const User& waiting : event->getPriorityParticipants()) {
        if (waiting.getUsername() == user.getUsername()) {
            std::cout << "You are already on the priority waitlist.\n";
            return;
        }
    }

    RegisterCode result = event->addParticipant(user);

    switch (result) {
        case RegisterCode::ADDED_TO_EVENT:
            std::cout << "Registration successful!\n";
            break;

        case RegisterCode::ADDED_TO_WAITLIST:
            std::cout << "Event is full. Added to waitlist.\n";
            break;

        case RegisterCode::REJECTED_NO_AVAILABLE_SPACE:
            std::cout << "Event and waitlist are full.\n";
            break;

        case RegisterCode::REJECTED_BANNED:
            std::cout << "Registration rejected. Account banned.\n";
            break;

        case RegisterCode::REJECTED_ALREADY_ENROLLED:
            std::cout << "You are already registered.\n";
            break;
    }
}
void RegistrationInput::cancelRegistration(
    std::vector<Event>& events, const User& user) {

    if (!user.isLoggedIn()) {
        std::cout << "Please log in first.\n";
        return;
    }

    if (user.getRole() != Role::PARTICIPANT) {
        std::cout << "Only participants can cancel registrations.\n";
        return;
    }

    Event* event = EventEditInput::selectEvent(events);

    if (event == nullptr) {
        return;
    }

    if (event->removeEnrolledParticipant(user.getUsername())) {
        std::cout << "Registration cancelled successfully.\n";
        return;
    }

    if (event->removeParticipant(user)) {
        std::cout << "Removed from the waitlist successfully.\n";
        return;
    }

    std::cout << "You are not registered or waitlisted for this event.\n";
}
void RegistrationInput::displayParticipants(
    std::vector<Event>& events) {

    Event* event = EventEditInput::selectEvent(events);

    if (event == nullptr) {
        return;
    }

    std::cout << "\n===== Participant Details =====\n";
    std::cout << "Event: " << event->getName() << "\n";
    std::cout << "Capacity: " << event->getCapacity() << "\n";
    std::cout << "Enrolled: " << event->getEnrolledSize() << "\n";
    std::cout << "Available: " << event->getRemainingCapacity() << "\n";

    std::cout << "\n--- Registered Participants ---\n";

    if (event->getParticipants().empty()) {
        std::cout << "No registered participants.\n";
    }

    for (const User& user : event->getParticipants()) {
        std::cout << "- " << user.getName() << "\n";
    }

    std::cout << "\n--- Priority Waitlist ---\n";

    if (event->getPriorityParticipants().empty()) {
        std::cout << "No priority participants.\n";
    }

    for (const User& user : event->getPriorityParticipants()) {
        std::cout << "- " << user.getName() << "\n";
    }

    std::cout << "\n--- Regular Waitlist ---\n";

    if (event->getRegularParticipants().empty()) {
        std::cout << "No waiting participants.\n";
    }

    for (const User& user : event->getRegularParticipants()) {
        std::cout << "- " << user.getName() << "\n";
    }

    std::cout << "\nTotal waiting: " << event->getSize() << "\n";
}