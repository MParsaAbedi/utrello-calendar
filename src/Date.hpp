#ifndef DATE_HPP
#define DATE_HPP

#include "Global.hpp"

class Date
{
public:
    Date();
    Date(int year, int month, int day);
    Date makeDate(const string& date);
    int dateToDay() const;
    int getWeekday() const;
    bool operator==(const Date& other) const;
private:
    int year;
    int month;
    int day;
};

#endif
