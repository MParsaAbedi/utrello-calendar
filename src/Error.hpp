#ifndef ERROR_HPP
#define ERROR_HPP

#include "Global.hpp"

class ErrorMessage : public runtime_error
{
public:
    using runtime_error::runtime_error;
};

class BadRequest : public ErrorMessage
{
public:
    BadRequest() : ErrorMessage(Message::BAD_REQUEST) {}
};

class NotFound : public ErrorMessage
{
public:
    NotFound() : ErrorMessage(Message::NOT_FOUND) {}
};

class PermissionDenied : public ErrorMessage
{
public:
    PermissionDenied() : ErrorMessage(Message::PERMISSION_DENIED) {}
};

class Overlap : public ErrorMessage
{
public:
    Overlap() : ErrorMessage(Message::OVERLAP) {}
};

class HolidayFound : public ErrorMessage
{
public:
    HolidayFound() : ErrorMessage(Message::HOLIDAY_FOUND) {}
};

class Empty : public ErrorMessage
{
public:
    Empty() : ErrorMessage(Message::EMPTY) {}
};

#endif