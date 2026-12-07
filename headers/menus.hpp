#ifndef MENUS_HPP
#define MENUS_HPP

#include <vector>

#include "accounts.hpp"
#include "event.hpp"
#include "report.hpp"

class Menus {
public:
    static void printBanner();

    // Log in or create an account. Returns the logged-in user,
    // or nullptr if the person chose to exit.
    static User* welcomeScreen(AccountManager& accounts);

    // Each menu returns true when the user logs out (show the welcome screen again)
    // and false when they choose to exit the program.
    static bool participantMenu(User& user, std::vector<Event>& events,
                                ReportBoard& reports, AccountManager& accounts);
    static bool adminMenu(Administrator& admin, std::vector<Event>& events,
                          ReportBoard& reports, AccountManager& accounts);

private:
    static void reportUserMenu(User& user, ReportBoard& reports, AccountManager& accounts);
    static void handleReportsMenu(Administrator& admin, std::vector<Event>& events,
                                  ReportBoard& reports, AccountManager& accounts);
    static void banMenu(Administrator& admin, AccountManager& accounts);
    static void deleteEventMenu(Administrator& admin, std::vector<Event>& events);
};

#endif
