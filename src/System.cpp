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
    cmd.type == Input::SIGNUP               ? (handleSignup(cmd.inputFields))
    : cmd.type == Input::LOGIN              ? (handleLogin(cmd.inputFields))
    : cmd.type == Input::LOGOUT             ? (handleLogout())
    : cmd.type == Input::EVENT              ? (handleCreateEvent(cmd.inputFields))
    : cmd.type == Input::PERIODIC_EVENT     ? (handleCreatePeriodicEvent(cmd.inputFields))
    : cmd.type == Input::TASK               ? (handleCreateTask(cmd.inputFields))
    : cmd.type == Input::JOIN_EVENT         ? (handleSharedEvent(cmd.inputFields))
    : cmd.type == Input::CONFIRM_JOIN_EVENT ? (handleConfirmSharedEvent(cmd.inputFields))
    : cmd.type == Input::REJECT_JOIN_EVENT  ? (handleRejectSharedEvent(cmd.inputFields))
                                            : throw NotFound();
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
    cmd.type == Input::REPORT       ? handleReport(cmd.inputFields)
    : cmd.type == Input::JOIN_EVENT ? handleViewSharedEvents()
                                    : throw NotFound();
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

void System::checkLogin()
{
    if (!currentUser)
    {
        throw PermissionDenied();
    }
}

void System::handleCreateEvent(const map<string, string> &inputFields)
{
    checkLogin();
    vector<string> requiredFields = {EventInput::DATE, EventInput::START_TIME, EventInput::DURATION, EventInput::TITLE};
    if (!checkFileds(inputFields, requiredFields))
    {
        throw BadRequest();
    }
    try
    {
        shared_ptr<NormalEvent> newEvent = buildNormalEvent(inputFields);
        if (hasEventOverlap(newEvent))
        {
            print(Message::OVERLAP);
            return;
        }
        if (this->isHoliday(newEvent->getDate()))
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

shared_ptr<NormalEvent> System::buildNormalEvent(const map<string, string> &inputFields)
{
    Date date = Date().makeDate(inputFields.at(EventInput::DATE));
    int startHour = stoi(inputFields.at(EventInput::START_TIME));
    int duration = stoi(inputFields.at(EventInput::DURATION));
    if (duration <= Number::ZERO || startHour < Number::ZERO || startHour > Time::HOURS_IN_DAY)
    {
        throw BadRequest();
    }
    string title = inputFields.at(EventInput::TITLE);
    string description = inputFields.count(EventInput::DESCRIPTION) ? inputFields.at(EventInput::DESCRIPTION) : Sign::EMPTY;
    return make_shared<NormalEvent>(title, description, date, startHour, duration);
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
    checkLogin();
    vector<string> requiredFields = {EventInput::START_DATE, EventInput::END_DATE, EventInput::START_TIME,
                                     EventInput::DURATION, EventInput::TITLE, EventInput::TYPE};
    if (!checkFileds(inputFields, requiredFields))
    {
        throw BadRequest();
    }
    try
    {
        shared_ptr<PeriodicEvent> newEvent = buildPeriodicEventFromInput(inputFields);
        if (checkPeriodicEvent(newEvent))
        {
            print(Message::OVERLAP);
            return;
        }
        currentUser->addEvent(newEvent);

        if (hasHolidayInPeriodicEvent(newEvent))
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

bool System::checkPeriodicEvent(const shared_ptr<PeriodicEvent> &event)
{
    Date startDate = event->getStartDate();
    Date endDate = event->getEndDate();
    int startHour = event->getStartHour();
    int duration = event->getDuration();
    string title = event->getTitle();
    string description = event->getDescription();
    for (Date current = startDate; !(current > endDate); current = current.nextDay())
    {
        if (!occursOnThisDay(event.get(), current))
        {
            continue;
        }
        if (hasOverlapWithExisting(currentUser.get(), title, description, current, startHour, duration))
        {
            return true;
        }
    }
    return false;
}

bool System::hasHolidayInPeriodicEvent(const shared_ptr<PeriodicEvent> &event)
{
    Date startDate = event->getStartDate();
    Date endDate = event->getEndDate();
    for (Date current = startDate; !(current > endDate); current = current.nextDay())
    {
        if (!occursOnThisDay(event.get(), current))
        {
            continue;
        }
        if (this->isHoliday(current))
        {
            return true;
        }
    }
    return false;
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

bool System::checkWeekDay(vector<string> weekDays)
{
    int count = 0;
    for (auto day : weekDays)
    {
        for (auto trueDay : WeekDay::NAME)
        {
            if (day == trueDay)
            {
                count++;
            }
        }
    }
    return count;
}

shared_ptr<PeriodicEvent> System::createWeeklyEvent(const map<string, string> &inputFields, const string &title, const string &description,
                                                    const Date &startDate, const Date &endDate, int startHour, int duration)
{
    if (!inputFields.count(EventInput::WEEK_DAYS))
    {
        throw BadRequest();
    }
    vector<string> weekDays;
    stringstream ss(inputFields.at(EventInput::WEEK_DAYS));
    string day;
    while (getline(ss, day, Sign::COMMA))
    {
        weekDays.push_back(day);
    }
    if (weekDays.empty() || !checkWeekDay(weekDays))
    {
        throw BadRequest();
    }
    return make_shared<PeriodicEvent>(title, description, startDate, endDate, startHour, duration, weekDays);
}

shared_ptr<PeriodicEvent> System::createMonthlyEvent(const map<string, string> &inputFields, const string &title, const string &description,
                                                     const Date &startDate, const Date &endDate, int startHour, int duration)
{
    if (!inputFields.count(EventInput::DAY))
    {
        throw BadRequest();
    }
    int monthDay = stoi(inputFields.at(EventInput::DAY));
    if (monthDay < Time::ONE_DAY || monthDay > Time::DAYS_IN_MONTH)
    {
        throw BadRequest();
    }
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
        if (hour < Number::ZERO || hour >= Time::HOURS_IN_DAY)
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
    checkLogin();

    int taskId = extractTaskId(inputFields);
    validateEditTaskFields(inputFields);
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

int System::extractTaskId(const map<string, string> &inputFields)
{
    if (!inputFields.count(TaskDeleteInput::TASK_ID))
    {
        throw BadRequest();
    }
    try
    {
        return stoi(inputFields.at(TaskDeleteInput::TASK_ID));
    }
    catch (...)
    {
        throw BadRequest();
    }
}

void System::validateEditTaskFields(const map<string, string> &inputFields)
{
    for (const auto &key : {TaskInput::TITLE, TaskInput::DESCRIPTION, TaskInput::DATE, TaskInput::TIME})
    {
        if (inputFields.count(key))
        {
            return;
        }
    }
    throw BadRequest();
}
shared_ptr<SharedEvent> System::createSharedEvent(const map<string, string> &inputFields)
{
    vector<string> guests = makeGuests(inputFields.at(JoinEvent::GUESTS));
    Date date = Date().makeDate(inputFields.at(JoinEvent::DATE));
    int startHour = stoi(inputFields.at(JoinEvent::START_TIME));
    int endHour = stoi(inputFields.at(JoinEvent::END_TIME));
    string title = inputFields.at(JoinEvent::TITLE);
    string description = inputFields.count(JoinEvent::DESCRIPTION) ? inputFields.at(JoinEvent::DESCRIPTION) : Sign::EMPTY;
    if (startHour < Number::ZERO || startHour > Time::HOURS_IN_DAY - 1 || endHour < Number::ONE ||
        endHour > Time::HOURS_IN_DAY || startHour >= endHour)
    {
        throw BadRequest();
    }
    nextSharedEventId++;
    auto newEvent = make_shared<SharedEvent>(title, description, date,
                                             startHour, endHour, guests, nextSharedEventId);
    newEvent->setHostUsername(currentUser->getUsername());
    return newEvent;
}

void System::handleSharedEvent(const map<string, string> &inputFields)
{
    checkLogin();
    vector<string> requiredFields = {JoinEvent::GUESTS, JoinEvent::DATE, JoinEvent::START_TIME, JoinEvent::END_TIME, JoinEvent::TITLE};
    if (!checkFileds(inputFields, requiredFields))
    {
        throw BadRequest();
    }
    try
    {
        auto newEvent = createSharedEvent(inputFields);
        if (isHoliday(newEvent->getDate()))
        {
            nextSharedEventId--;
            print(Message::HOLIDAY_FOUND);
            return;
        }
        bool hasOverlap = hasSharedEventOverlap(newEvent, currentUser->getUsername());
        if (hasOverlap)
        {
            nextSharedEventId--;
            print(Message::OVERLAP);
            return;
        }
        addPendingSharedEventToGuests(newEvent, newEvent->getGuests());
        print(Message::OK);
    }
    catch (const ErrorMessage &e)
    {
        throw;
    }
    catch (...)
    {
        throw BadRequest();
    }
}

bool System::hasSharedEventOverlap(const shared_ptr<SharedEvent> &newEvent, const string &username)
{
    shared_ptr<User> user = findUserByUsername(username);
    if (!user)
    {
        return false;
    }
    return hasSharedEventOverlapWithNormalEvents(newEvent, user) || hasSharedEventOverlapWithPeriodicEvents(newEvent, user) || hasSharedEventOverlapWithSharedEvents(newEvent, user);
}

bool System::hasSharedEventOverlapWithNormalEvents(const shared_ptr<SharedEvent> &newEvent, const shared_ptr<User> &user)
{
    for (const auto &event : user->getEvents())
    {
        auto normalEvent = dynamic_cast<NormalEvent *>(event.get());
        if (normalEvent && normalEvent->getDate() == newEvent->getDate())
        {
            if (!(newEvent->getEndHour() <= normalEvent->getStartHour() ||
                  newEvent->getStartHour() >= normalEvent->getStartHour() + normalEvent->getDuration()))
            {
                return true;
            }
        }
    }
    return false;
}

bool System::hasSharedEventOverlapWithPeriodicEvents(const shared_ptr<SharedEvent> &newEvent, const shared_ptr<User> &user)
{
    for (const auto &event : user->getEvents())
    {
        auto periodic = dynamic_cast<PeriodicEvent *>(event.get());
        if (periodic)
        {
            for (Date currentDate = periodic->getStartDate();
                 !(currentDate > periodic->getEndDate());
                 currentDate = currentDate.nextDay())
            {
                if (currentDate == newEvent->getDate() &&
                    occursOnThisDay(periodic, currentDate))
                {
                    if (!(newEvent->getEndHour() <= periodic->getStartHour() ||
                          newEvent->getStartHour() >= periodic->getStartHour() + periodic->getDuration()))
                    {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool System::hasSharedEventOverlapWithSharedEvents(const shared_ptr<SharedEvent> &newEvent, const shared_ptr<User> &user)
{
    for (const auto &event : user->getEvents())
    {
        auto sharedEvent = dynamic_pointer_cast<SharedEvent>(event);
        if (sharedEvent && newEvent->checkOverlap(*sharedEvent))
        {
            return true;
        }
    }
    return false;
}

void System::addPendingSharedEventToGuests(const shared_ptr<SharedEvent> &event, const vector<string> &guests)
{
    for (const auto &guestName : guests)
    {
        auto guest = findUserByUsername(guestName);
        if (guest)
        {
            guest->addPendingSharedEvent(event);
        }
    }
}

vector<string> System::makeGuests(const string &guestsStr)
{
    vector<string> guests;
    istringstream ss(guestsStr);
    string guest;
    while (getline(ss, guest, Sign::COMMA))
    {
        if (guest == currentUser->getUsername())
        {
            throw BadRequest();
        }
        if (!findUserByUsername(guest))
        {
            throw NotFound();
        }
        guests.push_back(guest);
    }
    if (guests.empty())
    {
        throw BadRequest();
    }
    return guests;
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
        else if (it.type == TypeOf::JOIN_EVENT)
        {
            printSharedEvent(it);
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

void System::printSharedEvent(const ReportItem &it)
{
    ostringstream outPut;
    outPut << ReportPrint::JOIN_EVENT << ReportPrint::QUOTE << it.title << ReportPrint::QUOTE << ReportPrint::ON
           << setfill('0') << setw(4) << it.date.getYear() << ReportPrint::SLASH
           << setw(2) << it.date.getMonth() << ReportPrint::SLASH
           << setw(2) << it.date.getDay()
           << ReportPrint::FROM << it.hour
           << ReportPrint::TO << (it.hour + it.duration)
           << ReportPrint::HOSTED_BY << ReportPrint::QUOTE << it.periodicType << ReportPrint::QUOTE;
    if (!it.description.empty())
    {
        outPut << ReportPrint::COLON_QUOTE << it.description << ReportPrint::QUOTE;
    }
    print(outPut.str());
}

vector<ReportItem> System::collectPeriodicEvents(const User &user, const Date &startDate, const Date &endDate, const string &filterType, const System *system)
{
    vector<ReportItem> items;
    if (!cheackEmpty(filterType))
    {
        return items;
    }
    for (const auto &event : user.getEvents())
    {
        PeriodicEvent *periodic = dynamic_cast<PeriodicEvent *>(event.get());
        if (!periodic)
        {
            continue;
        }
        string periodicTypeStr = getPeriodicTypeString(periodic->getType());
        addOccurrencesToReport(periodic, startDate, endDate, system, periodicTypeStr, items);
    }

    return items;
}

bool System::cheackEmpty(const string &filterType) const
{
    return filterType.empty() || filterType == TypeOf::PERIODIC_EVENT;
}

string System::getPeriodicTypeString(PeriodicEvent::Type type) const
{
    switch (type)
    {
    case PeriodicEvent::DAILY:
        return Periodic::DAILY;
    case PeriodicEvent::WEEKLY:
        return Periodic::WEEKLY;
    case PeriodicEvent::MONTHLY:
        return Periodic::MONTHLY;
    }
    return Sign::EMPTY;
}

void System::addOccurrencesToReport(const PeriodicEvent *event, const Date &startDate, const Date &endDate,
                                    const System *system, const string &periodicTypeStr, vector<ReportItem> &items)
{
    for (Date currentDate = event->getStartDate(); !(currentDate > event->getEndDate()); currentDate = currentDate.nextDay())
    {
        if (currentDate < startDate || currentDate > endDate)
        {
            continue;
        }
        if (system->isHoliday(currentDate))
        {
            continue;
        }
        if (occursOnThisDay(event, currentDate))
        {
            items.push_back({currentDate, event->getStartHour(), Number::ONE, event->getId(),
                             TypeOf::PERIODIC_EVENT, event->getTitle(), event->getDescription(), event->getDuration(), periodicTypeStr});
        }
    }
}

vector<ReportItem> System::collectNormalEvents(const User &user, const Date &startDate, const Date &endDate, const string &filterType)
{
    vector<ReportItem> items;
    if (filterType.empty() || filterType == TypeOf::EVENT)
    {
        for (const auto &event : user.getEvents())
        {
            auto normal = dynamic_cast<NormalEvent *>(event.get());
            if (normal)
            {
                Date date = normal->getDate();
                if (!(date < startDate || date > endDate))
                {
                    items.push_back({date, normal->getStartHour(), Number::TWO, normal->getId(), TypeOf::EVENT, normal->getTitle(), normal->getDescription(), normal->getDuration(), Sign::EMPTY});
                }
            }
        }
    }
    return items;
}

vector<ReportItem> System::collectTasks(const User &user, const Date &startDate, const Date &endDate, const string &filterType)
{
    vector<ReportItem> items;
    if (filterType.empty() || filterType == TypeOf::TASK)
    {
        for (const auto &task : user.getTasks())
        {
            Date date = task->getDate();
            if (!(date < startDate || date > endDate))
            {
                items.push_back({date, task->getHour(), Number::THREE, task->getId(), TypeOf::TASK, task->getTitle(), task->getDescription(), Number::ZERO, Sign::EMPTY});
            }
        }
    }
    return items;
}

vector<ReportItem> System::collectSharedEvent(const User &user, const Date &startDate, const Date &endDate, const string &filterType)
{
    vector<ReportItem> items;
    if (filterType.empty() || filterType == TypeOf::JOIN_EVENT)
    {
        for (const auto &event : user.getEvents())
        {
            auto sharedEvent = dynamic_pointer_cast<SharedEvent>(event);
            if (sharedEvent)
            {
                Date date = sharedEvent->getDate();
                if (!(date < startDate || date > endDate))
                {
                    items.push_back({date, sharedEvent->getStartHour(), Number::ZERO, sharedEvent->getId(),
                                     TypeOf::JOIN_EVENT, sharedEvent->getTitle(), sharedEvent->getDescription(),
                                     sharedEvent->getEndHour() - sharedEvent->getStartHour(), sharedEvent->getHostUsername()});
                }
            }
        }
    }
    return items;
}

void System::handleViewSharedEvents()
{
    checkLogin();
    auto joinEvents = collectPendingSharedEventForCurrentUser();
    printPendingSharedEvent(joinEvents);
}

vector<shared_ptr<SharedEvent>> System::collectPendingSharedEventForCurrentUser()
{
    const auto &pendingEvents = currentUser->getPendingSharedEvent();
    vector<shared_ptr<SharedEvent>> sharedEvents;
    for (const auto &event : pendingEvents)
    {
        if (auto sharedEvent = dynamic_pointer_cast<SharedEvent>(event))
        {
            sharedEvents.push_back(sharedEvent);
        }
    }
    return sharedEvents;
}
void System::printPendingSharedEvent(const vector<shared_ptr<SharedEvent>> &joinEvents)
{
    if (joinEvents.empty())
    {
        print(Message::EMPTY);
        return;
    }
    vector<shared_ptr<SharedEvent>> sortedEvents = joinEvents;
    sort(sortedEvents.begin(), sortedEvents.end(),
         [](const auto &a, const auto &b)
         { return a->getId() < b->getId(); });
    for (const auto &event : sortedEvents)
    {
        ostringstream output;
        output << event->getId() << ReportPrint::COLON_QUOTE << event->getTitle() << ReportPrint::SLASH_HYPHEN
               << setfill('0') << setw(4) << event->getDate().getYear() << ReportPrint::SLASH
               << setw(2) << event->getDate().getMonth() << ReportPrint::SLASH
               << setw(2) << event->getDate().getDay() << ReportPrint::HYPHEN
               << event->getStartHour() << ReportPrint::HYPHEN
               << event->getEndHour();
        print(output.str());
    }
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
    checkReportPermissions(inputFields);
    Date startDate = getStartDate(inputFields);
    Date endDate = Date().makeDate(inputFields.at(ReportInput::TO));
    string filterType = getFilterType(inputFields);
    vector<ReportItem> items = collectAllReportItems(startDate, endDate, filterType);
    sortItems(items);
    printReportItems(items);
}

void System::checkReportPermissions(const map<string, string> &inputFields)
{
    checkLogin();
    if (!inputFields.count(ReportInput::TO))
    {
        throw BadRequest();
    }
    if (inputFields.count(ReportInput::TYPE))
    {
        string type = inputFields.at(ReportInput::TYPE);
        if (type != Input::EVENT && type != Input::PERIODIC_EVENT && type != Input::TASK && type != Input::JOIN_EVENT)
        {
            throw BadRequest();
        }
    }
}

Date System::getStartDate(const map<string, string> &inputFields)
{
    if (inputFields.count(ReportInput::FROM))
    {
        return Date().makeDate(inputFields.at(ReportInput::FROM));
    }
    return Date();
}

string System::getFilterType(const map<string, string> &inputFields)
{
    if (inputFields.count(ReportInput::TYPE))
    {
        return inputFields.at(ReportInput::TYPE);
    }
    return Sign::EMPTY;
}

vector<ReportItem> System::collectAllReportItems(const Date &startDate, const Date &endDate, const string &filterType)
{
    vector<ReportItem> items;
    vector<ReportItem> normalItems = collectNormalEvents(*currentUser, startDate, endDate, filterType);
    vector<ReportItem> periodicItems = collectPeriodicEvents(*currentUser, startDate, endDate, filterType, this);
    vector<ReportItem> taskItems = collectTasks(*currentUser, startDate, endDate, filterType);
    vector<ReportItem> SharedItems = collectSharedEvent(*currentUser, startDate, endDate, filterType);
    items.insert(items.end(), SharedItems.begin(), SharedItems.end());
    items.insert(items.end(), normalItems.begin(), normalItems.end());
    items.insert(items.end(), periodicItems.begin(), periodicItems.end());
    items.insert(items.end(), taskItems.begin(), taskItems.end());
    return items;
}

shared_ptr<SharedEvent> System::findPendingSharedEventById(int eventId)
{
    checkLogin();
    const auto &pendingEvents = currentUser->getPendingSharedEvent();
    for (const auto &event : pendingEvents)
    {
        auto sharedEvent = dynamic_pointer_cast<SharedEvent>(event);
        if (sharedEvent && sharedEvent->getId() == eventId)
        {
            return sharedEvent;
        }
    }
    return nullptr;
}

void System::handleConfirmSharedEvent(const map<string, string> &inputFields)
{
    validateUserAndInput(inputFields, JoinEvent::INVITATION_ID);

    int eventId = parseInvitationId(inputFields);
    auto event = findPendingSharedEventById(eventId);
    if (!event)
    {
        throw NotFound();
    }
    if (hasSharedEventOverlap(event, currentUser->getUsername()))
    {
        print(Message::OVERLAP);
        return;
    }
    confirmSharedEventForCurrentUser(event);
    addEventToHostIfFirstConfirmation(event);
    print(Message::OK);
}

void System::handleRejectSharedEvent(const map<string, string> &inputFields)
{
    validateUserAndInput(inputFields, JoinEvent::INVITATION_ID);
    int eventId = parseInvitationId(inputFields);
    auto event = findPendingSharedEventById(eventId);
    if (!event)
    {
        throw NotFound();
    }
    currentUser->removePendingSharedEvent(eventId);
    removeSharedEventFromHostIfAllRejected(event);
    print(Message::OK);
}

void System::validateUserAndInput(const map<string, string> &inputFields, const string &requiredKey)
{
    checkLogin();
    if (!inputFields.count(requiredKey))
    {
        throw BadRequest();
    }
}

int System::parseInvitationId(const map<string, string> &inputFields)
{
    try
    {
        return stoi(inputFields.at(JoinEvent::INVITATION_ID));
    }
    catch (...)
    {
        throw BadRequest();
    }
}

void System::confirmSharedEventForCurrentUser(const shared_ptr<SharedEvent> &event)
{
    currentUser->addEvent(event);
    currentUser->removePendingSharedEvent(event->getId());
}

void System::addEventToHostIfFirstConfirmation(const shared_ptr<SharedEvent> &event)
{
    auto hostUser = findUserByUsername(event->getHostUsername());
    if (!hostUser)
    {
        return;
    }
    for (const auto &e : hostUser->getEvents())
    {
        auto shared = dynamic_pointer_cast<SharedEvent>(e);
        if (shared && shared->getId() == event->getId())
        {
            return;
        }
    }
    hostUser->addEvent(event);
}

void System::removeSharedEventFromHostIfAllRejected(const shared_ptr<SharedEvent> &event)
{
    auto hostUser = findUserByUsername(event->getHostUsername());
    if (!hostUser)
    {
        return;
    }
    for (const auto &guest : event->getGuests())
    {
        auto guestUser = findUserByUsername(guest);
        if (guestUser)
        {
            for (const auto &e : guestUser->getPendingSharedEvent())
            {
                auto shared = dynamic_pointer_cast<SharedEvent>(e);
                if (shared && shared->getId() == event->getId())
                {
                    return;
                }
            }
        }
    }
    hostUser->removeEventById(event->getId());
}
