#include "EventPeriodic.hpp"
#include "EventNormal.hpp"

int PeriodicEvent::periodicIdCounter = 0;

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
