#include "../include/server.h"

Server::Server(const std::string& ip, int port)
    : m_ip(ip)
    , m_port(port)
{}

bool Server::initTCP()
{
    m_listener = ServerSocket::createSocket(m_ip, m_port, false);

    if (m_listener.getSockFD() == INVALID_SOCKET)
    {
        perror("Error in init TCP Server");
        return false;
    }

    int lfd = m_listener.getSockFD();
    m_epollManager.addEpollCtl(
        lfd, EPOLLIN,
        [this, lfd](uint32_t ev)
        {
            if (ev & EPOLLIN)
            {
                auto tryConnSocket = m_listener.accept();
                if (!tryConnSocket.has_value())
                {
                    return;
                }
                Socket ClientSocket = std::move(tryConnSocket.value());
                int    cfd          = ClientSocket.getFd();
                auto   conn         = std::make_shared<TCPConnection>(m_epollManager, std::move(ClientSocket));
                conn->run();
            }
        });

    return true;
}

void Server::runEpoll()
{
    m_epollManager.run();
}

void Server::startTCP()
{
    if (!initTCP())
    {
        return;
    }
}

bool Server::initUDP()
{
    m_udpSocket = ServerSocket::createSocket(m_ip, m_port, true);
    if (m_udpSocket.getSockFD() == INVALID_SOCKET)
    {
        perror("Error in init UDP Server");
        return false;
    }
    return true;
}

void Server::runLoopUDP()
{
    // while (true)
    // {
    //     if (auto udpPack = m_udpSocket.recvfrom())
    //     {
    //         auto& [msg, addr] = *udpPack;
    //         m_udpSocket.sendto(handle.getCommand(msg), addr);
    //     }
    // }

    int ufd = m_udpSocket.getSockFD();

    m_epollManager.addEpollCtl(
        ufd, EPOLLIN,
        [this](uint32_t ev)
        {
            if (ev & EPOLLIN)
            {
                while (true)
                {
                    auto pkt = m_udpSocket.recvfrom();
                    if (!pkt)
                        return;
                    auto& [msg, addr]       = *pkt;
                    std::string validCommnd = m_handle.getCommand(msg);
                    m_udpSocket.sendto(validCommnd + "\r\n", addr);
                }
            }
        });
}

void Server::startUDP()
{
    if (!initUDP())
    {
        return;
    }
    runLoopUDP();
}
