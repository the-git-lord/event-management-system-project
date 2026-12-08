#ifndef EVENT_TRAINING
#define EVENT_TRAINING

#include "event.hpp"

class Training : public Event {
public:
    Training();
    RegisterCode addParticipant(User user) override;
};

#endif
