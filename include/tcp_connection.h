#pragma once

#include "socket.h"
#include <memory>
#include <string>
#include <vector>

constexpr int MAX_ZIE_BUFF = 2048;

class EpollManager;

class TCPConnection : public std::enable_shared_from_this<TCPConnection>
{
public:
    using ConnectionPtr = std::shared_ptr<TCPConnection>;

    TCPConnection(EpollManager& epm, Socket sock);
    ~TCPConnection();

    /// Возвращает fd.
    /// @return
    /// int  - файловый дискриптор.
    int  getFd() const;

    /// Регистрация в epoll
    void run();

    /// Выполняет обработку переданного события.
    ///
    /// @param[in]  events   - localhost или реальный ip 10.10.200.125(пример).
    void handeEventsEpoll(uint32_t events);

    /// Выполняет отправку с буферизацией и обработкой неблокирующего I/O.
    ///
    /// @param[in]  data   - сами данные(любые).
    /// @param[in]  len    - размер данных.
    ///
    /// @return
    /// ssize_t  - размер прочитанных данных.
    ssize_t sendData(const void* data, size_t len);

    /// Обертка над sendData.
    ///
    /// @param[in]  msg   - данные для обработки.
    void    sendResponse(const std::string& msg);

    /// Выполняет обработку и подготовку сообщения.
    void parsingInMsg();

    /// Выполняет обработку команды.
    ///
    /// @param[in]  command   - команда для tcp.
    void handleCommands(const std::string& command);

    /// Выполняет разрыв соединения.
    void               close();

private:
    friend class TCPHandle;

    EpollManager&     m_EpollManager;
    Socket            m_sock;
    std::vector<char> m_inBuff;
    std::vector<char> m_outBuff;
    std::string       m_chankMessage;

    /// Выполняет чтение того, что прислал клиент.
    void doRead();

    /// Выполняет отправку обработанной команды клиенту.
    void doWrite();

    /// Выполняет разрыв соединения (удаление из epoll) и закрытие сокета.
    void shutDownConnect();
};
