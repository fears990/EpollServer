#pragma once

#pragma once
#include "../include/udp_command_handle.h"
#include "epoll_manager.h"
#include "server_socket.h"
#include "tcp_connection.h"

class Server
{
public:
    Server(const std::string& ip, int port);

    /// Инициализация tcp сокета.
    bool initTCP();
    /// Запуск цикла epoll.
    void runEpoll();
    /// Создание и обработки сокета tcp.
    void startTCP();

    /// Инициализация udp сокета.
    bool initUDP();
    /// Запуск цикла обработки на сокете udp.
    void runLoopUDP();
    /// Создание и обработки сокета udp.
    void startUDP();

private:
    std::string  m_ip;
    int          m_port;
    EpollManager m_epollManager;
    ServerSocket m_listener;
    ServerSocket m_udpSocket;
    UDPHandle    m_handle;
};
