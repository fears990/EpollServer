#include "../include/udp_command_handle.h"
#include "../include/server_stats.h"

std::string UDPHandle::getCommand(const std::string& command)
{
    ServerStats servStat;
    if (command == "/time\n")
    {
        return servStat.getTimeAndData();
    }
    else if (command == "/stats\n")
    {
        return servStat.getStat();
    }
    else if (command == "/shutdown\n")
    {
        return "This command is not available for UDP";
    }
    return command;
}
