#include "Event.hpp"

int NormalEvent::normalIdCounter = 0;
int PeriodicEvent::periodicIdCounter = 0;

Event::Event(const string &title, const string &description, int startHour, int duration)
    : title(title), description(description), startHour(startHour), duration(duration) {}

NormalEvent::NormalEvent(const string &title, const string &description, const Date &date, int startHour, int duration)
    : Event(title, description, startHour, duration), eventDate(date)
{
    id = ++normalIdCounter;
}
PeriodicEvent::PeriodicEvent(const string &title, const string &description, const Date &startDate, const Date &endDate, int startHour, int duration)
    : Event(title, description, startHour, duration), eventType(DAILY), startDate(startDate), endDate(endDate), monthDay(0)
{
    id = ++periodicIdCounter;
}
PeriodicEvent::PeriodicEvent(const string &title, const string &description, const Date &startDate, const Date &endDate, int startHour, int duration, const vector<string> &weekDays)
    : Event(title, description, startHour, duration), eventType(WEEKLY), startDate(startDate), endDate(endDate), weekDays(weekDays), monthDay(0)
{
    id = ++periodicIdCounter;
}
PeriodicEvent::PeriodicEvent(const string &title, const string &description, const Date &startDate, const Date &endDate, int startHour, int duration, int monthDay)
    : Event(title, description, startHour, duration), eventType(MONTHLY), startDate(startDate), endDate(endDate), monthDay(monthDay)
{
    id = ++periodicIdCounter;
}

bool isTimeOverlap(int start1, int duration1, int start2, int duration2)
{
    int end1 = start1 + duration1;
    int end2 = start2 + duration2;
    return (start1 < end2 && start2 < end1);
}

bool PeriodicEvent::occursOnDate(const Date &date) const
{
    switch (getType())
    {
    case PeriodicEvent::DAILY:
        return true;
    case PeriodicEvent::WEEKLY:
    {
        string weekDayName = WeekDay::NAME[date.getWeekday()];
        for (const auto &wd : getWeekDays())
        {
            if (wd == weekDayName)
            {
                return true;
            }
        }
        return false;
    }
    case PeriodicEvent::MONTHLY:
        return date.getDay() == getMonthDay();
    }
    return false;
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
bool PeriodicEvent::checkOverlap(const Event &other) const
{
    const NormalEvent *normal = dynamic_cast<const NormalEvent *>(&other);
    if (normal)
    {
        return normal->checkOverlap(*this);
    }
    return false;
}

PeriodicEvent::Type PeriodicEvent::getType() const
{
    return eventType;
} 
Date PeriodicEvent::getStartDate() const
{
    return startDate;
}
Date PeriodicEvent::getEndDate() const
{
    return endDate;
}
vector<string> PeriodicEvent::getWeekDays() const
{
    return weekDays;
}
int PeriodicEvent::getMonthDay() const
{
    return monthDay;
}
Date NormalEvent::getDate() const
{
    return eventDate;
}
int Event::getId() const
{
    return id;
}
string Event::getTitle() const
{
    return title;
}
string Event::getDescription() const
{
    return description;
}
int Event::getStartHour() const
{
    return startHour;
}
int Event::getDuration() const
{
    return duration;
}