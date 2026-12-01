#include "EventShared.hpp"

SharedEvent::SharedEvent(const string &title, const string &description, const Date &date,
                         int startHour, int endHour, const vector<string> &guests, int eventId)
    : Event(title, description, startHour, endHour - startHour),
      date(date), guests(guests), isAccepted(false)
{
    id = eventId;
}

bool SharedEvent::checkOverlap(const Event &other) const
{
    const SharedEvent *joinEvent = dynamic_cast<const SharedEvent *>(&other);
    if (joinEvent)
    {
        if (date == joinEvent->date)
        {
            return !(getEndHour() <= joinEvent->getStartHour() ||
                     getStartHour() >= joinEvent->getEndHour());
        }
    }
    return false;
}

int SharedEvent::getEndHour() const
{
    return getStartHour() + getDuration();
}
bool SharedEvent::getIsAccepted() const
{
    return isAccepted;
}
void SharedEvent::setAccepted(bool accepted)
{
    isAccepted = accepted;
}
void SharedEvent::setHostUsername(const string &username)
{
    hostUsername = username;
}
Date SharedEvent::getDate() const
{
    return date;
}
string SharedEvent::getHostUsername() const
{
    return hostUsername;
}
vector<string> SharedEvent::getGuests() const
{
    return guests;
}