#ifndef USER_HPP
#define USER_HPP

#include "Global.hpp"
#include "Event.hpp"
#include "Error.hpp"
#include "Task.hpp"
class User
{

public:
    User(const string &uname, const string &pword);
    const string &getUsername() const;
    bool checkPassword(const string &input) const;
    void addEvent(const shared_ptr<Event> &event);
    const vector<shared_ptr<Event>> &getEvents() const;
    //void addTask(const string &title, const string &description, const Date &date, int hour);
    const vector<shared_ptr<Task>> &getTasks() const;
    //bool removeTask(int taskId);
    //bool editTask(int taskId, const map<string, string> &newFields);
//
private:
    string username;
    string password;
    vector<shared_ptr<Event>> events;
    //vector<shared_ptr<Task>> tasks;
    //int taskIdCounter = 0;
};

#endif
