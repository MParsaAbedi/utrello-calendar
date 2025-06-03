#ifndef JOIN_EVENT_HPP
#define JOIN_EVENT_HPP

#include "Global.hpp"
#include "Date.hpp"
#include "Event.hpp"

class SharedEvent : public Event
{
public:
    SharedEvent(const string &title, const string &description, const Date &date,
                int startHour, int endHour, const vector<string> &guests, int eventId);
    bool checkOverlap(const Event &other) const override;
    int getEndHour() const;
    bool getIsAccepted() const;
    void setAccepted(bool accepted);
    void setHostUsername(const string &username);
    Date getDate() const;
    string getHostUsername() const;
    vector<string> getGuests() const;

private:
    Date date;
    vector<string> guests;
    bool isAccepted;
    string hostUsername;
};

#endif