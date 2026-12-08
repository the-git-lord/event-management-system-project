#include <iostream>
#include <string>

#include "menus.hpp"
#include "input.hpp"
#include "registration_input.hpp"
#include "ui.hpp"

namespace {

// Reads one line. Returns false if input was closed (Ctrl+D or end of a piped file).
bool readLine(const std::string& prompt, std::string& line) {
    std::cout << prompt;
    return static_cast<bool>(std::getline(std::cin, line));
}

}

void Menus::printBanner() {
    std::cout << "\n";
    std::cout << "==============================================\n";
    std::cout << "                                              \n";
    std::cout << "        EVENT  MANAGEMENT  SYSTEM             \n";
    std::cout << "     Registration  &  Capacity  Manager       \n";
    std::cout << "                                              \n";
    std::cout << "==============================================\n";
}

// ---------- Welcome screen ----------

User* Menus::welcomeScreen(AccountManager& accounts) {
    while (true) {
        std::cout << "\n===== Welcome =====\n";
        std::cout << "[1] Log In\n";
        std::cout << "[2] Create Participant Account\n";
        std::cout << "[9] Exit\n";

        std::string choice;
        if (!readLine("Command: ", choice) || choice == "9")
            return nullptr;

        if (choice == "1") {
            std::string username, password;
            if (!readLine("Username: ", username) || !readLine("Password: ", password))
                return nullptr;

            User* user = accounts.login(username, password);
            if (user == nullptr) {
                std::cout << "Incorrect username or password.\n";
                continue;
            }

            std::cout << "Welcome, " << user->getName() << "!\n";
            if (user->isBanned())
                std::cout << "Note: your account is banned from registering for events.\n";
            return user;
        }

        if (choice == "2") {
            std::string name, username, password;
            if (!readLine("Full Name: ", name) ||
                !readLine("Username (no spaces): ", username) ||
                !readLine("Password: ", password))
                return nullptr;

            if (accounts.usernameTaken(username)) {
                std::cout << "That username is already taken.\n";
            } else if (accounts.createParticipant(name, username, password)) {
                accounts.save();
                std::cout << "Account created. You can now log in.\n";
            } else {
                std::cout << "Please enter a name, a username without spaces, and a password.\n";
            }
            continue;
        }

        std::cout << "Invalid option. Please try again.\n";
    }
}

// ---------- Participant ----------

bool Menus::participantMenu(User& user, std::vector<Event>& events,
                            ReportBoard& reports, AccountManager& accounts) {
    while (true) {
        std::cout << "\n===== Participant Menu (" << user.getUsername() << ") =====\n";
        std::cout << "[1] Display Events\n";
        std::cout << "[2] Register for Event\n";
        std::cout << "[3] Cancel Registration\n";
        std::cout << "[4] Report a User\n";
        std::cout << "[5] My Registered Events\n";
        std::cout << "[6] My Waitlist Position\n";
        std::cout << "[7] My Cancellation History\n";
        std::cout << "[8] Log Out\n";
        std::cout << "[9] Exit\n";

        std::string choice;
        if (!readLine("Command: ", choice) || choice == "9")
            return false;

        if (choice == "1") {
            DisplayEvent::EventListTable(events);
        } else if (choice == "2") {
            RegistrationInput::registerParticipant(events, user);
        } else if (choice == "3") {
            RegistrationInput::cancelRegistration(events, user);
        } else if (choice == "4") {
            reportUserMenu(user, reports, accounts);
        } else if (choice == "5") {
             Waitlist waitlist;
                waitlist.viewRegisteredEvents(events, user.getUsername());
        } else if (choice == "6") {
             Waitlist waitlist;
                waitlist.viewWaitlistPosition(events, user.getUsername());
        } else if (choice == "7") {
            Waitlist waitlist;
                waitlist.viewCancellationHistory(events, user.getUsername());
        } else if (choice == "8") {
            std::cout << "Logged out.\n";
            return true;
        } else {
            std::cout << "Invalid option. Please try again.\n";
        }
    }
}

void Menus::reportUserMenu(User& user, ReportBoard& reports, AccountManager& accounts) {
    std::string username;
    if (!readLine("Username of the person to report: ", username))
        return;

    User* reported = accounts.findUser(username);
    if (reported == nullptr) {
        std::cout << "No user with that username.\n";
        return;
    }

    std::cout << "Reason:\n";
    std::cout << "[1] Harassment\n";
    std::cout << "[2] Safety concern\n";
    std::cout << "[3] Spam\n";
    std::cout << "[4] Inappropriate behavior\n";
    std::cout << "[5] Other\n";

    std::string choice;
    if (!readLine("Choose Reason: ", choice))
        return;

    ReportReason reason;
    if (choice == "1") reason = ReportReason::HARASSMENT;
    else if (choice == "2") reason = ReportReason::SAFETY_CONCERN;
    else if (choice == "3") reason = ReportReason::SPAM;
    else if (choice == "4") reason = ReportReason::INAPPROPRIATE_BEHAVIOR;
    else if (choice == "5") reason = ReportReason::OTHER;
    else {
        std::cout << "Invalid reason.\n";
        return;
    }

    std::string details;
    if (!readLine("Details (required for Other, Enter to skip): ", details))
        return;

    if (user.reportUser(reports, *reported, reason, details)) {
        std::cout << "Report submitted. An administrator will review it.\n";
    } else {
        std::cout << "Report not submitted. You can't report yourself, \"Other\" needs details,\n"
                     "and you can only have one open report about the same person.\n";
    }
}

// ---------- Administrator ----------

bool Menus::adminMenu(Administrator& admin, std::vector<Event>& events,
                      ReportBoard& reports, AccountManager& accounts) {
    while (true) {
        std::cout << "\n===== Administrator Menu (" << admin.getUsername() << ") =====\n";
        std::cout << "[1] Display Events\n";
        std::cout << "[2] Create Event\n";
        std::cout << "[3] Edit Event\n";
        std::cout << "[4] Delete Event\n";
        std::cout << "[5] View Event Participants\n";
        std::cout << "[6] Handle Reports (" << admin.viewOpenReports(reports).size() << " open)\n";
        std::cout << "[7] Ban / Unban a User\n";
        std::cout << "[8] Log Out\n";
        std::cout << "[9] Exit\n";

        std::string choice;
        if (!readLine("Command: ", choice) || choice == "9")
            return false;

        if (choice == "1") {
            DisplayEvent::EventListTable(events);
        } else if (choice == "2") {
            EventEditInput::createEvent(events);
        } else if (choice == "3") {
            EventEditInput::chooseEventToEdit(events);
        } else if (choice == "4") {
            deleteEventMenu(admin, events);
        } else if (choice == "5") {
            RegistrationInput::displayParticipants(events);
        } else if (choice == "6") {
            handleReportsMenu(admin, events, reports, accounts);
        } else if (choice == "7") {
            banMenu(admin, accounts);
        } else if (choice == "8") {
            std::cout << "Logged out.\n";
            return true;
        } else {
            std::cout << "Invalid option. Please try again.\n";
        }
    }
}

void Menus::deleteEventMenu(Administrator& admin, std::vector<Event>& events) {
    Event* event = EventEditInput::selectEvent(events);
    if (event == nullptr)
        return;

    std::string name = event->getName();
    std::string confirm;
    if (!readLine("Delete \"" + name + "\"? This can't be undone (y/n): ", confirm))
        return;

    if (confirm != "y" && confirm != "Y") {
        std::cout << "Not deleted.\n";
        return;
    }

    if (admin.deleteEvent(events, name))
        std::cout << "Event deleted.\n";
    else
        std::cout << "Could not delete the event.\n";
}

void Menus::handleReportsMenu(Administrator& admin, std::vector<Event>& events,
                              ReportBoard& reports, AccountManager& accounts) {
    std::vector<Report*> open = admin.viewOpenReports(reports);

    if (open.empty()) {
        std::cout << "No open reports.\n";
        return;
    }

    std::cout << "\n===== Open Reports =====\n";
    for (size_t i = 0; i < open.size(); i++) {
        std::cout << "[" << i << "] " << open[i]->getReporterUsername() << " reported "
                  << open[i]->getReportedUsername() << " for "
                  << reportReasonToString(open[i]->getReason());
        if (!open[i]->getDetails().empty())
            std::cout << " (" << open[i]->getDetails() << ")";
        std::cout << "\n";
    }

    std::string entry;
    if (!readLine("Choose a report (-1 to go back): ", entry))
        return;

    int index = -1;
    try {
        index = std::stoi(entry);
    } catch (...) {
        std::cout << "Invalid input.\n";
        return;
    }

    if (index < 0 || static_cast<size_t>(index) >= open.size())
        return;

    Report& report = *open[index];
    User* reported = accounts.findUser(report.getReportedUsername());
    if (reported == nullptr) {
        std::cout << "That user no longer exists.\n";
        return;
    }

    std::cout << "\nAction for " << reported->getUsername()
              << " (warnings: " << reported->getWarningCount() << "):\n";
    std::cout << "[1] Warn\n";
    std::cout << "[2] Remove from an event\n";
    std::cout << "[3] Ban from future events\n";
    std::cout << "[4] Dismiss report\n";
    std::cout << "[0] Back\n";

    std::string choice;
    if (!readLine("Command: ", choice))
        return;

    bool done = false;
    if (choice == "1") {
        done = admin.handleReport(report, *reported, ReportAction::WARNING);
    } else if (choice == "2") {
        Event* event = EventEditInput::selectEvent(events);
        if (event == nullptr)
            return;
        done = admin.handleReport(report, *reported, ReportAction::REMOVED_FROM_EVENT, event);
    } else if (choice == "3") {
        done = admin.handleReport(report, *reported, ReportAction::BANNED);
    } else if (choice == "4") {
        done = admin.dismissReport(report);
    } else {
        return;
    }

    if (done) {
        accounts.save();
        std::cout << "Report handled.\n";
    } else {
        std::cout << "Could not apply that action (for example, the user isn't in that event, "
                     "or administrators can't be banned).\n";
    }
}

void Menus::banMenu(Administrator& admin, AccountManager& accounts) {
    std::string username;
    if (!readLine("Username: ", username))
        return;

    User* user = accounts.findUser(username);
    if (user == nullptr) {
        std::cout << "No user with that username.\n";
        return;
    }

    if (user->isBanned()) {
        if (admin.unbanUser(*user))
            std::cout << username << " has been unbanned.\n";
    } else if (admin.banUser(*user)) {
        std::cout << username << " has been banned from registering for events.\n";
    } else {
        std::cout << "Administrators can't be banned.\n";
    }

    accounts.save();
}
