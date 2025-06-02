#ifndef COMMAND_HPP
#define COMMAND_HPP

#include "Global.hpp"
#include "Error.hpp"

struct Command
{
    string method;
    string type;
    map<string, string> inputFields;
};

class LoadCommand
{
public:
    LoadCommand(const string &input);
    Command getCommand() const;

private:
    Command command;
    void getInputCommand(const string& input);
    void checkInitialCommand(istringstream &inputStream, string &token);
    string readValueDoubleQuote(string &token, istringstream &inputStream);

};

#endif
