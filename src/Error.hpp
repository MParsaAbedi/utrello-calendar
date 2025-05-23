#ifndef ERROR_HPP
#define ERROR_HPP

#include "Global.hpp"

class AppException : public runtime_error
{
public:
    using runtime_error::runtime_error;
};

class BadRequest : public AppException
{
public:
    BadRequest() : AppException("Bad Request") {}
};

class NotFound : public AppException
{
public:
    NotFound() : AppException("Not Found") {}
};

class PermissionDenied : public AppException
{
public:
    PermissionDenied() : AppException("Permission Denied") {}
};

class Overlap : public AppException
{
public:
    Overlap() : AppException("Overlap") {}
};

class HolidayFound : public AppException
{
public:
    HolidayFound() : AppException("Holiday Found") {}
};

class Empty : public AppException
{
public:
    Empty() : AppException("Empty") {}
};

#endif