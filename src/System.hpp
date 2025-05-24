#ifndef SYSTEM_HPP
#define SYSTEM_HPP

#include "Global.hpp"
#include "Date.hpp"
#include "Command.hpp"
#include "Error.hpp"
#include "User.hpp"

class System
{
public:
    System(const string &questionFile);
    void handleInput();
    void handleCommand(const Command &cmd);

private:
    void loadHolidays(const string &holidayFile);
    void handleSignup(const map<string, string> &args);
    void handleLogin(const map<string, string> &args);
    void handleLogout();
    //void createTask(const map<string, string> &args);
    vector<shared_ptr<Date>> holidays;
    vector<shared_ptr<User>> users;
    shared_ptr<User> currentUser = nullptr;
};

#endif