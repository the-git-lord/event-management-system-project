#include "community.hpp"

Community::Community() {}

RegisterCode Community::addParticipant(User user) {
    return Event::addParticipant(user);
}
