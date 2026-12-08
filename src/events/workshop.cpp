#include "workshop.hpp"

Workshop::Workshop() {
    setType(EventType::WORKSHOP);
}

RegisterCode Workshop::addParticipant(User user) {
    return Event::addParticipant(user);
}
