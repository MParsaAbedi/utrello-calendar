#include "handlers.hpp"
#include <string>
#include <iostream>
#include <sstream>

Response *SignupHandler::callback(Request *req)
{
    Response *res = new Response();
    res->setHeader("Content-Type", "text/html");
    try
    {
        string username = req->getBodyParam("username");
        string password = req->getBodyParam("password");
        string cmd = "POST signup ? username \"" + username + "\" password \"" + password + "\"";
        istringstream iss(cmd);
        string line;
        getline(iss, line);
        LoadCommand loader(line);
        Command command = loader.getCommand();
        system->handleCommand(command);
        res = Response::redirect("/signup?ok=1");
        res->setSessionId(username);
    }
    catch (const exception &e)
    {
        string erro = e.what();
        for (size_t i = 0; i < erro.size(); ++i)
        {
            if (erro[i] == ' ')
            {
                erro[i] = '+';
            }
        }
        res = Response::redirect("/signup?error=" + erro);
    }
    return res;
}

Response *LogoutHandler::callback(Request *req)
{
    Response *res = new Response();
    res->setHeader("Content-Type", "text/html");
    try
    {
        string cmd = "POST logout ?";
        istringstream iss(cmd);
        string line;
        getline(iss, line);
        LoadCommand loader(line);
        Command command = loader.getCommand();
        system->handleCommand(command);
        res = Response::redirect("/logout?ok=1");
        res->setSessionId("");
    }
    catch (const exception &e)
    {
        string erro = e.what();
        for (size_t i = 0; i < erro.size(); ++i)
        {
            if (erro[i] == ' ')
            {
                erro[i] = '+';
            }
        }
        res = Response::redirect("/logout?error=" + erro);
    }
    return res;
}

Response *LoginHandler::callback(Request *req)
{
    Response *res = new Response();
    res->setHeader("Content-Type", "text/html");
    try
    {
        string username = req->getBodyParam("username");
        string password = req->getBodyParam("password");
        string cmd = "POST login ? username \"" + username + "\" password \"" + password + "\"";
        istringstream iss(cmd);
        string line;
        getline(iss, line);
        LoadCommand loader(line);
        Command command = loader.getCommand();
        system->handleCommand(command);
        res = Response::redirect("/login?ok=1");
        res->setSessionId(username);
    }
    catch (const exception &e)
    {
        string erro = e.what();
        for (size_t i = 0; i < erro.size(); ++i)
        {
            if (erro[i] == ' ')
            {
                erro[i] = '+';
            }
        }
        res = Response::redirect("/login?error=" + erro);
    }
    return res;
}

Response *NormalEventHandler::callback(Request *req)
{
    Response *res = new Response();
    res->setHeader("Content-Type", "text/html");
    try
    {
        string date = req->getBodyParam("date");
        string start_time = req->getBodyParam("start_time");
        string duration = req->getBodyParam("duration");
        string title = req->getBodyParam("title");
        string description = req->getBodyParam("description");
        string cmd = "POST event ? date " + date +
                     " start_time " + start_time +
                     " duration " + duration +
                     " title \"" + title + "\"" +
                     " description \"" + description + "\"";
        istringstream iss(cmd);
        string line;
        getline(iss, line);
        LoadCommand loader(line);
        Command command = loader.getCommand();
        system->handleCommand(command);
        res = Response::redirect("/event?ok=1");
    }
    catch (const exception &e)
    {
        string erro = e.what();
        for (size_t i = 0; i < erro.size(); ++i)
        {
            if (erro[i] == ' ')
            {
                erro[i] = '+';
            }
        }
        res = Response::redirect("/event?error=" + erro);
    }
    return res;
}

Response *PeriodicEventHandler::callback(Request *req)
{
    Response *res = new Response();
    res->setHeader("Content-Type", "text/html");
    try
    {
        string start_date = req->getBodyParam("start_date");
        string end_date = req->getBodyParam("end_date");
        string start_time = req->getBodyParam("start_time");
        string duration = req->getBodyParam("duration");
        string type = req->getBodyParam("type");
        string title = req->getBodyParam("title");
        string description = req->getBodyParam("description");
        string cmd = "POST periodic_event ? start_date " + start_date +
                     " end_date " + end_date +
                     " start_time " + start_time +
                     " duration " + duration +
                     " type " + type +
                     " title \"" + title + "\"" + " description \"" + description + "\"";
        istringstream iss(cmd);
        string line;
        getline(iss, line);
        LoadCommand loader(line);
        Command command = loader.getCommand();
        system->handleCommand(command);
        res = Response::redirect("/periodic_event?ok=1");
    }
    catch (const exception &e)
    {
        string erro = e.what();
        for (size_t i = 0; i < erro.size(); ++i)
        {
            if (erro[i] == ' ')
            {
                erro[i] = '+';
            }
        }
        res = Response::redirect("/periodic_event?error=" + erro);
    }
    return res;
}

Response *TaskHandler::callback(Request *req)
{
    Response *res = new Response();
    res->setHeader("Content-Type", "text/html");
    try
    {
        string date = req->getBodyParam("date");
        string time = req->getBodyParam("time");
        string title = req->getBodyParam("title");
        string description = req->getBodyParam("description");
        string cmd = "POST task ? date " + date +
                     " time " + time +
                     " title \"" + title + "\"" + " description \"" + description + "\"";
        istringstream iss(cmd);
        string line;
        getline(iss, line);
        LoadCommand loader(line);
        Command command = loader.getCommand();
        system->handleCommand(command);
        res = Response::redirect("/task?ok=1");
    }
    catch (const exception &e)
    {
        string erro = e.what();
        for (size_t i = 0; i < erro.size(); ++i)
        {
            if (erro[i] == ' ')
            {
                erro[i] = '+';
            }
        }
        res = Response::redirect("/task?error=" + erro);
    }
    return res;
}

Response *DeleteTaskHandler::callback(Request *req)
{
    Response *res = new Response();
    res->setHeader("Content-Type", "text/html");
    try
    {
        string task_id = req->getBodyParam("task_id");
        string cmd = "DELETE task ? task_id " + task_id;
        istringstream iss(cmd);
        string line;
        getline(iss, line);
        LoadCommand loader(line);
        Command command = loader.getCommand();
        system->handleCommand(command);
        res = Response::redirect("/delete_task?ok=1");
    }
    catch (const exception &e)
    {
        string erro = e.what();
        for (size_t i = 0; i < erro.size(); ++i)
        {
            if (erro[i] == ' ')
            {
                erro[i] = '+';
            }
        }
        res = Response::redirect("/delete_task?error=" + erro);
    }
    return res;
}

Response *EditTaskHandler::callback(Request *req)
{
    Response *res = new Response();
    res->setHeader("Content-Type", "text/html");
    try
    {
        string task_id = req->getBodyParam("task_id");
        string date = req->getBodyParam("date");
        string time = req->getBodyParam("time");
        string title = req->getBodyParam("title");
        string description = req->getBodyParam("description");
        string cmd = "PUT task ? task_id " + task_id;
        (date != Sign::EMPTY) ? cmd += " date " + date : cmd;
        (time != Sign::EMPTY) ? cmd += " time " + time : cmd;
        (title != Sign::EMPTY) ? cmd += " title \"" + title + "\"" : cmd;
        (description != Sign::EMPTY) ? cmd += " description \"" + description + "\"" : cmd;
        istringstream iss(cmd);
        string line;
        getline(iss, line);
        LoadCommand loader(line);
        Command command = loader.getCommand();
        system->handleCommand(command);
        res = Response::redirect("/edit_task?ok=1");
    }
    catch (const exception &e)
    {
        string erro = e.what();
        for (size_t i = 0; i < erro.size(); ++i)
        {
            if (erro[i] == ' ')
            {
                erro[i] = '+';
            }
        }
        res = Response::redirect("/edit_task?error=" + erro);
    }
    return res;
}

Response *JoinEventHandler::callback(Request *req)
{
    Response *res = new Response();
    res->setHeader("Content-Type", "text/html");
    try
    {
        string guests = req->getBodyParam("guests");
        string date = req->getBodyParam("date");
        string start_time = req->getBodyParam("start_time");
        string end_time = req->getBodyParam("end_time");
        string title = req->getBodyParam("title");
        string description = req->getBodyParam("description");
        string cmd = "POST join_event ? guests \"" + guests + "\"" + " date " + date +
                     " start_time " + start_time +
                     " end_time " + end_time +
                     " title \"" + title + "\"" +
                     " description \"" + description + "\"";
        istringstream iss(cmd);
        string line;
        getline(iss, line);
        LoadCommand loader(line);
        Command command = loader.getCommand();
        system->handleCommand(command);
        res = Response::redirect("/join_event?ok=1");
    }
    catch (const exception &e)
    {
        string erro = e.what();
        for (size_t i = 0; i < erro.size(); ++i)
        {
            if (erro[i] == ' ')
            {
                erro[i] = '+';
            }
        }
        res = Response::redirect("/join_event?error=" + erro);
    }
    return res;
}