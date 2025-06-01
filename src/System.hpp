#ifndef SYSTEM_HPP
#define SYSTEM_HPP

#include "Global.hpp"
#include "Date.hpp"
#include "Input.hpp"
#include "Error.hpp"
#include "User.hpp"
#include "Event.hpp"
#include "EventNormal.hpp"
#include "EventPeriodic.hpp"

struct ReportItem
{
    Date date;
    int hour;
    int typePriority;
    int id;
    string type;
    string title;
    string description;
    int duration;
    string periodicType;
};

class System
{
public:
    System(const string &questionFile);
    void handleInput();
    void handleCommand(const Command &cmd);
    bool isHoliday(const Date &date) const;

private:
    void loadHolidays(const string &holidayFile);
    void handlePostCommand(const Command &cmd);
    void handleDeleteCommand(const Command &cmd);
    void handlePutCommand(const Command &cmd);
    void handleGetCommand(const Command &cmd);
    bool checkFileds(const map<string, string> &inputFields, const vector<string> &requiredFields);
    bool usernameExists(const string &username);
    void createAndSetCurrentUser(const string &username, const string &password);
    shared_ptr<User> findUserByUsername(const string &username);
    bool hasEventOverlap(const shared_ptr<NormalEvent> &newEvent);
    bool occursOnThisDay(const PeriodicEvent *periodic, const Date &date);
    vector<ReportItem> collectPeriodicEvents(const User &user, const Date &startDate, const Date &endDate, const string &filterType, const System *system);
    bool hasOverlapWithExisting(const User *user, const string &title, const string &description, const Date &date, int startHour, int duration);
    void sortItems(vector<ReportItem> &items);
    void handleSignup(const map<string, string> &inputFields);
    void handleLogin(const map<string, string> &inputFields);
    void handleLogout();
    void handleCreateEvent(const map<string, string> &inputFields);
    void handleCreatePeriodicEvent(const map<string, string> &inputFields);
    void handleCreateTask(const map<string, string> &inputFields);
    void handleDeleteTask(const map<string, string> &inputFields);
    void handleEditTask(const map<string, string> &inputFields);
    void handleReport(const map<string, string> &inputFields);
    void handleJoinEvent(const map<string, string> &inputFields);
    void printReportItems(const vector<ReportItem> &items);
    void printEvent(const ReportItem &it);
    void printPeriodicEvent(const ReportItem &it);
    void printTask(const ReportItem &it);
    shared_ptr<PeriodicEvent> createDailyEvent(const string &title, const string &description, const Date &startDate, const Date &endDate, int startHour, int duration);
    shared_ptr<PeriodicEvent> createWeeklyEvent(const map<string, string> &inputFields, const string &title, const string &description, const Date &startDate, const Date &endDate, int startHour, int duration);
    shared_ptr<PeriodicEvent> createMonthlyEvent(const map<string, string> &inputFields, const string &title, const string &description, const Date &startDate, const Date &endDate, int startHour, int duration);
    shared_ptr<PeriodicEvent> buildPeriodicEventFromInput(const map<string, string> &inputFields);
    vector<shared_ptr<Date>> holidays;
    vector<shared_ptr<User>> users;
    shared_ptr<User> currentUser = nullptr;
};

#endif