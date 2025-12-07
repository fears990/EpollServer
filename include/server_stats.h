#pragma once

#include <cstddef>
#include <string>

class ServerStats
{
public:
    /// Увеличивает общий счетчик соединений.
    static void allConnectInc();

    /// Увеличивает счетчик tcp соединений.
    static void activConnectInc();

    /// Выполняет удаление установленного соединения.
    static void delConnect();

    /// Возвращает статистику по подключениям.
    ///
    /// @return
    /// std::string  - статистика.
    std::string getStat();

    /// Возвращает время и дату.
    ///
    /// @return
    /// std::string  - время и дата.
    std::string getTimeAndData();

private:
    inline static size_t allConnect   = 0;
    inline static size_t activConnect = 0;
};
