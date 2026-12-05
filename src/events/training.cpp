#include "training.hpp"

Training::Training() {}

RegisterCode Training::addParticipant(User user) {
    return Event::addParticipant(user);
}

