#include "Event.hpp"
#include "EventNormal.hpp"

Event::Event(const string &title, const string &description, int startHour, int duration)
    : title(title), description(description), startHour(startHour), duration(duration)
{
}

bool isTimeOverlap(int start1, int duration1, int start2, int duration2)
{
    int end1 = start1 + duration1;
    int end2 = start2 + duration2;
    return (start1 < end2 && start2 < end1);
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