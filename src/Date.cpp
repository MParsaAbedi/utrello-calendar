#include "Date.hpp"

Date::Date() : year(BasicDate::BASE_YEAR), month(BasicDate::BASE_MONTH), day(BasicDate::BASE_DAY)
{}

Date::Date(int year, int month, int day) : year(year), month(month), day(day)
{}

Date Date::makeDate(const string &date)
{
    int year, month, day;
    char sep;
    istringstream input(date);
    input >> year >> sep >> month >> sep >> day;
    return Date(year, month, day);
}

int Date::dateToDay() const
{
    return year * Time::DAYS_IN_YEAR + (month - 1) * Time::DAYS_IN_MONTH + day;
}

int Date::getWeekday() const
{
    Date base(BasicDate::BASE_YEAR, BasicDate::BASE_MONTH, BasicDate::BASE_DAY);
    int weekday = this->dateToDay() - base.dateToDay();
    return (weekday % 7);
}

bool Date::operator==(const Date &other) const
{
    return (year == other.year && month == other.month && day == other.day);
}

