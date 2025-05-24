#include "User.hpp"

User::User(const std::string& uname, const std::string& pword)
    : username(uname), password(pword) {}

const std::string& User::getUsername() const {
    return username;
}

bool User::checkPassword(const std::string& input) const {
    return password == input;
}

// void User::addTask(const Task& task) {
//     tasks.push_back(task);
// }

// void User::removeTask(int id) {
//     tasks.erase(std::remove_if(tasks.begin(), tasks.end(),
//         [id](const Task& t) { return t.getId() == id; }),
//         tasks.end());
// }

// std::vector<Task>& User::getTasks() {
//     return tasks;
// }

// void User::addEvent(const Event& event) {
//     events.push_back(event);
// }

// void User::removeEvent(int id) {
//     events.erase(std::remove_if(events.begin(), events.end(),
//         [id](const Event& e) { return e.getId() == id; }),
//         events.end());
// }

// std::vector<Event>& User::getEvents() {
//     return events;
// }
