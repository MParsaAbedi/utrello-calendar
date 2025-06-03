#ifndef USER_HPP
#define USER_HPP

#include "Global.hpp"
#include "Event.hpp"
#include "Error.hpp"
#include "Task.hpp"
#include "EventShared.hpp"

class User
{
public:
    User(const string &uname, const string &pword);
    string getUsername() const;
    bool checkPassword(const string &input) const;
    void addEvent(const shared_ptr<Event> &event);
    vector<shared_ptr<Event>> getEvents() const;
    void addTask(const string &title, const string &description, const Date &date, int hour);
    vector<shared_ptr<Task>> getTasks() const;
    bool removeTask(int taskId);
    bool editTask(int taskId, const map<string, string> &newFields);
    void addPendingSharedEvent(const shared_ptr<Event> &event);
    void removePendingSharedEvent(int eventId);
    vector<shared_ptr<Event>> getPendingSharedEvent() const;
    bool removeEventById(int eventId);
private:
    string username;
    string password;
    vector<shared_ptr<Event>> events;
    vector<shared_ptr<Task>> tasks;
    vector<shared_ptr<Event>> pendingSharedEvent;
    int taskIdCounter = 0;
};

#endif
