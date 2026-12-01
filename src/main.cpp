#include "System.hpp"
#include "../server/server.hpp"
#include "handlers.hpp"

void mapServerPaths(Server &server, System *system)
{
    server.setNotFoundErrPage("static/404.html");
    server.get("/static/calendar.html", new ShowPage("static/calendar.html"));
    server.get("/", new ShowPage("static/loginHome.html"));
    server.get("/home", new ShowPage("static/home.html"));
    server.get("/task_Home", new ShowPage("static/taskHome.html"));
    server.get("/event_Home", new ShowPage("static/eventshome.html"));
    server.get("/signup", new ShowPage("static/signup.html"));
    server.get("/login", new ShowPage("static/login.html"));
    server.get("/logout", new ShowPage("static/logout.html"));
    server.get("/event", new ShowPage("static/normalEvent.html"));
    server.get("/periodic_event", new ShowPage("static/periodicEvent.html"));
    server.get("/task", new ShowPage("static/task.html"));
    server.get("/delete_task", new ShowPage("static/deleteTask.html"));
    server.get("/edit_task", new ShowPage("static/editTask.html"));
    server.get("/join_event", new ShowPage("static/joinEvent.html"));
    server.get("/confirm_join_event", new ShowPage("static/confirm"));
    server.get("/reject_join_event", new ShowPage("static/reject"));
    server.get("/view_join_events", new ViewJoinEventsHandler(system));
    server.get("/report", new ShowPage("static/report.html"));
    server.get("/static/basic.css", new ShowPage("static/basic.css"));
    server.post("/signup", new SignupHandler(system));
    server.post("/logout", new LogoutHandler(system));
    server.post("/login", new LoginHandler(system));
    server.post("/event", new NormalEventHandler(system));
    server.post("/periodic_event", new PeriodicEventHandler(system));
    server.post("/task", new TaskHandler(system));
    server.post("/delete_task", new DeleteTaskHandler(system));
    server.post("/edit_task", new EditTaskHandler(system));
    server.post("/join_event", new JoinEventHandler(system));
    server.post("/confirm_join_event", new ConfirmHandler(system));
    server.post("/reject_join_event", new RejectHandler(system));
    server.post("/report", new ReportHandler(system));
}

int main(int argc, char **argv)
{
    string holidayFile = (argc > 2) ? argv[2] : "csv/holidays.csv";
    System system(holidayFile);
    try
    {
        int port = argc > 1 ? std::stoi(argv[1]) : 5000;
        Server server(port);
        mapServerPaths(server, &system);
        cout << "Server running on port: " << port << std::endl
             << std::flush;
        server.run();
    }
    catch (const std::invalid_argument &e)
    {
        std::cerr << e.what() << std::endl;
    }
    catch (const Server::Exception &e)
    {
        std::cerr << e.getMessage() << std::endl;
    }
    return 0;
}
