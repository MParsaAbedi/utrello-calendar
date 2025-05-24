#ifndef COMMAND_HPP
#define COMMAND_HPP

#include "Global.hpp"

struct Command
{
    string method;
    string type;
    map<string, string> args;
};

class LoadCommand
{
public:
    LoadCommand(const string &input);
    Command getCommand() const;

private:
    Command command;
    void getInputCommand(const string& input);
};

#endif
