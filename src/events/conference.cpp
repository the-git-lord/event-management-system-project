#include "conference.hpp"

Conference::Conference() {
    setType(EventType::CONFERENCE);
}

RegisterCode Conference::addParticipant(User user) {
    return Event::addParticipant(user);
}
