#pragma once

#include "../include/tcp_connection.h"
class TCPHandle
{
public:
    TCPHandle(TCPConnection& conn);

    /// Обрабатывает команды для tcp.
    ///
    /// @param[in]  command   - команда для обработки.
    ///
    /// @return
    /// std::string  - обработанная команда.
    std::string getCommand(const std::string& command);

private:
    TCPConnection& m_conn;
};
