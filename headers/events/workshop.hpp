#ifndef EVENT_WORKSHOP
#define EVENT_WORKSHOP

#include "event.hpp"

class Workshop : public Event {
public:
    Workshop();
    RegisterCode addParticipant(User user) override;
};

#endif
