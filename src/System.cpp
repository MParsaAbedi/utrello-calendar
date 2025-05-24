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

void print(const string& message)
{
    cout << message << endl; 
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
        catch (const exception &e)
        {
            print(e.what());
        }
    }
}

void System::handleCommand(const Command &cmd)
{
    if (cmd.method == CommandInput::POST && cmd.type == Entity::SIGNUP)
    {
        handleSignup(cmd.args);
    }
    else if (cmd.method == CommandInput::POST && cmd.type == Entity::LOGIN)
    {
        handleLogin(cmd.args);
    }
    else if (cmd.method == CommandInput::POST && cmd.type == Entity::LOGOUT)
    {
        handleLogout();
    }

    else if (cmd.method == CommandInput::POST && cmd.type == Entity::TASK)
    {
        // createTask(cmd.args);
    }
    else
    {
        throw BadRequest();
    }
}
void System::handleSignup(const map<string, string> &args)
{
    if (!args.count("username") || !args.count("password"))
    {
        throw BadRequest();
    }

    const string &username = args.at("username");
    for (const auto &user : users)
    {
        if (user->getUsername() == username)
        {
            throw BadRequest();
        }
    }
    auto newUser = make_shared<User>(username, args.at("password"));
    users.push_back(newUser);
    currentUser = newUser;
    print(Message::OK);
}
void System::handleLogin(const map<string, string> &args)
{
    if (!args.count("username") || !args.count("password"))
        throw BadRequest();

    if (currentUser)
    {
        throw PermissionDenied();
    }
    string username = args.at("username");
    string password = args.at("password");
    for (const auto& user : users)
    {
        if (user->getUsername() == username)
        {
            if (user->checkPassword(password))
            {
                currentUser = user;
                print(Message::OK);
                return;
            }
            else
            {
                throw PermissionDenied();
            }
        }
    }
    throw NotFound();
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

// void System::createTask(const map<string, string> &args)
// {
//     if (currentUsername.empty())
//     {
//         throw PermissionDenied();
//     }

//     if (!args.count("date") || !args.count("time") || !args.count("title") || !args.count("description"))
//     {
//         throw BadRequest();
//     }

//     Date date = Date::makeDate(args.at("date"));
//     int hour = stoi(args.at("time"));
//     string title = args.at("title");
//     string description = args.at("description");

//     if (hour < 0 || hour >= 24)
//     {
//         throw BadRequest();
//     }

//     for (const auto &holiday : holidays)
//     {
//         if (*holiday == date)
//         {
//             throw HolidayFound();
//         }
//     }

//     cout << Message::OK << endl;
// }


