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
        res = Response::redirect("/?ok=1");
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
        res = Response::redirect("/?error=" + erro);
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
        res = Response::redirect("/?ok=1");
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
        res = Response::redirect("/?error=" + erro);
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
        res = Response::redirect("/?ok=1");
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
        res = Response::redirect("/?error=" + erro);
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
        string cmd = "POST event ? date " + date + " start_time " + start_time + " duration " + duration + " title \"" + title + "\"" + " description \"" + description + "\"";
        istringstream iss(cmd);
        string line;
        getline(iss, line);
        LoadCommand loader(line);
        Command command = loader.getCommand();
        system->handleCommand(command);
        res = Response::redirect("/?ok=1");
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
        res = Response::redirect("/?error=" + erro);
    }
    return res;
}