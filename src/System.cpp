#include "System.hpp"

void print(const string &message)
{
    cout << message << endl;
}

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
        getline(ss, days, Sign::COMMA);
        getline(ss, months, Sign::COMMA);
        getline(ss, years);
        int day = stoi(days);
        int month = stoi(months);
        int year = stoi(years);
        holidays.push_back(make_shared<Date>(year, month, day));
    }
}
void System::handleInput()
{
    string line;
    while (getline(cin, line))
    {
        if (line.empty())
            continue;
        try
        {
            LoadCommand loader(line);
            Command cmd = loader.getCommand();
            handleCommand(cmd);
        }
        catch (const ErrorMessage &exception)
        {
            print(exception.what());
        }
        catch (...)
        {
            print(Message::BAD_REQUEST);
        }
    }
}
void System::handleCommand(const Command &cmd)
{
    if (cmd.method == CommandInput::POST)
    {
        handlePostCommand(cmd);
    }
    else if (cmd.method == CommandInput::DELETE)
    {
        handleDeleteCommand(cmd);
    }
    else if (cmd.method == CommandInput::PUT)
    {
        handlePutCommand(cmd);
    }
    else if (cmd.method == CommandInput::GET)
    {
        handleGetCommand(cmd);
    }
    else
    {
        throw BadRequest();
    }
}
void System::handlePostCommand(const Command &cmd)
{
    cmd.type == Input::SIGNUP           ? (handleSignup(cmd.inputFields))
    : cmd.type == Input::LOGIN          ? (handleLogin(cmd.inputFields))
    : cmd.type == Input::LOGOUT         ? (handleLogout())
    : cmd.type == Input::EVENT          ? (handleCreateEvent(cmd.inputFields))
    : cmd.type == Input::PERIODIC_EVENT ? (handleCreatePeriodicEvent(cmd.inputFields))
    : cmd.type == Input::TASK           ? (handleCreateTask(cmd.inputFields))
    : cmd.type == Input::JOIN_EVENT     ? (handleJoinEvent(cmd.inputFields))
                                        : throw NotFound();
}
void System::handleJoinEvent(const map<string, string> &inputFields)
{
    
}
void System::handleDeleteCommand(const Command &cmd)
{
    cmd.type == Input::TASK ? handleDeleteTask(cmd.inputFields) : throw NotFound();
}
void System::handlePutCommand(const Command &cmd)
{
    cmd.type == Input::TASK ? handleEditTask(cmd.inputFields) : throw NotFound();
}

void System::handleGetCommand(const Command &cmd)
{
    cmd.type == Input::REPORT ? handleReport(cmd.inputFields) : throw NotFound();
}
void System::handleSignup(const map<string, string> &inputFields)
{
    if (currentUser != nullptr)
    {
        throw PermissionDenied();
    }
    vector<string> fileds = {UserInfo::USERNAME, UserInfo::PASSWORD};
    if (!checkFileds(inputFields, fileds))
    {
        throw BadRequest();
    }
    const string &username = inputFields.at(UserInfo::USERNAME);
    if (usernameExists(username))
    {
        throw BadRequest();
    }
    createAndSetCurrentUser(username, inputFields.at(UserInfo::PASSWORD));
    print(Message::OK);
}
bool System::checkFileds(const map<string, string> &inputFields, const vector<string> &fileds)
{
    for (const auto &field : fileds)
    {
        if (!inputFields.count(field))
        {
            return false;
        }
    }
    return true;
}

bool System::usernameExists(const string &username)
{
    for (const auto &user : users)
    {
        if (user->getUsername() == username)
        {
            return true;
        }
    }
    return false;
}

void System::createAndSetCurrentUser(const string &username, const string &password)
{
    shared_ptr<User> newUser = make_shared<User>(username, password);
    users.push_back(newUser);
    currentUser = newUser;
}
void System::handleLogin(const map<string, string> &inputFields)
{
    vector<string> fileds = {UserInfo::USERNAME, UserInfo::PASSWORD};
    if (!checkFileds(inputFields, fileds))
    {
        throw BadRequest();
    }
    if (currentUser)
    {
        throw PermissionDenied();
    }
    string username = inputFields.at(UserInfo::USERNAME);
    string password = inputFields.at(UserInfo::PASSWORD);
    shared_ptr<User> user = findUserByUsername(username);
    if (!user)
    {
        throw NotFound();
    }
    if (!user->checkPassword(password))
    {
        throw PermissionDenied();
    }
    currentUser = user;
    print(Message::OK);
}
shared_ptr<User> System::findUserByUsername(const string &username)
{
    for (const auto &user : users)
    {
        if (user->getUsername() == username)
        {
            return user;
        }
    }
    return nullptr;
}
void System::handleLogout()
{
    if (!currentUser)
    {
        throw PermissionDenied();
    }
    currentUser = nullptr;
    print(Message::OK);
}
bool System::hasEventOverlap(const shared_ptr<NormalEvent> &newEvent)
{
    for (const auto &existingEvent : currentUser->getEvents())
    {
        if (existingEvent->checkOverlap(*newEvent) || newEvent->checkOverlap(*existingEvent))
        {
            return true;
        }
    }
    return false;
}
void System::handleCreateEvent(const map<string, string> &inputFields)
{
    if (!currentUser)
    {
        throw PermissionDenied();
    }
    vector<string> fileds = {EventInput::DATE, EventInput::START_TIME, EventInput::DURATION, EventInput::TITLE};
    if (!checkFileds(inputFields, fileds))
    {
        throw BadRequest();
    }
    try
    {
        Date date = Date().makeDate(inputFields.at(EventInput::DATE));
        int startHour = stoi(inputFields.at(EventInput::START_TIME));
        int duration = stoi(inputFields.at(EventInput::DURATION));
        if (duration <= Number::ZERO || startHour < Number::ONE || startHour > Time::HOURS_IN_DAY)
        {
            throw BadRequest();
        }
        string title = inputFields.at(EventInput::TITLE);
        string description = inputFields.count(EventInput::DESCRIPTION) ? inputFields.at(EventInput::DESCRIPTION) : Sign::EMPTY;
        shared_ptr<NormalEvent> newEvent = make_shared<NormalEvent>(title, description, date, startHour, duration);
        if (hasEventOverlap(newEvent))
        {
            print(Message::OVERLAP);
            return;
        }
        if (this->isHoliday(date))
        {
            print(Message::HOLIDAY_FOUND);
            return;
        }
        currentUser->addEvent(newEvent);
        print(Message::OK);
    }
    catch (const ErrorMessage &exception)
    {
        print(exception.what());
    }
    catch (...)
    {
        print(Message::BAD_REQUEST);
    }
}
bool System::occursOnThisDay(const PeriodicEvent *periodic, const Date &date)
{
    switch (periodic->getType())
    {
    case PeriodicEvent::DAILY:
        return true;
    case PeriodicEvent::WEEKLY:
    {
        string weekDayName = WeekDay::NAME[date.getWeekday()];
        for (const auto &weekday : periodic->getWeekDays())
        {
            if (weekday == weekDayName)
            {
                return true;
            }
        }
        return false;
    }
    case PeriodicEvent::MONTHLY:
        return date.getDay() == periodic->getMonthDay();
    }
    return false;
}

bool System::hasOverlapWithExisting(const User *user, const string &title, const string &description, const Date &date, int startHour, int duration)
{
    shared_ptr<NormalEvent> tempNormal = make_shared<NormalEvent>(title, description, date, startHour, duration);
    for (const auto &existingEvent : user->getEvents())
    {
        if (existingEvent->checkOverlap(*tempNormal) || tempNormal->checkOverlap(*existingEvent))
        {
            return true;
        }
    }
    return false;
}
void System::handleCreatePeriodicEvent(const map<string, string> &inputFields)
{
    if (!currentUser)
    {
        throw PermissionDenied();
    }
    vector<string> fileds = {EventInput::START_DATE, EventInput::END_DATE, EventInput::START_TIME,
                             EventInput::DURATION, EventInput::TITLE, EventInput::TYPE};
    if (!checkFileds(inputFields, fileds))
    {
        throw BadRequest();
    }
    try
    {
        shared_ptr<PeriodicEvent> newEvent = buildPeriodicEventFromInput(inputFields);
        Date startDate = newEvent->getStartDate();
        Date endDate = newEvent->getEndDate();
        int startHour = newEvent->getStartHour();
        int duration = newEvent->getDuration();
        string title = newEvent->getTitle();
        string description = newEvent->getDescription();

        bool foundHoliday = false;
        for (Date current = startDate; !(current > endDate); current = current.nextDay())
        {
            if (!occursOnThisDay(newEvent.get(), current))
            {
                continue;
            }
            if (hasOverlapWithExisting(currentUser.get(), title, description, current, startHour, duration))
            {
                print(Message::OVERLAP);
                return;
            }
            if (this->isHoliday(current))
            {
                foundHoliday = true;
            }
        }
        currentUser->addEvent(newEvent);
        if (foundHoliday)
        {
            print(Message::HOLIDAY_FOUND);
        }
        else
        {
            print(Message::OK);
        }
    }
    catch (const ErrorMessage &exception)
    {
        print(exception.what());
    }
    catch (...)
    {
        print(Message::BAD_REQUEST);
    }
}

shared_ptr<PeriodicEvent> System::buildPeriodicEventFromInput(const map<string, string> &inputFields)
{
    Date startDate = Date().makeDate(inputFields.at(EventInput::START_DATE));
    Date endDate = Date().makeDate(inputFields.at(EventInput::END_DATE));
    int startHour = stoi(inputFields.at(EventInput::START_TIME));
    int duration = stoi(inputFields.at(EventInput::DURATION));
    string title = inputFields.at(EventInput::TITLE);
    string description = inputFields.count(EventInput::DESCRIPTION) ? inputFields.at(EventInput::DESCRIPTION) : Sign::EMPTY;
    string type = inputFields.at(EventInput::TYPE);

    if (type == Periodic::DAILY)
    {
        return createDailyEvent(title, description, startDate, endDate, startHour, duration);
    }
    else if (type == Periodic::WEEKLY)
    {
        return createWeeklyEvent(inputFields, title, description, startDate, endDate, startHour, duration);
    }
    else if (type == Periodic::MONTHLY)
    {
        return createMonthlyEvent(inputFields, title, description, startDate, endDate, startHour, duration);
    }
    else
    {
        throw BadRequest();
    }
}

shared_ptr<PeriodicEvent> System::createDailyEvent(const string &title, const string &description, const Date &startDate,
                                                   const Date &endDate, int startHour, int duration)
{
    return make_shared<PeriodicEvent>(title, description, startDate, endDate, startHour, duration);
}

shared_ptr<PeriodicEvent> System::createWeeklyEvent(const map<string, string> &inputFields, const string &title, const string &description,
                                                    const Date &startDate, const Date &endDate, int startHour, int duration)
{
    if (!inputFields.count(EventInput::WEEK_DAYS))
        throw BadRequest();

    vector<string> weekDays;
    stringstream ss(inputFields.at(EventInput::WEEK_DAYS));
    string day;
    while (getline(ss, day, Sign::COMMA))
        weekDays.push_back(day);

    if (weekDays.empty())
        throw BadRequest();

    return make_shared<PeriodicEvent>(title, description, startDate, endDate, startHour, duration, weekDays);
}

shared_ptr<PeriodicEvent> System::createMonthlyEvent(const map<string, string> &inputFields, const string &title, const string &description,
                                                     const Date &startDate, const Date &endDate, int startHour, int duration)
{
    if (!inputFields.count(EventInput::DAY))
        throw BadRequest();

    int monthDay = stoi(inputFields.at(EventInput::DAY));
    if (monthDay < Time::ONE_DAY || monthDay > Time::DAYS_IN_MONTH)
        throw BadRequest();

    return make_shared<PeriodicEvent>(title, description, startDate, endDate, startHour, duration, monthDay);
}

bool System::isHoliday(const Date &date) const
{
    for (const auto &holiday : holidays)
    {
        if (holiday->getYear() == date.getYear() &&
            holiday->getMonth() == date.getMonth() &&
            holiday->getDay() == date.getDay())
        {
            return true;
        }
    }
    return false;
}

void System::handleCreateTask(const map<string, string> &inputFields)
{
    if (!currentUser)
    {
        throw PermissionDenied();
    }
    if (!inputFields.count(TaskInput::DATE) || !inputFields.count(TaskInput::TIME) || !inputFields.count(TaskInput::TITLE))
    {
        throw BadRequest();
    }
    try
    {
        Date date = Date().makeDate(inputFields.at(TaskInput::DATE));
        int hour = stoi(inputFields.at(TaskInput::TIME));
        if (hour < Time::ONE_HOUR || hour > Time::HOURS_IN_DAY)
        {
            throw BadRequest();
        }
        string title = inputFields.at(TaskInput::TITLE);
        string description = inputFields.count(TaskInput::DESCRIPTION) ? inputFields.at(TaskInput::DESCRIPTION) : Sign::EMPTY;
        currentUser->addTask(title, description, date, hour);
        print(Message::OK);
    }
    catch (const ErrorMessage &exception)
    {
        print(exception.what());
    }
    catch (...)
    {
        print(Message::BAD_REQUEST);
    }
}

void System::handleDeleteTask(const map<string, string> &inputFields)
{
    if (!currentUser)
    {
        throw PermissionDenied();
    }
    if (!inputFields.count(TaskDeleteInput::TASK_ID))
    {
        throw BadRequest();
    }
    int taskId;
    try
    {
        taskId = stoi(inputFields.at(TaskDeleteInput::TASK_ID));
    }
    catch (...)
    {
        throw BadRequest();
    }
    if (taskId <= Number::ZERO)
    {
        throw BadRequest();
    }
    if (!currentUser->removeTask(taskId))
    {
        print(Message::NOT_FOUND);
        return;
    }
    print(Message::OK);
}

void System::handleEditTask(const map<string, string> &inputFields)
{
    if (!currentUser)
    {
        throw PermissionDenied();
    }
    if (!inputFields.count(TaskDeleteInput::TASK_ID))
    {
        throw BadRequest();
    }
    int taskId;
    try
    {
        taskId = stoi(inputFields.at(TaskDeleteInput::TASK_ID));
    }
    catch (...)
    {
        throw BadRequest();
    }
    bool hasField = false;
    for (auto key : {TaskInput::TITLE, TaskInput::DESCRIPTION, TaskInput::DATE, TaskInput::TIME})
        if (inputFields.count(key))
        {
            hasField = true;
        }
    if (!hasField)
    {
        throw BadRequest();
    }
    try
    {
        if (!currentUser->editTask(taskId, inputFields))
        {
            print(Message::NOT_FOUND);
            return;
        }
        print(Message::OK);
    }
    catch (const ErrorMessage &exception)
    {
        print(exception.what());
    }
    catch (...)
    {
        print(Message::BAD_REQUEST);
    }
}

void System::printReportItems(const vector<ReportItem> &items)
{
    if (items.empty())
    {
        print(Message::EMPTY);
        return;
    }
    for (const auto &it : items)
    {
        if (it.type == TypeOf::EVENT)
        {
            printEvent(it);
        }
        else if (it.type == TypeOf::PERIODIC_EVENT)
        {
            printPeriodicEvent(it);
        }
        else if (it.type == TypeOf::TASK)
        {
            printTask(it);
        }
    }
}
void System::printEvent(const ReportItem &it)
{
    ostringstream outPut;
    outPut << ReportPrint::EVENT << ReportPrint::QUOTE << it.title << ReportPrint::QUOTE << ReportPrint::ON
           << setfill('0') << setw(4) << it.date.getYear() << ReportPrint::SLASH
           << setw(2) << it.date.getMonth() << ReportPrint::SLASH
           << setw(2) << it.date.getDay()
           << ReportPrint::FROM << it.hour
           << ReportPrint::FOR << it.duration << ReportPrint::HOURS;

    if (!it.description.empty())
    {
        outPut << ReportPrint::COLON_QUOTE << it.description << ReportPrint::QUOTE;
    }
    print(outPut.str());
}

void System::printPeriodicEvent(const ReportItem &it)
{
    ostringstream outPut;
    outPut << ReportPrint::PERIODIC_EVENT << ReportPrint::QUOTE << it.title << ReportPrint::QUOTE << ReportPrint::ON
           << setfill('0') << setw(4) << it.date.getYear() << ReportPrint::SLASH
           << setw(2) << it.date.getMonth() << ReportPrint::SLASH
           << setw(2) << it.date.getDay()
           << ReportPrint::FROM << it.hour
           << ReportPrint::FOR << it.duration << ReportPrint::HOURS
           << ReportPrint::SPACE << it.periodicType;

    if (!it.description.empty())
    {
        outPut << ReportPrint::COLON_QUOTE << it.description << ReportPrint::QUOTE;
    }

    print(outPut.str());
}

void System::printTask(const ReportItem &it)
{
    ostringstream outPut;
    outPut << ReportPrint::TASK << ReportPrint::QUOTE << it.title << ReportPrint::QUOTE << ReportPrint::ON
           << setfill('0') << setw(4) << it.date.getYear() << ReportPrint::SLASH
           << setw(2) << it.date.getMonth() << ReportPrint::SLASH
           << setw(2) << it.date.getDay()
           << ReportPrint::AT << it.hour;

    if (!it.description.empty())
    {
        outPut << ReportPrint::COLON_QUOTE << it.description << ReportPrint::QUOTE;
    }

    print(outPut.str());
}

vector<ReportItem> System::collectPeriodicEvents(const User &user, const Date &startDate, const Date &endDate, const string &filterType, const System *system)
{
    vector<ReportItem> items;
    if (!filterType.empty() && filterType != Input::PERIODIC_EVENT)
    {
        return items;
    }
    for (const auto &event : user.getEvents())
    {
        auto periodic = dynamic_cast<PeriodicEvent *>(event.get());
        if (!periodic)
        {
            continue;
        }
        string periodicTypeStr;
        switch (periodic->getType())
        {
        case PeriodicEvent::DAILY:
            periodicTypeStr = Periodic::DAILY;
            break;
        case PeriodicEvent::WEEKLY:
            periodicTypeStr = Periodic::WEEKLY;
            break;
        case PeriodicEvent::MONTHLY:
            periodicTypeStr = Periodic::MONTHLY;
            break;
        }
        for (Date currentDate = periodic->getStartDate(); !(currentDate > periodic->getEndDate()); currentDate = currentDate.nextDay())
        {
            if (currentDate < startDate || currentDate > endDate)
            {
                continue;
            }
            if (system->isHoliday(currentDate))
            {
                continue;
            }
            if (occursOnThisDay(periodic, currentDate))
            {
                items.push_back({currentDate, periodic->getStartHour(), Number::ZERO, periodic->getId(), TypeOf::PERIODIC_EVENT, periodic->getTitle(), periodic->getDescription(), periodic->getDuration(), periodicTypeStr});
            }
        }
    }
    return items;
}

vector<ReportItem> collectNormalEvents(const User &user, const Date &startDate, const Date &endDate, const string &filterType)
{
    vector<ReportItem> items;
    if (filterType.empty() || filterType == Input::EVENT)
    {
        for (const auto &event : user.getEvents())
        {
            auto normal = dynamic_cast<NormalEvent *>(event.get());
            if (normal)
            {
                Date date = normal->getDate();
                if (!(date < startDate || date > endDate))
                {
                    items.push_back({date, normal->getStartHour(), Number::ONE, normal->getId(), TypeOf::EVENT, normal->getTitle(), normal->getDescription(), normal->getDuration(), Sign::EMPTY});
                }
            }
        }
    }
    return items;
}

vector<ReportItem> collectTasks(const User &user, const Date &startDate, const Date &endDate, const string &filterType)
{
    vector<ReportItem> items;
    if (filterType.empty() || filterType == Input::TASK)
    {
        for (const auto &task : user.getTasks())
        {
            Date date = task->getDate();
            if (!(date < startDate || date > endDate))
            {
                items.push_back({date, task->getHour(), Number::TWO, task->getId(), TypeOf::TASK, task->getTitle(), task->getDescription(), Number::ZERO, Sign::EMPTY});
            }
        }
    }
    return items;
}

void System::sortItems(vector<ReportItem> &items)
{
    sort(items.begin(), items.end(), [](const ReportItem &a, const ReportItem &b)
         {if (!(a.date == b.date)) { return a.date < b.date; }
        if (a.hour != b.hour) { return a.hour < b.hour; }
        if (a.typePriority != b.typePriority) { return a.typePriority < b.typePriority; }
        return a.id < b.id; });
}
void System::handleReport(const map<string, string> &inputFields)
{
    if (!currentUser)
    {
        throw PermissionDenied();
    }
    if (!inputFields.count(ReportInput::TO))
    {
        throw BadRequest();
    }
    if (inputFields.count(ReportInput::TYPE))
    {
        string type = inputFields.at(ReportInput::TYPE);
        if (type != Input::EVENT && type != Input::PERIODIC_EVENT && type != Input::TASK)
        {
            throw BadRequest();
        }
    }
    Date startDate = inputFields.count(ReportInput::FROM) ? Date().makeDate(inputFields.at(ReportInput::FROM)) : Date();
    Date endDate = Date().makeDate(inputFields.at(ReportInput::TO));
    string filterType = inputFields.count(ReportInput::TYPE) ? inputFields.at(ReportInput::TYPE) : Sign::EMPTY;
    vector<ReportItem> items;
    vector<ReportItem> normalItems = collectNormalEvents(*currentUser, startDate, endDate, filterType);
    vector<ReportItem> periodicItems = collectPeriodicEvents(*currentUser, startDate, endDate, filterType, this);
    vector<ReportItem> taskItems = collectTasks(*currentUser, startDate, endDate, filterType);
    items.insert(items.end(), normalItems.begin(), normalItems.end());
    items.insert(items.end(), periodicItems.begin(), periodicItems.end());
    items.insert(items.end(), taskItems.begin(), taskItems.end());
    sortItems(items);
    printReportItems(items);
}
