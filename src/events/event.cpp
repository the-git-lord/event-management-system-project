#include <iostream>

#include "event.hpp"

std::string eventTypeToString(EventType type) {
	switch (type) {
	case EventType::WORKSHOP:
		return "WORKSHOP";
	case EventType::CONFERENCE:
		return "CONFERENCE";
	case EventType::TRAINING:
		return "TRAINING";
	case EventType::COMMUNITY:
		return "COMMUNITY";
	}

	return "WORKSHOP";
}

bool eventTypeFromString(std::string text, EventType& type) {
	if (text == "WORKSHOP") {
		type = EventType::WORKSHOP;
	} else if (text == "CONFERENCE") {
		type = EventType::CONFERENCE;
	} else if (text == "TRAINING") {
		type = EventType::TRAINING;
	} else if (text == "COMMUNITY") {
		type = EventType::COMMUNITY;
	} else {
		return false;
	}

	return true;
}

Event::Event() {
	this->type = EventType::WORKSHOP;
	this->enrolled = 0;
    this->capacity = 0;

    this->startTime = (struct tm *)malloc(sizeof(struct tm));

	if (this->startTime == NULL) {
		std::cout << "Failed to allocate memory for startTime struct" << std::endl;
	}

	this->startTime->tm_sec = 0;
	this->startTime->tm_min = 0;
	this->startTime->tm_hour = 0;
	this->startTime->tm_mday = 0;
	this->startTime->tm_mon = 0;
	this->startTime->tm_year = 0;
	this->startTime->tm_isdst = 0;
	
	this->endTime = (struct tm *)malloc(sizeof(struct tm));

	if (this->endTime == NULL) {
		std::cout << "Failed to allocate memory for endTime struct" << std::endl;
	}

	this->endTime->tm_sec = 0;
	this->endTime->tm_min = 0;
	this->endTime->tm_hour = 0;
	this->endTime->tm_mday = 0;
	this->endTime->tm_mon = 0;
	this->endTime->tm_year = 0;
	this->endTime->tm_isdst = 0;
	
	this->duration = 0.0;
}

RegisterCode Event::addParticipant(User user) {
	if (user.isBanned()) {
		return RegisterCode::REJECTED_BANNED;
	}
	if (isEnrolled(user.getUsername())) {
    return RegisterCode::REJECTED_ALREADY_ENROLLED;
	}

    if (getEnrolledSize() >= capacity) {
		// The waitlist has its own limit, so it can refuse too
		if (Waitlist::addParticipant(user))
			return RegisterCode::ADDED_TO_WAITLIST;
		
		return RegisterCode::REJECTED_NO_AVAILABLE_SPACE;
    }

	Event::participants.push_front(user);
	enrolled++;
	return RegisterCode::ADDED_TO_EVENT;
}

bool Event::removeEnrolledParticipant(std::string username) {
	if (!isEnrolled(username))
		return false;
	
	// Remember who cancelled before removing them
	for (const User& user : participants) {
		if (user.getUsername() == username) {
			trackCancellation(user);
			break;
		}
	}

	participants.remove_if([&username](const User& user) {
		return user.getUsername() == username;
	});
	enrolled--;

	// Fill the open spot from the waitlist (priority list first)
	if (hasParticipants()) {
		participants.push_front(promoteParticipant());
		enrolled++;
	}
	
	return true;
}

bool Event::isEnrolled(std::string username) const {
	for (const User& user : participants) {
		if (user.getUsername() == username) {
			return true;
		}
	}
	return false;
}

void Event::setMinute(struct tm *time, int minute) {
	if (minute >= 0 && minute <= 59)
		time->tm_min = minute;
}

void Event::setHour(struct tm *time, int hour) {
	if (hour >= 0 && hour <= 23)
		time->tm_hour = hour;
}

void Event::setDay(struct tm *time, int day) {
	if (day >= 1 && day <= 31)
		time->tm_mday = day;
}

void Event::setMonth(struct tm *time, int month) {
    if (month >= 1 && month <= 12)
        time->tm_mon = month - 1;
}

void Event::setYear(struct tm *time, int year) {
	if (year >= 1900)
		time->tm_year = year - 1900;
}

void Event::setName(std::string name) {
	this->name = name;
}

void Event::setCapacity(int capacity) {
	if (capacity > 0)
		this->capacity = capacity;
}

void Event::setStartTime(int minute, int hour, int day, int month, int year) {
	if (this->startTime == NULL) {
		std::cout << "startTime is NULL" << std::endl;
		return;
	}

	setMinute(this->startTime, minute);
	setHour(this->startTime, hour);
	setDay(this->startTime, day);
	setMonth(this->startTime, month);
	setYear(this->startTime, year);
}

void Event::setStartTime(struct tm* time) {
	if (time == NULL) {
		std::cout << "Time is NULL" << std::endl;
		return;
	}

	if (this->startTime == NULL) {
		std::cout << "startTime is NULL" << std::endl;
		return;
	}

	this->startTime = time;
}

void Event::setEndTime(int minute, int hour, int day, int month, int year) {
	if (this->endTime == NULL) {
		std::cout << "endTime is NULL" << std::endl;
		return;
	}
	
	setMinute(this->endTime, minute);
	setHour(this->endTime, hour);
	setDay(this->endTime, day);
	setMonth(this->endTime, month);
	setYear(this->endTime, year);
}

void Event::setEndTime(struct tm* time) {
	if (time == NULL) {
		std::cout << "Time is NULL" << std::endl;
		return;
	}

	if (this->endTime == NULL) {
		std::cout << "endTime is NULL" << std::endl;
		return;
	}

	this->endTime = time;
}
	
void Event::setLocation(std::string building, std::string room) {
	this->location.building = building;
	this->location.room = room;
}

void Event::setLocation(Location location) {
	this->location = location;
}

std::forward_list<User> Event::getParticipants() const {
    return Event::participants;
}

unsigned int Event::getEnrolledSize() {
	return enrolled;
}

std::string Event::getName() { return this->name; }
EventType Event::getType() const { return this->type; }

void Event::setType(EventType type) { 
	this->type = type; 
}
unsigned int Event::getCapacity() { return this->capacity; }
struct tm* Event::getStartTime() { return this->startTime; }
struct tm* Event::getEndTime() { return this->endTime; }
Location Event::getLocation() { return this->location; }

double Event::getDurationDays() {
	if (endTime->tm_min + endTime->tm_hour + endTime->tm_mday + endTime->tm_mon + endTime->tm_year == 0) {
		return 0;
	}

	double seconds = difftime(mktime(getEndTime()), mktime(getStartTime()));
	this->duration = seconds / 60.0 / 60.0 / 24.0;

	return this->duration;
}

int Event::getRemainingCapacity() { return capacity - enrolled; }
