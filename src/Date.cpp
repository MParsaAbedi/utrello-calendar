#include "Date.hpp"

Date::Date() : year(BasicDate::BASE_YEAR), month(BasicDate::BASE_MONTH), day(BasicDate::BASE_DAY)
{
}

Date::Date(int year, int month, int day) : year(year), month(month), day(day)
{
}

Date Date::makeDate(const string &date)
{
    int year, month, day;
    char slash;
    istringstream input(date);
    input >> year >> slash >> month >> slash >> day;
    return Date(year, month, day);
}

int Date::dateToDay() const
{
    return year * Time::DAYS_IN_YEAR + (month - Number::ONE) * Time::DAYS_IN_MONTH + day;
}

int Date::getWeekday() const
{
    Date base(BasicDate::BASE_YEAR, BasicDate::BASE_MONTH, BasicDate::BASE_DAY);
    int weekday = this->dateToDay() - base.dateToDay();
    return (weekday % Number::SEVEN);
}


Date Date::nextDay() const
{
    int y = year, m = month, d = day + Number::ONE;
    if (d > Time::DAYS_IN_MONTH)
    {
        d = Number::ONE;
        m++;
        if (m > Time::MONTHS_IN_YEAR)
        {
            m = Number::ONE;
            y++;
        }
    }
    return Date(y, m, d);
}

int Date::getYear() const
{
    return year;
}
int Date::getMonth() const
{
    return month;
}
int Date::getDay() const
{
    return day;
}

bool Date::operator==(const Date &other) const
{
    return (year == other.year && month == other.month && day == other.day);
}
bool Date::operator<(const Date &other) const
{
    return dateToDay() < other.dateToDay();
}
bool Date::operator>(const Date &other) const
{
    return dateToDay() > other.dateToDay();
}