#ifndef EVENT_HPP
#define EVENT_HPP

#include "Date.hpp"

class Event
{
protected:
    int id;
    string title;
    string description;
    int startHour;
    int duration;
public:
    Event(const string &title, const string &description, int startHour, int duration);
    int getId() const;      
    string getTitle() const;
    string getDescription() const;
    int getStartHour() const;
    int getDuration() const;
    virtual bool checkOverlap(const Event &other) const = 0;
};

class NormalEvent : public Event
{
private:
    Date eventDate;
    static int normalIdCounter;

public:
    NormalEvent(const string &title, const string &description, const Date &date, int startHour, int duration);
    Date getDate() const;
    bool checkOverlap(const Event &other) const override;
};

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

bool isTimeOverlap(int start1, int duration1, int start2, int duration2);

#endif
