#pragma once

#include <string>
#include <unordered_set>

class Parser
{
public:
    /// Выполняет обработку команд.
    ///
    /// @param[in]  command   - команда для обработки.
    ///
    /// @return
    /// std::string  - команда.
    std::string getCommandsLine(const std::string& command);

private:
    inline static const std::unordered_set<std::string> VALID_COMMANDS = {"/time", "/stats", "/shutdown"};
};
