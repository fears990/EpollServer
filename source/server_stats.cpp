#include "../include/server_stats.h"
#include <ctime>

void ServerStats::allConnectInc()
{
    allConnect++;
}

void ServerStats::activConnectInc()
{
    activConnect++;
}

void ServerStats::delConnect()
{
    activConnect--;
}

std::string ServerStats::getStat()
{
    return "All connections: " + std::to_string(allConnect) + ", Active connections: " + std::to_string(activConnect);
}

std::string ServerStats::getTimeAndData()
{
    std::time_t now = std::time(nullptr);
    std::tm*    lt  = std::localtime(&now);

    char currTime[64];

    std::strftime(currTime, sizeof(currTime), "%Y-%m-%d %H:%M:%S", lt);

    return currTime;
}
