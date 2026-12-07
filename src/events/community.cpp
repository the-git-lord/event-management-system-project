#include "community.hpp"

Community::Community() {
    setType(EventType::COMMUNITY);
}

RegisterCode Community::addParticipant(User user) {
    return Event::addParticipant(user);
}
