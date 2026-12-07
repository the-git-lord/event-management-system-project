#include <iostream>
#include <ctime>
#include <vector>
#include <cmath>
#include <cstring>
#include <iomanip>
#include "event.hpp"
#include "ui.hpp"


void DisplayEvent::EventListTable(std::vector<Event> EventVector) {
    std::cout << "\n========== AVAILABLE EVENTS ==========\n";

    if (EventVector.empty()) {
        std::cout << "No events available.\n\n";
        return;
    }

    std::cout << "Total events: " << EventVector.size() << "\n";

    for (size_t i = 0; i < EventVector.size(); i++) {
        std::cout << "\nEvent #" << i + 1 << "\n";
        std::cout << "--------------------------------------\n";
        EventEntry(EventVector[i]);
    }

    std::cout << "\n======================================\n\n";
}




void DisplayEvent::EventEntry(Event event) {
    DisplayEvent retrievers;

    std::cout << "Event Name : ";
    retrievers.name(event);

    std::cout << "\nType       : ";
    std::cout << eventTypeToString(event.getType());

    std::cout << "\nLocation   : ";
    retrievers.location(event);

    std::cout << "\nStart      : ";
    retrievers.startTime(event);

    std::cout << "\nEnd        : ";
    retrievers.endTime(event);

    std::cout << "\nDuration   : ";
    retrievers.durationDays(event);

    std::cout << "\n\nCapacity   : ";
    retrievers.capacity(event);

    std::cout << "\nEnrolled   : ";
    retrievers.enrolled(event);

    std::cout << "\nAvailable  : ";
    retrievers.available(event);

    std::cout << "\nWaitlist   : ";
    retrievers.waitlist(event);

    std::cout << "\nStatus     : ";

    if (event.getEnrolledSize() < event.getCapacity()) {
        std::cout << "SEATS AVAILABLE";
    } else if (!event.isFull()) {
        std::cout << "FULL - WAITLIST AVAILABLE";
    } else {
        std::cout << "FULL - WAITLIST FULL";
    }

    std::cout << "\n";
}



void DisplayEvent::name(Event event) {
	std::cout << event.getName();
}

void DisplayEvent::capacity(Event event) {
	std::cout << event.getCapacity();
}

void DisplayEvent::enrolled(Event event) {
        std::cout << event.getEnrolledSize();
}

void DisplayEvent::available(Event event) {
        if (event.getEnrolledSize() >= event.getCapacity()) {
                std::cout << 0;
        } else {
                std::cout << event.getCapacity() -
                             event.getEnrolledSize();
        }
}

void DisplayEvent::waitlist(Event event) {
        std::cout << event.getSize();
}


void DisplayEvent::startTime(Event event) {
    std::tm time = *event.getStartTime();
    time.tm_isdst = -1;
    std::mktime(&time);

    std::cout << std::put_time(&time, "%b %d, %Y | %I:%M %p");
}



void DisplayEvent::endTime(Event event) {
    std::tm time = *event.getEndTime();
    time.tm_isdst = -1;
    std::mktime(&time);

    std::cout << std::put_time(&time, "%b %d, %Y | %I:%M %p");
}


void DisplayEvent::location(Event event) {
	Location location = event.getLocation();
	std::cout << location.building << " " << location.room;
}


void DisplayEvent::durationDays(Event event) {
    std::tm start = *event.getStartTime();
    std::tm end = *event.getEndTime();

    start.tm_isdst = -1;
    end.tm_isdst = -1;

    std::time_t startSeconds = std::mktime(&start);
    std::time_t endSeconds = std::mktime(&end);

    if (startSeconds == -1 || endSeconds == -1 ||
        endSeconds < startSeconds) {
        std::cout << "Invalid duration";
        return;
    }

    long long totalMinutes = std::llround(
        std::difftime(endSeconds, startSeconds) / 60.0
    );

    long long days = totalMinutes / 1440;
    long long hours = (totalMinutes % 1440) / 60;
    long long minutes = totalMinutes % 60;

    if (days > 0) {
        std::cout << days << (days == 1 ? " day " : " days ");
    }

    if (hours > 0) {
        std::cout << hours << (hours == 1 ? " hour " : " hours ");
    }

    if (minutes > 0 || totalMinutes == 0) {
        std::cout << minutes << (minutes == 1 ? " minute" : " minutes");
    }
}



void DisplayEvent::printTableColumnTitles() {
        std::cout << "Event Name\t";
        std::cout << "Capacity\t";
        std::cout << "Enrolled\t";
        std::cout << "Available\t";
        std::cout << "Waitlist\t";
        std::cout << "Start Time\t";
        std::cout << "End Time\t";
        std::cout << "Duration (Days)\t";
        std::cout << "Location" << std::endl;
}
