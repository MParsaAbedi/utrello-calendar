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
    int getId() const { return id; }
    const string &getTitle() const { return title; }
    const string &getDescription() const { return description; }
    int getStartHour() const { return startHour; }
    int getDuration() const { return duration; }
    virtual bool checkOverlap(const Event &other) const = 0;
};

class NormalEvent : public Event
{
private:
    Date eventDate;
    static int normalIdCounter;

public:
    NormalEvent(const string &title, const string &description, const Date &date, int startHour, int duration);
    const Date &getDate() const { return eventDate; }
    bool checkOverlap(const Event &other) const override;
};

// class PeriodicEvent : public Event
// {
// public:
//     enum Type
//     {
//         DAILY,
//         WEEKLY,
//         MONTHLY
//     };
//     PeriodicEvent(const string &title, const string &description, const Date &startDate, const Date &endDate, int startHour, int duration);
//     PeriodicEvent(const string &title, const string &description, const Date &startDate, const Date &endDate, int startHour, int duration, const vector<string> &weekDays);
//     PeriodicEvent(const string &title, const string &description, const Date &startDate, const Date &endDate, int startHour, int duration, int monthDay);
//     Type getType() const;
//     const Date &getStartDate() const;
//     const Date &getEndDate() const;
//     const vector<string> &getWeekDays() const;
//     int getMonthDay() const;
//     bool checkOverlap(const Event &other) const override;
//     bool occursOnDate(const Date &date) const;
// private:
//     static int periodicIdCounter;
//     Type eventType;
//     Date startDate;
//     Date endDate;
//     vector<string> weekDays;
//     int monthDay;

// };

// bool isTimeOverlap(int start1, int duration1, int start2, int duration2);

#endif
