#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <gtest/gtest.h>

#include "accounts.hpp"

// Each test gets its own empty accounts file in the temp folder
class Accounts : public testing::Test {
protected:
    std::string filePath;

    void SetUp() override {
        std::string testName = testing::UnitTest::GetInstance()->current_test_info()->name();
        filePath = (std::filesystem::temp_directory_path() / ("users_" + testName + ".txt")).string();
        std::filesystem::remove(filePath);
    }

    void TearDown() override {
        std::filesystem::remove(filePath);
    }
};

TEST_F(Accounts, Create_And_Log_In_Participant) {
    AccountManager accounts(filePath);
    ASSERT_TRUE(accounts.createParticipant("Sam Lee", "sam01", "pass123"));

    User* user = accounts.login("sam01", "pass123");
    ASSERT_NE(user, nullptr);
    ASSERT_EQ(user->getRole(), Role::PARTICIPANT);
    ASSERT_TRUE(user->isLoggedIn());
}

TEST_F(Accounts, Wrong_Password_Or_Unknown_User_Fails) {
    AccountManager accounts(filePath);
    accounts.createParticipant("Sam Lee", "sam01", "pass123");

    ASSERT_EQ(accounts.login("sam01", "wrong"), nullptr);
    ASSERT_EQ(accounts.login("ghost", "pass123"), nullptr);
}

TEST_F(Accounts, Usernames_Must_Be_Unique) {
    AccountManager accounts(filePath);
    ASSERT_TRUE(accounts.createParticipant("Sam Lee", "sam01", "pass123"));
    ASSERT_FALSE(accounts.createParticipant("Sam Other", "sam01", "different"));
    ASSERT_FALSE(accounts.createAdministrator("Admin Sam", "sam01", "admin"));
    ASSERT_EQ(accounts.getAccountCount(), 1);
}

TEST_F(Accounts, Same_Name_Different_Usernames_Allowed) {
    AccountManager accounts(filePath);
    ASSERT_TRUE(accounts.createParticipant("Sam Lee", "sam01", "pass123"));
    ASSERT_TRUE(accounts.createParticipant("Sam Lee", "sam02", "pass456"));
    ASSERT_EQ(accounts.getAccountCount(), 2);
}

TEST_F(Accounts, Rejects_Invalid_Account_Details) {
    AccountManager accounts(filePath);
    ASSERT_FALSE(accounts.createParticipant("Sam Lee", "sam 01", "pass123"));
    ASSERT_FALSE(accounts.createParticipant("Sam Lee", "", "pass123"));
    ASSERT_FALSE(accounts.createParticipant("", "sam01", "pass123"));
    ASSERT_FALSE(accounts.createParticipant("Sam Lee", "sam01", ""));
}

TEST_F(Accounts, Admin_Login_Gives_Admin_Privileges) {
    AccountManager accounts(filePath);
    accounts.createAdministrator("Administrator", "admin", "admin123");

    User* user = accounts.login("admin", "admin123");
    ASSERT_NE(user, nullptr);
    ASSERT_TRUE(user->hasAdminPrivileges());
    ASSERT_NE(accounts.findAdministrator("admin"), nullptr);
}

TEST_F(Accounts, Accounts_Survive_Save_And_Load) {
    {
        AccountManager accounts(filePath);
        accounts.createAdministrator("Administrator", "admin", "admin123");
        accounts.createParticipant("Sam Lee", "sam01", "pass123");
        ASSERT_TRUE(accounts.save());
    }

    AccountManager loaded(filePath);
    ASSERT_TRUE(loaded.load());
    ASSERT_EQ(loaded.getAccountCount(), 2);
    ASSERT_TRUE(loaded.hasAdministrator());

    // Passwords still work after reloading the saved hash
    ASSERT_NE(loaded.login("admin", "admin123"), nullptr);
    User* sam = loaded.login("sam01", "pass123");
    ASSERT_NE(sam, nullptr);
    ASSERT_EQ(sam->getName(), "Sam Lee");
}

TEST_F(Accounts, Ban_And_Warnings_Survive_Save_And_Load) {
    {
        AccountManager accounts(filePath);
        accounts.createAdministrator("Administrator", "admin", "admin123");
        accounts.createParticipant("Sam Lee", "sam01", "pass123");

        accounts.login("admin", "admin123");
        Administrator* admin = accounts.findAdministrator("admin");
        User* sam = accounts.findUser("sam01");

        ASSERT_TRUE(admin->warnUser(*sam));
        ASSERT_TRUE(admin->banUser(*sam));
        accounts.save();
    }

    AccountManager loaded(filePath);
    loaded.load();
    User* sam = loaded.findUser("sam01");
    ASSERT_NE(sam, nullptr);
    ASSERT_TRUE(sam->isBanned());
    ASSERT_EQ(sam->getWarningCount(), 1);
}

TEST_F(Accounts, File_Does_Not_Contain_Plain_Passwords) {
    AccountManager accounts(filePath);
    accounts.createParticipant("Sam Lee", "sam01", "pass123");
    accounts.save();

    std::ifstream in(filePath);
    std::string contents((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    ASSERT_NE(contents.find("sam01"), std::string::npos);
    ASSERT_EQ(contents.find("pass123"), std::string::npos);
}

TEST_F(Accounts, Missing_File_Loads_Nothing) {
    AccountManager accounts(filePath);
    ASSERT_FALSE(accounts.load());
    ASSERT_EQ(accounts.getAccountCount(), 0);
}
