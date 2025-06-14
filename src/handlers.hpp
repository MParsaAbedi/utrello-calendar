#ifndef HANDLERS_HPP
#define HANDLERS_HPP

#include "../server/server.hpp"
#include "System.hpp"
#include "Global.hpp"

class SignupHandler : public RequestHandler
{
public:
    SignupHandler(System *sys) : system(sys) {}
    Response *callback(Request *req);

private:
    System *system;
};

class LogoutHandler : public RequestHandler
{
public:
    LogoutHandler(System *sys) : system(sys) {}
    Response *callback(Request *req);

private:
    System *system;
};

class LoginHandler : public RequestHandler
{
public:
    LoginHandler(System *sys) : system(sys) {}
    Response *callback(Request *req);

private:
    System *system;
};

class NormalEventHandler : public RequestHandler
{
public:
    NormalEventHandler(System *sys) : system(sys) {}
    Response *callback(Request *req);

private:
    System *system;
};

class PeriodicEventHandler : public RequestHandler
{
public:
    PeriodicEventHandler(System *sys) : system(sys) {}
    Response *callback(Request *req);

private:
    System *system;
};

class TaskHandler : public RequestHandler
{
public:
    TaskHandler(System *sys) : system(sys) {}
    Response *callback(Request *req);

private:
    System *system;
};

class DeleteTaskHandler : public RequestHandler
{
public:
    DeleteTaskHandler(System *sys) : system(sys) {}
    Response *callback(Request *req);

private:
    System *system;
};

class EditTaskHandler : public RequestHandler
{
public:
    EditTaskHandler(System *sys) : system(sys) {}
    Response *callback(Request *req);

private:
    System *system;
};

class JoinEventHandler : public RequestHandler
{
public:
    JoinEventHandler(System *sys) : system(sys) {}
    Response *callback(Request *req);
private:
    System *system;
};
#endif
