#pragma once

#include "socket.h"

#include <netinet/in.h>
#include <optional>
#include <string>

class ServerSocket
{
public:
    /// Выполняет регистрацию в epoll.
    ///
    /// @param[in]  ip   - localhost или реальный ip 10.10.200.125(пример).
    /// @param[in]  port - порт 8888(пример).
    /// @param[in]  OnUdp   - флаг, содаем сокет udp tcp.
    ///
    /// @return
    /// ServerSocket  - инициализированный сокетl.
    static ServerSocket createSocket(std::string& ip, int port, bool OnUdp);

    /// Выполняет подготовку к приему подключения.
    void                listenSocket();

    /// Ожидаем соединение на сокете FD. При установлении соединения открываем новый сокет для связи с ним.
    ///
    /// @return
    /// socket  - соединение установлено успешно.
    /// std::optional - соединение не установлено std::nullopt, пусто или отсутствует.
    std::optional<Socket> accept();

    /// Прочитать N байт в BUF ​​через сокет FD.
    /// @return
    /// std::optional<std::pair<std::string, sockaddr_in>>  - успешно прочитаны и обработы.
    /// std::optional - произошла ошибка, std::nullopt, пусто или отсутствует.
    std::optional<std::pair<std::string, sockaddr_in>> recvfrom();

    /// Отправляет N байт BUF на сокет FD для связи по адресу ADDR.
    ///
    /// @param[in]  msg   - команда.
    /// @param[in]  clientUdp - структура клиента.
    void sendto(const std::string& msg, const sockaddr_in& clientUdp);

    /// Возвращает fd.
    /// @return
    /// int  - файловый дискриптор.
    int getSockFD() const;

    int status = 0;

private:
    int         port;
    bool        onUdp;
    std::string ip = {};
    sockaddr_in addr;
    Socket      m_sock;
};
