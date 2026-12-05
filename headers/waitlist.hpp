#include <iostream>
#include <string>
#include <list>

#include "user.hpp"

class Event;
class Waitlist {
private:
    std::list<User> participants;
    std::list<User> priorityParticipants;
    std::list<User> cancelledParticipants;
    int waitlistCapacity;

public:
    Waitlist();

    bool addParticipant(const User name);
    bool addPriorityParticipant(const User name);
    bool removeParticipant(const User name);
    bool hasParticipants() const;
    User getNextParticipant() const;
    int getSize() const;
    bool isFull() const;
    const std::list<User>& getRegularParticipants() const;
    const std::list<User>& getPriorityParticipants() const;
    User promoteParticipant();
    void cancelWaitlistMenu();
    void trackCancellation(const User name);
    void joinWaitlistMenu();
    void registerMenu(Event& event);
};