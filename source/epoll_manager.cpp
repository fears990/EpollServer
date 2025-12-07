#include "../include/epoll_manager.h"
#include "../include/socket.h"
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <iostream>

EpollManager::EpollManager()
    : m_epollFd(INVALID_SOCKET)
    , m_running(false)
{
    m_epollFd = epoll_create1(EPOLL_CLOEXEC);
    if (m_epollFd == INVALID_SOCKET)
    {
        perror("Error in constructoe ep_manager");
    }
}

EpollManager::~EpollManager()
{
    if (m_epollFd >= 0)
    {
        close_socket(m_epollFd);
    }
}

bool EpollManager::addEpollCtl(int fd, uint32_t events, CallbackFunc callback)
{
    if (m_epollFd <= INVALID_SOCKET)
    {
        return false;
    }
    epoll_event eventsEpoll;
    std::memset(&eventsEpoll, 0, sizeof(eventsEpoll));
    eventsEpoll.events  = events;
    eventsEpoll.data.fd = fd;

    int status = epoll_ctl(m_epollFd, EPOLL_CTL_ADD, fd, &eventsEpoll);
    if (status == INVALID_SOCKET)
    {
        perror("Error in EPOLL_CTL_ADD");
        return false;
    }

    m_fdToCallFunc[fd] = std::move(callback);
    return true;
}

bool EpollManager::modEpollCtl(int fd, uint32_t events)
{
    if (m_epollFd <= INVALID_SOCKET)
    {
        return false;
    }
    epoll_event eventsEpoll;
    std::memset(&eventsEpoll, 0, sizeof(eventsEpoll));
    eventsEpoll.events  = events;
    eventsEpoll.data.fd = fd;

    int status = epoll_ctl(m_epollFd, EPOLL_CTL_MOD, fd, &eventsEpoll);
    if (status == INVALID_SOCKET)
    {
        perror("Error in EPOLL_CTL_MOD");
        return false;
    }
    return true;
}

bool EpollManager::delEpollCtl(int fd)
{
    if (m_epollFd <= INVALID_SOCKET)
    {
        return false;
    }

    int status = epoll_ctl(m_epollFd, EPOLL_CTL_DEL, fd, nullptr);
    if (status == INVALID_SOCKET)
    {
        // EBADF - fd уже закрыт
        // ENOENT - fd не был в epoll
        if (errno != EBADF && errno != ENOENT)
        {
            perror("Error in EPOLL_CTL_DEL");
            return false;
        }
    }

    delFomMaps(fd);
    return true;
}

void EpollManager::delFomMaps(int fd)
{
    m_fdToCallFunc.erase(fd);
    m_fdToConns.erase(fd);
}

void EpollManager::run()
{
    if (m_epollFd == INVALID_SOCKET)
    {
        return;
    }

    m_running = true;
    std::vector<epoll_event> vecEvents(MAX_EVENTS);

    while (m_running)
    {
        int nfds = epoll_wait(m_epollFd, vecEvents.data(), MAX_EVENTS, -1);

        // EINTR - прирывается сигналом, иначе ошибка, можно отлавливать др ошибки(опционально)
        if (nfds == INVALID_SOCKET)
        {
            if (errno == EINTR)
            {
                continue;
            }
        }

        for (int i = 0; i < nfds; ++i)
        {
            // EPOLLIN - данные доступны для чтения
            // EPOLLOUT - можно писать данные
            // EPOLLERR - произошла ошибка
            // EPOLLHUP - соединение закрыто

            int      fd = vecEvents[i].data.fd;
            uint32_t ev = vecEvents[i].events;

            auto it = m_fdToCallFunc.find(fd);
            if (it != m_fdToCallFunc.end())
            {
                try
                {
                    it->second(ev);
                }
                catch (const std::exception& e)
                {
                    std::cerr << "m_fdToCallFunc exception: " << e.what() << "\n";
                }
            }
            else
            {
                auto itConns = m_fdToConns.find(fd);
                if (itConns != m_fdToConns.end() && itConns->second)
                {
                    itConns->second->handeEventsEpoll(ev);
                }
                else
                {
                    std::cerr << "unknown fd " << fd << "\n";
                }
            }
        }
    }
}

void EpollManager::addTcpConnection(int fd, std::shared_ptr<TCPConnection> conn)
{
    if (conn)
    {
        m_fdToConns[fd] = std::move(conn);
    }
}

void EpollManager::delTcpConnection(int fd)
{
    m_fdToConns.erase(fd);
}
