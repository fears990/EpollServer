#include "../include/tcp_command_handle.h"
#include "../include/server_stats.h"

TCPHandle::TCPHandle(TCPConnection& conn)
    : m_conn(conn)
{}

std::string TCPHandle::getCommand(const std::string& command)
{
    ServerStats servStat;
    if (command == "/time")
    {
        return servStat.getTimeAndData();
    }
    else if (command == "/stats")
    {
        return servStat.getStat();
    }
    else if (command == "/shutdown")
    {
        m_conn.shutDownConnect();
    }
    return command;
}
