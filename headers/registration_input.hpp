#ifndef REGISTRATION_INPUT_HPP
#define REGISTRATION_INPUT_HPP

#include <vector>
#include "event.hpp"

class RegistrationInput {
public:
    static void registerParticipant(
        std::vector<Event>& events, const User& user);

    static void cancelRegistration(
        std::vector<Event>& events, const User& user);

    static void displayParticipants(
        std::vector<Event>& events);
};

#endif