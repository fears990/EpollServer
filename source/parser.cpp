#include "../include/parser.h"
#include <string>

std::string Parser::getCommandsLine(const std::string& command)
{
    std::string commandLine;

    if (VALID_COMMANDS.find(command) != VALID_COMMANDS.end())
    {
        if (command == "/time")
        {
            commandLine = "/time";
        }
        else if (command == "/stats")
        {
            commandLine = "/stats";
        }
        else if (command == "/shutdown")
        {
            commandLine = "/shutdown";
        }
        else if (command[0] == '/')
        {
            commandLine = "Unknown command " + command;
        }
    }
    else
    {
        commandLine = command;
    }

    return commandLine;
}
