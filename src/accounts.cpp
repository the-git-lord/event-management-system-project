#include <cctype>
#include <fstream>
#include <sstream>

#include "accounts.hpp"

AccountManager::AccountManager(std::string filePath) {
    this->filePath = filePath;
}

bool AccountManager::load() {
    std::ifstream in(filePath);
    if (!in)
        return false;

    admins.clear();
    participants.clear();

    std::string line;
    while (std::getline(in, line)) {
        std::istringstream fields(line);
        std::string role, username, salt, hash, name;
        int warnings = 0;
        int banned = 0;

        if (!(fields >> role >> username >> salt >> hash >> warnings >> banned))
            continue;

        // The rest of the line is the name
        std::getline(fields >> std::ws, name);

        if (role == "ADMIN") {
            admins.push_back(Administrator::restore(name, username, salt, hash));
        } else if (role == "PARTICIPANT") {
            participants.push_back(User::restoreUser(name, username, salt, hash,
                                                     Role::PARTICIPANT, warnings, banned != 0));
        }
    }

    return true;
}

bool AccountManager::save() const {
    std::ofstream out(filePath, std::ios::trunc);
    if (!out)
        return false;

    for (const Administrator& admin : admins) {
        out << "ADMIN " << admin.getUsername() << " " << admin.getPasswordSalt() << " "
            << admin.getPasswordHash() << " 0 0 " << admin.getName() << "\n";
    }

    for (const User& user : participants) {
        out << "PARTICIPANT " << user.getUsername() << " " << user.getPasswordSalt() << " "
            << user.getPasswordHash() << " " << user.getWarningCount() << " "
            << (user.isBanned() ? 1 : 0) << " " << user.getName() << "\n";
    }

    return true;
}

bool AccountManager::isValidUsername(const std::string& username) const {
    if (username.empty())
        return false;

    for (char c : username) {
        if (std::isspace(static_cast<unsigned char>(c)))
            return false;
    }

    return true;
}

bool AccountManager::usernameTaken(const std::string& username) const {
    for (const Administrator& admin : admins) {
        if (admin.getUsername() == username)
            return true;
    }

    for (const User& user : participants) {
        if (user.getUsername() == username)
            return true;
    }

    return false;
}

bool AccountManager::createParticipant(std::string name, std::string username, std::string password) {
    if (name.empty() || password.empty() || !isValidUsername(username) || usernameTaken(username))
        return false;

    participants.push_back(Participant(name, username, password));
    return true;
}

bool AccountManager::createAdministrator(std::string name, std::string username, std::string password) {
    if (name.empty() || password.empty() || !isValidUsername(username) || usernameTaken(username))
        return false;

    admins.push_back(Administrator(name, username, password));
    return true;
}

User* AccountManager::login(std::string username, std::string password) {
    for (Administrator& admin : admins) {
        if (admin.login(username, password))
            return &admin;
    }

    for (User& user : participants) {
        if (user.login(username, password))
            return &user;
    }

    return nullptr;
}

User* AccountManager::findUser(const std::string& username) {
    for (Administrator& admin : admins) {
        if (admin.getUsername() == username)
            return &admin;
    }

    for (User& user : participants) {
        if (user.getUsername() == username)
            return &user;
    }

    return nullptr;
}

Administrator* AccountManager::findAdministrator(const std::string& username) {
    for (Administrator& admin : admins) {
        if (admin.getUsername() == username)
            return &admin;
    }

    return nullptr;
}

bool AccountManager::hasAdministrator() const {
    return !admins.empty();
}

int AccountManager::getAccountCount() const {
    return admins.size() + participants.size();
}
