#ifndef USER_HPP
#define USER_HPP

#include "Global.hpp"
// #include "Task.hpp"
// #include "Event.hpp"

class User {
private:
    std::string username;
    std::string password;
    // std::vector<Task> tasks;
    // std::vector<Event> events;

public:
    User(const std::string& uname, const std::string& pword);

    const std::string& getUsername() const;
    bool checkPassword(const std::string& input) const;

    // void addTask(const Task& task);
    // void removeTask(int id);
    // std::vector<Task>& getTasks();

    // void addEvent(const Event& event);
    // void removeEvent(int id);
    // std::vector<Event>& getEvents();
};

#endif
