#include "conference.hpp"

Conference::Conference() {}

RegisterCode Conference::addParticipant(User user) {
    return Event::addParticipant(user);
}
