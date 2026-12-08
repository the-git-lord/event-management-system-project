#ifndef EVENT_CONFERENCE
#define EVENT_CONFERENCE

#include "event.hpp"

class Conference : public Event {
public:
    Conference();
    RegisterCode addParticipant(User user) override;
};

#endif

