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
        LoadCommand loader(cmd);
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
        LoadCommand loader(cmd);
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
        LoadCommand loader(cmd);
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
        LoadCommand loader(cmd);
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
                     " type " + type;

        if (type == "Weekly")
        {
            string week_days = req->getBodyParam("week_days");
            if (!week_days.empty())
            {
                cmd += " week_days " + week_days;
            }
        }
        else if (type == "Monthly")
        {
            string day = req->getBodyParam("day");
            if (!day.empty())
            {
                cmd += " day " + day;
            }
        }
        cmd += " title \"" + title + "\" description \"" + description + "\"";
        LoadCommand loader(cmd);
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
        LoadCommand loader(cmd);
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
        LoadCommand loader(cmd);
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
        LoadCommand loader(cmd);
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
        LoadCommand loader(cmd);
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

Response *ConfirmHandler::callback(Request *req)
{
    Response *res = new Response();
    res->setHeader("Content-Type", "text/html");
    try
    {
        string id = req->getBodyParam("invitation_id");
        string cmd = "POST confirm_join_event ? invitation_id " + id;
        LoadCommand loader(cmd);
        Command command = loader.getCommand();
        system->handleCommand(command);
        res = Response::redirect("/view_join_events?ok=1");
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
        res = Response::redirect("/view_join_events?error=" + erro);
    }
    return res;
}

Response *RejectHandler::callback(Request *req)
{
    Response *res = new Response();
    res->setHeader("Content-Type", "text/html");
    try
    {
        string id = req->getBodyParam("invitation_id");
        string cmd = "POST reject_join_event ? invitation_id " + id;
        LoadCommand loader(cmd);
        Command command = loader.getCommand();
        system->handleCommand(command);
        res = Response::redirect("/view_join_events?ok=1");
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
        res = Response::redirect("/view_join_events?error=" + erro);
    }
    return res;
}

string makeReportJoinEventHtml(string output)
{
    string html_output;
    for (char c : output)
    {
        if (c == '\n')
        {
            html_output += "<br>";
        }
        else
        {
            html_output += c;
        }
    }
    string html = R"(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <title>View Join Event Invitations</title>
    <style>
    body {
      text-align: center;
    }

    #messages {
      margin-top: 30px;
    }

    .centered {
      display: flex;
      flex-direction: column;
      align-items: center;
      justify-content: center;
    }
  </style>
</head>
<body>
    <div class="container">
        <h1>Join Event Invitations</h1>
        <div class="output">)" +
                  html_output + R"(</div>
        <div class="forms">
            <div class="form-section">
                <h3>Confirm Invitation</h3>
                <form action="/confirm_join_event" method="post">
                    <input type="number" name="invitation_id" placeholder="Enter Invitation ID" required>
                    <button type="submit" class="confirm-btn">Confirm Invitation</button>
                </form>
            </div>
            
            <div class="form-section">
                <h3>Reject Invitation</h3>
                <form action="/reject_join_event" method="post">
                    <input type="number" name="invitation_id" placeholder="Enter Invitation ID" required>
                    <button type="submit" class="reject-btn">Reject Invitation</button>
                </form>
            </div>
        </div>
        <div id="messages"></div>
            <a href="/event_Home"><button>Back</button></a>
            <a href="/home"><button>Back to Home</button></a>
    </div>
    <script>
        function getQueryParam(name) {
            const url = new URL(window.location.href);
            return url.searchParams.get(name);
        }
        window.onload = function () {
            const msgDiv = document.getElementById('messages');
            msgDiv.innerHTML = '';
            const ok = getQueryParam('ok');
            const error = getQueryParam('error');
            if (ok) {
                msgDiv.innerHTML = `<div style='color: green;'>OK</div>`;
            }
            else if (error) {
                msgDiv.innerHTML = `<div style='color: red;'>${error.replace(/\+/g, ' ')}</div>`;
            }
        };
    </script>
</body>
</html>
)";

    return html;
}

Response *ViewJoinEventsHandler::callback(Request *req)
{
    Response *res = new Response();
    res->setHeader("Content-Type", "text/html");
    try
    {
        stringstream buffer;
        streambuf *old = cout.rdbuf(buffer.rdbuf());
        string cmd = "GET join_event ?";
        LoadCommand loader(cmd);
        Command command = loader.getCommand();
        system->handleCommand(command);
        cout.rdbuf(old);
        string output = buffer.str();
        string html = makeReportJoinEventHtml(output);
        res->setBody(html);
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
        res = Response::redirect("/view_join_events?error=" + erro);
    }
    return res;
}

string makeReportHtml(string output)
{
    string html_output;
    for (char c : output)
    {
        if (c == '\n')
            html_output += "<br>";
        else
            html_output += c;
    }
    return R"(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <title>Report</title>
    <style>
    body {
      text-align: center;
    }
    #messages {
      margin-top: 30px;
    }
    .centered {
      display: flex;
      flex-direction: column;
      align-items: center;
      justify-content: center;
    }
  </style>
</head>
<body>
    <div class="container">
        <h1>Report</h1>
        <div class="output">)" +
           html_output + R"(</div>
        <div id="messages"></div>
            <a href="/home"><button>Back to Home</button></a>
    </div>
    <script>
        function getQueryParam(name) {
            const url = new URL(window.location.href);
            return url.searchParams.get(name);
        }
        window.onload = function () {
            const msgDiv = document.getElementById('messages');
            msgDiv.innerHTML = '';
            const ok = getQueryParam('ok');
            const error = getQueryParam('error');
            if (ok) {
                msgDiv.innerHTML = `<div style='color: green;'>OK</div>`;
            }
            else if (error) {
                msgDiv.innerHTML = `<div style='color: red;'>${error.replace(/\+/g, ' ')}</div>`;
            }
        };
    </script>
</body>
</html>
)";
}

Response *ReportHandler::callback(Request *req)
{
    Response *res = new Response();
    res->setHeader("Content-Type", "text/html");
    try
    {
        string start_date = req->getBodyParam("start_date");
        string end_date = req->getBodyParam("end_date");
        string report_type = req->getBodyParam("report_type");
        stringstream buffer;
        streambuf *old = cout.rdbuf(buffer.rdbuf());
        string cmd = "GET report ?";
        if (start_date.empty())
        {
            start_date = "1404/1/1";
        }
        if (!start_date.empty())
        {
            cmd += " from " + start_date;
        }
        if (!end_date.empty())
        {
            cmd += " to " + end_date;
        }
        if (report_type != "all" && !report_type.empty())
        {
            cmd += " type " + report_type;
        }
        LoadCommand loader(cmd);
        Command command = loader.getCommand();
        system->handleCommand(command);
        cout.rdbuf(old);
        string output = buffer.str();
        string html = makeReportHtml(output);
        res->setBody(html);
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
        res = Response::redirect("/report_form?error=" + erro);
    }
    return res;
}