#include "System.hpp"

System::System(const string &holidayFile)
{
    loadHolidays(holidayFile);
}


void System::loadHolidays(const string &holidayFile)
{
    string line;
    ifstream file(holidayFile);
    getline(file, line);
    while (getline(file, line)) 
    {
        istringstream ss(line);
        string days, months, years;
        getline(ss, days, ',');
        getline(ss, months, ',');
        getline(ss, years);
        int day = stoi(days);
        int month = stoi(months);
        int year = stoi(years);
        holidays.push_back(make_shared<Date>(year, month, day));
    }
}