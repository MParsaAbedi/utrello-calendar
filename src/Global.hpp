#ifndef GLOBAL_HPP
#define GLOBAL_HPP

#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <istream>
#include <memory>
#include <string>
#include <stdexcept>
#include <map>
#include <algorithm>

using namespace std;

namespace TaskDeleteInput
{
    const string TASK_ID = "task_id";
}
namespace ReportInput
{
    const string FROM = "from";
    const string TO = "to";
    const string TYPE = "type";
}
namespace CommandInput
{
    const string POST = "POST";
    const string GET = "GET";
    const string PUT = "PUT";
    const string DELETE = "DELETE";
}
namespace Input
{
    const string TASK = "task";
    const string EVENT = "event";
    const string PERIODIC_EVENT = "periodic_event";
    const string LOGIN = "login";
    const string SIGNUP = "signup";
    const string LOGOUT = "logout";
    const string REPORT = "report";
    const string JOIN_EVENT = "join_event";
    const string CONFIRM_JOIN_EVENT = "confirm_join_event";
    const string REJECT_JOIN_EVENT = "reject_join_event";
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
namespace UserInfo
{
    const string USERNAME = "username";
    const string PASSWORD = "password";
}
namespace Time
{
    const int ONE_DAY = 1;
    const int ONE_HOUR = 1;
    const int HOURS_IN_DAY = 24;
    const int DAYS_IN_MONTH = 30;
    const int MONTHS_IN_YEAR = 12;
    const int DAYS_IN_YEAR = 360;
}
namespace WeekDay
{
    const vector<string> NAME = {"Friday", "Saturday", "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday"};
}
namespace Number
{
    const int ZERO = 0;
    const int ONE = 1;
    const int TWO = 2;
    const int THREE = 3;
    const int SEVEN = 7;
}
namespace Sign
{
    const string QUSSION = "?";
    const char DOUBLE_QUOTE = '"';
    const string SPACE = " ";
    const char COMMA = ',';
    const string EMPTY = "";
}
namespace EventInput
{
    const string DATE = "date";
    const string START_TIME = "start_time";
    const string DURATION = "duration";
    const string TITLE = "title";
    const string DESCRIPTION = "description";
    const string START_DATE = "start_date";
    const string END_DATE = "end_date";
    const string TYPE = "type";
    const string WEEK_DAYS = "week_days";
    const string DAY = "day";
}
namespace Periodic
{
    const string DAILY = "Daily";
    const string WEEKLY = "Weekly";
    const string MONTHLY = "Monthly";
}
namespace JoinEvent
{
    const string GUESTS = "guests";
    const string DATE = "date";
    const string START_TIME = "start_time";
    const string END_TIME = "end_time";
    const string TITLE = "title";
    const string DESCRIPTION = "description";
    const string INVITATION_ID = "invitation_id";
}
namespace TaskInput
{
    const string DATE = "date";
    const string TIME = "time";
    const string TITLE = "title";
    const string DESCRIPTION = "description";
}
namespace TypeOf
{
    const string TASK = "task";
    const string EVENT = "event";
    const string PERIODIC_EVENT = "periodic_event";
    const string JOIN_EVENT = "join_event";
}
namespace ReportPrint
{
    const string EVENT = "event ";
    const string PERIODIC_EVENT = "periodic_event ";
    const string TASK = "task ";
    const string JOIN_EVENT = "join_event ";
    const string ON = " on ";
    const string FROM = " from ";
    const string TO = " to ";
    const string FOR = " for ";
    const string HOURS = " hours";
    const string AT = " at ";
    const string COLON_QUOTE = ": \"";
    const string QUOTE = "\"";
    const string SPACE = " ";
    const string SLASH = "/";
    const string HOSTED_BY = " hosted by ";
    const string HYPHEN = " - ";
    const string SLASH_HYPHEN = "\" - ";
}

#endif
