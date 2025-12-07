#include "../include/server_socket.h"
#include "../include/parser.h"
#include <arpa/inet.h>
#include <cstring>
#include <string>
#include <sys/socket.h>
#include <sys/types.h>

ServerSocket ServerSocket::createSocket(std::string& ip, int port, bool onUdp)
{
    ServerSocket servSock;

    servSock.ip    = ip;
    servSock.port  = port;
    servSock.onUdp = onUdp;
    int fd         = ::socket(AF_INET, onUdp ? SOCK_DGRAM : SOCK_STREAM, 0);

    if (fd <= INVALID_SOCKET)
    {
        std::perror("Error create socket");
        return servSock;
    }

    servSock.m_sock = Socket(fd);

    std::memset(&servSock.addr, 0, sizeof(servSock.addr));
    servSock.addr.sin_family = AF_INET;
    servSock.addr.sin_port   = htons(port);
    inet_pton(AF_INET, ip.c_str(), &servSock.addr.sin_addr);

    servSock.status = bind(fd, reinterpret_cast<struct sockaddr*>(&servSock.addr), sizeof(servSock.addr));
    if (servSock.status < INVALID_SOCKET)
    {
        std::perror("Error in bind");
        servSock.m_sock.close();
        return servSock;
    }

    if (!onUdp)
    {
        servSock.listenSocket();
    }

    return servSock;
}

void ServerSocket::listenSocket()
{
    int fd = m_sock.getFd();
    status = listen(fd, SOMAXCONN);
    if (status < INVALID_SOCKET)
    {
        std::perror("Error in listen");
        m_sock.close();
    }
}

std::optional<Socket> ServerSocket::accept()
{
    sockaddr_in clientTCP;
    std::memset(&clientTCP.sin_addr, 0, sizeof(clientTCP.sin_addr));
    socklen_t lenTCP = sizeof(clientTCP);

    int fdClent = ::accept(m_sock.getFd(), reinterpret_cast<struct sockaddr*>(&clientTCP), &lenTCP);

    if (fdClent < INVALID_SOCKET)
    {
        if (errno == EAGAIN || errno == EWOULDBLOCK)
            return std::nullopt;
        perror("Error in accept");
        return std::nullopt;
    }
    return Socket(fdClent);
}

std::optional<std::pair<std::string, sockaddr_in>> ServerSocket::recvfrom()
{
    char        stackBuffUDP[2048];
    sockaddr_in clientUDP;
    std::memset(&clientUDP.sin_addr, 0, sizeof(clientUDP.sin_addr));
    socklen_t lenUDP = sizeof(clientUDP);

    ssize_t nfd = ::recvfrom(
        m_sock.getFd(), stackBuffUDP, sizeof(stackBuffUDP), 0, reinterpret_cast<struct sockaddr*>(&clientUDP), &lenUDP);

    if (nfd == INVALID_SOCKET)
    {
        if (errno == EAGAIN || errno == EWOULDBLOCK)
        {
            return std::nullopt;
        }
        else if (errno == EINTR)
        {
            return std::nullopt;
        }

        perror("Error in recvfrom");
        return std::nullopt;
    }

    if (nfd == 0)
    {
        return std::nullopt;
    }

    Parser      psrser;
    std::string msg(stackBuffUDP, nfd);
    std::string test = psrser.getCommandsLine(msg);
    return std::make_pair(test, clientUDP);
}

void ServerSocket::sendto(const std::string& msg, const sockaddr_in& clientUdp)
{
    ssize_t nfd = ::sendto(
        m_sock.getFd(), msg.data(), msg.size(), 0, reinterpret_cast<const struct sockaddr*>(&clientUdp),
        sizeof(clientUdp));

    if (nfd == INVALID_SOCKET)
    {
        if (errno == EAGAIN || errno == EWOULDBLOCK)
        {
            return;
        }
        else
        {
            perror("Error in sendto");
            return;
        }
    }
}

int ServerSocket::getSockFD() const
{
    return m_sock.getFd();
}
