#include "Input.hpp"

LoadCommand::LoadCommand(const string &input)
{
    getInputCommand(input);
}

void LoadCommand::getInputCommand(const string &input)
{
    istringstream inputStream(input);
    string token;
    checkInitialCommand(inputStream, token);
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
            value = readValueDoubleQuote(token, inputStream);
        }
        else
        {
            value = token;
        }
        command.inputFields[key] = value;
    }
}

void LoadCommand::checkInitialCommand(istringstream &inputStream, string &token)
{
    if (!(inputStream >> command.method >> command.type))
    {
        throw BadRequest();
    }
    if (!(inputStream >> token) || token != Sign::QUSSION)
    {
        throw BadRequest();
    }
}

string LoadCommand::readValueDoubleQuote(string &token, istringstream &inputStream)
{
    string value = token.substr(1);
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
        return value;
    }
    else
    {
        throw BadRequest();
    }
}

Command LoadCommand::getCommand() const
{
    return command;
}