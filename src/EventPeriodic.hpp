#include "Event.hpp"

class PeriodicEvent : public Event
{
public:
    enum Type
    {
        DAILY,
        WEEKLY,
        MONTHLY
    };
    PeriodicEvent(const string &title, const string &description, const Date &startDate, const Date &endDate, int startHour, int duration);
    PeriodicEvent(const string &title, const string &description, const Date &startDate, const Date &endDate, int startHour, int duration, const vector<string> &weekDays);
    PeriodicEvent(const string &title, const string &description, const Date &startDate, const Date &endDate, int startHour, int duration, int monthDay);
    Type getType() const;
    Date getStartDate() const;
    Date getEndDate() const;
    vector<string> getWeekDays() const;
    int getMonthDay() const;
    bool checkOverlap(const Event &other) const override;
    bool occursOnDate(const Date &date) const;
private:
    static int periodicIdCounter;
    Type eventType;
    Date startDate;
    Date endDate;
    vector<string> weekDays;
    int monthDay;

};
