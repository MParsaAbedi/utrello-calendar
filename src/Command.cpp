#include "Command.hpp"

LoadCommand::LoadCommand(const string& input)
{
  getInputCommand(input); 
}

void LoadCommand::getInputCommand(const string &input)
{
        istringstream iss(input);
        string token;
        if (!(iss >> command.method >> command.type))
            throw runtime_error("Bad Request");
        if (!(iss >> token) || token != "?")
            throw runtime_error("Bad Request");

        while (iss >> token)
        {
            string key = token;
            if (!(iss >> token))
            {
                throw runtime_error("Bad Request");
            }
            string value = token;
            command.args[key] = value;
        }
}

Command LoadCommand::getCommand() const
{
    return command;
}