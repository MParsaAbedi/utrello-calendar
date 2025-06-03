#include "Event.hpp"

class NormalEvent : public Event
{
public:
    NormalEvent(const string &title, const string &description, const Date &date, int startHour, int duration);
    Date getDate() const;
    bool checkOverlap(const Event &other) const override;
private:
    Date eventDate;
    static int normalIdCounter;
};
