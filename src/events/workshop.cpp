#include "workshop.hpp"

Workshop::Workshop() {}

RegisterCode Workshop::addParticipant(User user) {
    return Event::addParticipant(user);
}
