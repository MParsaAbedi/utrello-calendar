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

bool isTimeOverlap(int start1, int duration1, int start2, int duration2);

#endif
