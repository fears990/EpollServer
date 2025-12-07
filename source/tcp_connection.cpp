#include "../include/tcp_connection.h"
#include "../include/epoll_manager.h"
#include "../include/parser.h"
#include "../include/server_stats.h"
#include "../include/tcp_command_handle.h"
#include <string>

TCPConnection::TCPConnection(EpollManager& epm, Socket sock)
    : m_EpollManager(epm)
    , m_sock(std::move(sock))
{
    ServerStats::activConnectInc();
    ServerStats::allConnectInc();
}

TCPConnection::~TCPConnection()
{
    ServerStats::delConnect();
    close();
}

int TCPConnection::getFd() const
{
    return m_sock.getFd();
}

void TCPConnection::run()
{
    int fd = m_sock.getFd();
    if (fd == INVALID_SOCKET)
    {
        return;
    }

    m_EpollManager.addTcpConnection(fd, shared_from_this());
    m_EpollManager.addEpollCtl(fd, EPOLLIN | EPOLLET | EPOLLRDHUP, [this](uint32_t ev) { this->handeEventsEpoll(ev); });
}

void TCPConnection::handeEventsEpoll(uint32_t events)
{
    // EPOLLERR - ошибка, связанную с fd
    // EPOLLHUP - соедиение закрыто(во время чтения)
    if (events & (EPOLLERR | EPOLLHUP))
    {
        shutDownConnect();
        return;
    }
    // EPOLLRDHUP - удаленная сторона закрыла соединение(до чтения можно оноружить)
    if (events & EPOLLRDHUP)
    {
        shutDownConnect();
        return;
    }
    if (events & EPOLLIN)
    {
        doRead();
    }
    if (events & EPOLLOUT)
    {
        doWrite();
    }
}

ssize_t TCPConnection::sendData(const void* data, size_t len)
{
    int fd = m_sock.getFd();
    if (fd == INVALID_SOCKET)
    {
        return INVALID_SOCKET;
    }

    ssize_t nfd = ::send(fd, data, len, 0);
    if (nfd >= 0 && static_cast<size_t>(nfd) == len)
    {
        return nfd;
    }

    if (nfd >= 0 && static_cast<size_t>(nfd) < len)
    {
        m_outBuff.insert(m_outBuff.end(), (const char*)data + nfd, (const char*)data + len);
    }
    else
    {
        // для Linux EAGAIN - сокет не готов(не ошибка)
        // для macOS, BSD можно добавить EWOULDBLOCK
        if (errno == EAGAIN)
        {
            m_outBuff.insert(m_outBuff.end(), (const char*)data, (const char*)data + len);
        }
        else
        {
            perror("Error in sendData");
            shutDownConnect();
            return INVALID_SOCKET;
        }
    }

    m_EpollManager.modEpollCtl(fd, EPOLLIN | EPOLLET | EPOLLRDHUP | EPOLLOUT);
    return nfd;
}

void TCPConnection::sendResponse(const std::string& msg)
{
    if (msg.empty())
    {
        return;
    }
    std::string msgWithNewLine = msg + "\n";
    sendData(msgWithNewLine.data(), msgWithNewLine.size());
}

void TCPConnection::parsingInMsg()
{
    // преобразовываем в строку
    m_chankMessage.append(m_inBuff.begin(), m_inBuff.end());

    m_inBuff.clear();
    std::string readyMessage;

    if (!m_chankMessage.empty())
    {
        readyMessage = m_chankMessage;
    }

    while (!readyMessage.empty() && (readyMessage.back() == '\n' || readyMessage.back() == '\r'))
    {
        readyMessage.pop_back();
    }

    if (!readyMessage.empty())
    {
        handleCommands(readyMessage);
    }

    m_chankMessage.clear();
}

void TCPConnection::handleCommands(const std::string& command)
{
    Parser      parser;
    std::string responseData = parser.getCommandsLine(command);
    TCPHandle   handle(*this);
    std::string response = handle.getCommand(responseData);
    sendResponse(response);
}

void TCPConnection::close()
{
    m_sock.close();
}

void TCPConnection::doRead()
{
    int fd = getFd();
    if (fd == INVALID_SOCKET)
    {
        return;
    }

    char stackBuff[MAX_ZIE_BUFF];

    while (true)
    {
        ssize_t nfd = ::recv(fd, stackBuff, sizeof(stackBuff), 0);
        if (nfd > 0)
        {
            m_inBuff.insert(m_inBuff.end(), stackBuff, stackBuff + nfd);
        }
        else if (nfd == 0)
        {
            shutDownConnect();
            return;
        }
        else
        {
            if (errno == EAGAIN)
            {
                break;
            }
            else if (errno == EINTR)
            {
                continue;
            }
            else
            {
                perror("Error in doRead");
                shutDownConnect();
                return;
            }
        }
    }

    if (!m_inBuff.empty())
    {
        parsingInMsg();
    }
}

void TCPConnection::doWrite()
{
    int fd = m_sock.getFd();
    if (fd == INVALID_SOCKET)
    {
        return;
    }

    while (!m_outBuff.empty())
    {
        ssize_t nfd = ::send(fd, m_outBuff.data(), m_outBuff.size(), 0);

        if (nfd > 0)
        {
            m_outBuff.erase(m_outBuff.begin(), m_outBuff.begin() + nfd);
        }
        else if (nfd == 0)
        {
            shutDownConnect();
            return;
        }
        else
        {
            if (errno == EAGAIN)
            {
                break;
            }
            else if (errno == EINTR)
            {
                continue;
            }
            else
            {
                perror("Error in doWrite");
                shutDownConnect();
                return;
            }
        }
    }

    if (m_outBuff.empty())
    {
        m_EpollManager.modEpollCtl(fd, EPOLLIN | EPOLLET | EPOLLRDHUP);
    }
    else
    {
        m_EpollManager.modEpollCtl(fd, EPOLLIN | EPOLLET | EPOLLRDHUP | EPOLLOUT);
    }
}

void TCPConnection::shutDownConnect()
{
    int fd = m_sock.getFd();
    if (fd >= 0)
    {
        m_EpollManager.delEpollCtl(fd);
        m_EpollManager.delTcpConnection(fd);
        close();
    }
}
