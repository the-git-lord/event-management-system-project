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
    const std::list<User>& getCancelledParticipants() const;

    User promoteParticipant();
    void cancelWaitlistMenu();
    void trackCancellation(const User name);
    void joinWaitlistMenu(const std::list<User>& users);
    void registerMenu(Event& event, const std::list<User>& users);
    Participant createParticipant(const std::list<User>& users);
    const std::list<User>& getPriorityParticipants() const;
    bool usernameExists(std::string username,
                        const std::list<User>& users);

    std::string generateUsername(std::string firstName,
                             std::string middleName,
                             std::string lastName,
                             const std::list<User>& users);
};