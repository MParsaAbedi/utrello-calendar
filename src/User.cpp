#include "User.hpp"

User::User(const string &uname, const string &pword)
    : username(uname), password(pword) {}

const string &User::getUsername() const
{
    return username;
}

bool User::checkPassword(const string &input) const
{
    return password == input;
}

// void User::addTask(const string &title, const string &description, const Date &date, int hour)
// {
//     int id = ++taskIdCounter;
//     tasks.push_back(make_shared<Task>(id, title, description, date, hour));
// }

// const vector<shared_ptr<Task>> &User::getTasks() const
// {
//     return tasks;
// }

void User::addEvent(const shared_ptr<Event> &event)
{
    events.push_back(event);
}

const vector<shared_ptr<Event>> &User::getEvents() const
{
    return events;
}

// bool User::removeTask(int taskId)
// {
//     auto it = find_if(tasks.begin(), tasks.end(), [taskId](const shared_ptr<Task> &t)
//                       { return t->getId() == taskId; });
//     if (it != tasks.end())
//     {
//         tasks.erase(it);
//         return true;
//     }
//     else
//     {
//         return false;
//     }
// }

// bool User::editTask(int taskId, const map<string, string> &newFields)
// {
//     auto it = find_if(tasks.begin(), tasks.end(), [taskId](const shared_ptr<Task> &t)
//                       { return t->getId() == taskId; });
//     if (it == tasks.end())
//     {
//         return false;
//     }
//     bool changed = false;
//     if (newFields.count(TaskInput::TITLE))
//     {
//         (*it)->setTitle(newFields.at(TaskInput::TITLE));
//         changed = true;
//     }
//     if (newFields.count(TaskInput::DESCRIPTION))
//     {
//         (*it)->setDescription(newFields.at(TaskInput::DESCRIPTION));
//         changed = true;
//     }
//     if (newFields.count(TaskInput::DATE))
//     {
//         (*it)->setDate(Date().makeDate(newFields.at(TaskInput::DATE)));
//         changed = true;
//     }
//     if (newFields.count(TaskInput::TIME))
//     {
//         int hour = stoi(newFields.at(TaskInput::TIME));
//         if (hour < 1 || hour > 24)
//         {
//             throw BadRequest();
//         }
//         (*it)->setHour(hour);
//         changed = true;
//     }
//     return changed;
// }
