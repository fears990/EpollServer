#pragma once

#include <string>
class UDPHandle
{
public:
    UDPHandle() = default;

    /// Обрабатывает команды для udp.
    ///
    /// @param[in]  command   - команда для обработки.
    ///
    /// @return
    /// std::string  - обработанная команда.
    std::string getCommand(const std::string& command);
};
