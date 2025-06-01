#include "EventNormal.hpp"
#include "EventPeriodic.hpp"

int NormalEvent::normalIdCounter = 0;

NormalEvent::NormalEvent(const string &title, const string &description, const Date &date, int startHour, int duration)
    : Event(title, description, startHour, duration), eventDate(date)
{
    id = ++normalIdCounter;
}
Date NormalEvent::getDate() const
{
    return eventDate;
}
bool NormalEvent::checkOverlap(const Event &other) const
{
    const NormalEvent *otherNormal = dynamic_cast<const NormalEvent *>(&other);
    if (otherNormal)
    {
        if (!(eventDate == otherNormal->getDate()))
        {
            return false;
        }
        return isTimeOverlap(startHour, duration, otherNormal->getStartHour(), otherNormal->getDuration());
    }
    const PeriodicEvent *periodic = dynamic_cast<const PeriodicEvent *>(&other);
    if (periodic)
    {
        if (eventDate < periodic->getStartDate() || eventDate > periodic->getEndDate())
        {
            return false;
        }
        if (!periodic->occursOnDate(eventDate))
        {
            return false;
        }
        return isTimeOverlap(startHour, duration, periodic->getStartHour(), periodic->getDuration());
    }
    return false;
}