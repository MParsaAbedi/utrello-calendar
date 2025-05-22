#ifndef GLOBAL_HPP
#define GOLOBAL_HPP

#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>

using namespace std;

namespace Command
{
    const string POST = "POST";
    const string GET = "GET";
    const string PUT = "PUT";
    const string DELETE = "DELETE";
}
namespace Message
{
    const string OK = "OK";
    const string EMPTY = "Empty";
    const string NOT_FOUND = "Not Found";
    const string BAD_REQUEST = "Bad Request";
    const string PERMISSION_DENIED = "Permission Denied";
    const string OVERLAP = "Overlap";
    const string HOLIDAY_FOUND = "Holiday Found";
}
namespace BasicDate
{
    const int BASE_YEAR = 1404;
    const int BASE_MONTH = 1;
    const int BASE_DAY = 1;
}
namespace Time
{
    const int DAYS_IN_MONTH = 30;
    const int MONTHS_IN_YEAR = 12;
    const int DAYS_IN_YEAR = 360;
}
namespace WeekDay
{
    enum Type
    {
        FRIDAY = 0,
        SATURDAY = 1,
        SUNDAY = 2,
        MONDAY = 3,
        TUESDAY = 4,
        WEDNESDAY = 5,
        THURSDAY = 6,
    };
    const vector<string> NAME = {"Friday", "Saturday", "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday"};
}

#endif
