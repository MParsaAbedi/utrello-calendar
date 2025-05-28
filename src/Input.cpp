#include "Input.hpp"

LoadCommand::LoadCommand(const string &input)
{
    getInputCommand(input);
}

void LoadCommand::getInputCommand(const string &input)
{
    istringstream inputStream(input);
    string token;
    if (!(inputStream >> command.method >> command.type))
    {
        throw BadRequest();
    }
    if (!(inputStream >> token) || token != Sign::QUSSION)
    {
        throw BadRequest();
    }
    while (inputStream >> token)
    {
        string key = token;
        if (!(inputStream >> token))
        {
            throw BadRequest();
        }
        string value;
        if (token.front() == Sign::DOUBLE_QUOTE)
        {
            value = token.substr(1);
            while (value.empty() || value.back() != Sign::DOUBLE_QUOTE)
            {
                if (!(inputStream >> token))
                {
                    throw BadRequest();
                }
                value += Sign::SPACE + token;
            }
            if (value.back() == Sign::DOUBLE_QUOTE)
            {
                value.pop_back();
            }
            else
            {
                throw BadRequest();
            }
        }
        else
        {
            value = token;
        }
        command.inputFields[key] = value;
    }
}

Command LoadCommand::getCommand() const
{
    return command;
}