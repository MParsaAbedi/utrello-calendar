#ifndef SYSTEM_HPP
#define SYSTEM_HPP

#include "Global.hpp"
#include "Date.hpp"

class System
{
public:
    System(const string &questionFile);

private:
    void loadHolidays(const string &holidayFile);
    vector<shared_ptr<Date>> holidays;
};

#endif