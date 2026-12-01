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
    int getYear() const;
    int getMonth() const;
    int getDay() const;
    bool operator==(const Date& other) const;
    bool operator<(const Date& other) const;
    bool operator>(const Date& other) const;
    Date nextDay() const;
private:
    int year;
    int month;
    int day;
};

#endif
