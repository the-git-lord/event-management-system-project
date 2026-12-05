#ifndef STORAGE_HPP
#define STORAGE_HPP

#include <string>
#include <vector>
#include "event.hpp"

class XMLStorage {
public:
    static bool saveEvents(
        std::vector<Event>& events,
        const std::string& filename
    );

    static bool loadEvents(
        std::vector<Event>& events,
        const std::string& filename
    );
};

#endif