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
#include "EventShared.hpp"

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
    System(const string &holidayFile);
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
    void handleSignup(const map<string, string> &inputFields);
    void handleLogin(const map<string, string> &inputFields);
    void handleLogout();
    void checkLogin();
    bool usernameExists(const string &username);
    void createAndSetCurrentUser(const string &username, const string &password);
    shared_ptr<User> findUserByUsername(const string &username);
    void handleCreateEvent(const map<string, string> &inputFields);
    shared_ptr<NormalEvent> buildNormalEvent(const map<string, string> &inputFields);
    bool hasEventOverlap(const shared_ptr<NormalEvent> &newEvent);
    bool hasOverlapWithExisting(const User *user, const string &title, const string &description, const Date &date, int startHour, int duration);
    void handleCreatePeriodicEvent(const map<string, string> &inputFields);
    shared_ptr<PeriodicEvent> buildPeriodicEventFromInput(const map<string, string> &inputFields);
    shared_ptr<PeriodicEvent> createDailyEvent(const string &title, const string &description, const Date &startDate, const Date &endDate, int startHour, int duration);
    shared_ptr<PeriodicEvent> createWeeklyEvent(const map<string, string> &inputFields, const string &title, const string &description, const Date &startDate, const Date &endDate, int startHour, int duration);
    shared_ptr<PeriodicEvent> createMonthlyEvent(const map<string, string> &inputFields, const string &title, const string &description, const Date &startDate, const Date &endDate, int startHour, int duration);
    bool checkPeriodicEvent(const shared_ptr<PeriodicEvent> &event);
    bool checkWeekDay(vector<string> weekDays);
    bool hasHolidayInPeriodicEvent(const shared_ptr<PeriodicEvent> &event);
    bool occursOnThisDay(const PeriodicEvent *periodic, const Date &date);
    void handleSharedEvent(const map<string, string> &inputFields);
    vector<string> makeGuests(const string &guestsStr);
    void addPendingSharedEventToGuests(const shared_ptr<SharedEvent> &event, const vector<string> &guests);
    bool hasSharedEventOverlap(const shared_ptr<SharedEvent> &newEvent, const string &username);
    bool hasSharedEventOverlapWithNormalEvents(const shared_ptr<SharedEvent> &newEvent, const shared_ptr<User> &user);
    bool hasSharedEventOverlapWithPeriodicEvents(const shared_ptr<SharedEvent> &newEvent, const shared_ptr<User> &user);
    bool hasSharedEventOverlapWithSharedEvents(const shared_ptr<SharedEvent> &newEvent, const shared_ptr<User> &user);
    shared_ptr<SharedEvent> createSharedEvent(const map<string, string> &inputFields);
    void handleCreateTask(const map<string, string> &inputFields);
    void handleDeleteTask(const map<string, string> &inputFields);
    void handleEditTask(const map<string, string> &inputFields);
    int extractTaskId(const map<string, string> &inputFields);
    void validateEditTaskFields(const map<string, string> &inputFields);
    void handleReport(const map<string, string> &inputFields);
    void checkReportPermissions(const map<string, string> &inputFields);
    Date getStartDate(const map<string, string> &inputFields);
    string getFilterType(const map<string, string> &inputFields);
    bool cheackEmpty(const string &filterType) const;
    vector<ReportItem> collectAllReportItems(const Date &startDate, const Date &endDate, const string &filterType);
    vector<ReportItem> collectNormalEvents(const User &user, const Date &startDate, const Date &endDate, const string &filterType);
    vector<ReportItem> collectPeriodicEvents(const User &user, const Date &startDate, const Date &endDate, const string &filterType, const System *system);
    vector<ReportItem> collectTasks(const User &user, const Date &startDate, const Date &endDate, const string &filterType);
    vector<ReportItem> collectSharedEvent(const User &user, const Date &startDate, const Date &endDate, const string &filterType);
    void printPendingSharedEvent(const vector<shared_ptr<SharedEvent>> &joinEvents);
    void handleViewSharedEvents();
    vector<shared_ptr<SharedEvent>> collectPendingSharedEventForCurrentUser();
    void validateUserAndInput(const map<string, string> &inputFields, const string &requiredKey);
    int parseInvitationId(const map<string, string> &inputFields);
    shared_ptr<SharedEvent> findPendingSharedEventById(int eventId);
    void confirmSharedEventForCurrentUser(const shared_ptr<SharedEvent> &event);
    void addEventToHostIfFirstConfirmation(const shared_ptr<SharedEvent> &event);
    void removeSharedEventFromHostIfAllRejected(const shared_ptr<SharedEvent> &event);
    void handleConfirmSharedEvent(const map<string, string> &inputFields);
    void handleRejectSharedEvent(const map<string, string> &inputFields);
    void addOccurrencesToReport(const PeriodicEvent *event, const Date &startDate, const Date &endDate, const System *system, const string &periodicTypeStr, vector<ReportItem> &items);
    string getPeriodicTypeString(PeriodicEvent::Type type) const;
    void sortItems(vector<ReportItem> &items);
    void printReportItems(const vector<ReportItem> &items);
    void printEvent(const ReportItem &it);
    void printPeriodicEvent(const ReportItem &it);
    void printSharedEvent(const ReportItem &it);
    void printTask(const ReportItem &it);
    vector<shared_ptr<Date>> holidays;
    vector<shared_ptr<User>> users;
    shared_ptr<User> currentUser = nullptr;
    vector<shared_ptr<SharedEvent>> pendingSharedEvents;
    int nextSharedEventId = 0;
};

#endif