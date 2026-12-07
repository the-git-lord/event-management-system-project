#include "training.hpp"

Training::Training() {
    setType(EventType::TRAINING);
}

RegisterCode Training::addParticipant(User user) {
    return Event::addParticipant(user);
}

