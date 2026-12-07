#ifndef ACCOUNTS_HPP
#define ACCOUNTS_HPP

#include <list>
#include <string>

#include "admin.hpp"
#include "user.hpp"

// Keeps every account and saves them to a text file, one per line:
// ROLE username salt hash warnings banned name
// (the name goes last because it can contain spaces)
class AccountManager {
private:
    std::string filePath;

    // std::list so pointers to accounts stay valid when more are added
    std::list<Administrator> admins;
    std::list<User> participants;

public:
    AccountManager(std::string filePath);

    bool load();
    bool save() const;

    // Usernames must be unique across all accounts and cannot contain spaces
    bool isValidUsername(const std::string& username) const;
    bool usernameTaken(const std::string& username) const;

    bool createParticipant(std::string name, std::string username, std::string password);
    bool createAdministrator(std::string name, std::string username, std::string password);

    // Returns the logged-in account, or nullptr if the username or password is wrong
    User* login(std::string username, std::string password);

    User* findUser(const std::string& username);
    Administrator* findAdministrator(const std::string& username);

    bool hasAdministrator() const;
    int getAccountCount() const;
};

#endif
