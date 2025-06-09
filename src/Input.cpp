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
        if (!(inputStream >> ws))
            throw BadRequest();

        char ch = inputStream.peek();
        string value;
        if (ch == Sign::DOUBLE_QUOTE)
        {
            value = readValueDoubleQuote(inputStream);
        }
        else
        {
            if (!(inputStream >> value))
                throw BadRequest();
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

string LoadCommand::readValueDoubleQuote(istringstream &inputStream)
{
    char ch;
    if (inputStream.get(ch) && ch != Sign::DOUBLE_QUOTE)
    {
        throw BadRequest();
    }
    string value;
    if (!getline(inputStream, value, Sign::DOUBLE_QUOTE))
    {
        throw BadRequest();
    }
    return value;
}

Command LoadCommand::getCommand() const
{
    return command;
}