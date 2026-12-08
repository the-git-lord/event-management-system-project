#include <iostream>
#include <string>
#include <vector>
#include <filesystem>

#include "event.hpp"
#include "ui.hpp"
#include "input.hpp"
#include "storage.hpp"
#include "accounts.hpp"
#include "menus.hpp"

int main() {
    std::vector<Event> EventsList = {};
    const std::string filename = "events.xml";
    const std::string usersFile = "users.txt";

    if (std::filesystem::exists(filename)) {
        if (XMLStorage::loadEvents(EventsList, filename)) {
            std::cout << "Saved events loaded successfully.\n";
        } else {
            std::cerr << "Failed to load saved events.\n";
            return 1;
        }
    }

    AccountManager accounts(usersFile);
    accounts.load();

    // First run: make sure there is an administrator to log in with
    if (!accounts.hasAdministrator()) {
        accounts.createAdministrator("Administrator", "admin", "admin123");
        accounts.save();
        std::cout << "Created default administrator (username: admin, password: admin123)\n";
    }

    ReportBoard reports;

    Menus::printBanner();

    while (true) {
        User* user = Menus::welcomeScreen(accounts);
        if (user == nullptr)
            break;

        bool loggedOut;
        if (user->getRole() == Role::ADMINISTRATOR) {
            Administrator* admin = accounts.findAdministrator(user->getUsername());
            loggedOut = Menus::adminMenu(*admin, EventsList, reports, accounts);
        } else {
            loggedOut = Menus::participantMenu(*user, EventsList, reports, accounts);
        }

        user->logout();

        if (!loggedOut)
            break;
    }

    accounts.save();

    if (!XMLStorage::saveEvents(EventsList, filename)) {
        std::cerr << "Failed to save events.\n";
        return 1;
    }

    std::cout << "Events saved successfully.\n";
    std::cout << "Exiting\n";
    return 0;
}
