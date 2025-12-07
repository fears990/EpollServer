#include "../include/socket.h"

void Socket::close()
{
    if (m_fd >= 0)
    {
        close_socket(m_fd);
        m_fd = INVALID_SOCKET;
    }
}

bool Socket::setNonBlocking(int fd)
{
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags == INVALID_SOCKET)
        return false;
    if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) == INVALID_SOCKET)
        return false;
    return true;
}

Socket::Socket(int fd)
    : m_fd(fd)
{
    setNonBlocking(m_fd);
}

Socket::Socket(Socket&& other) noexcept
    : m_fd(other.m_fd)
{
    other.m_fd = INVALID_SOCKET;
}

Socket& Socket::operator=(Socket&& other) noexcept
{
    if (this != &other)
    {
        if (m_fd >= 0)
        {
            close_socket(m_fd);
        }
        m_fd       = other.m_fd;
        other.m_fd = INVALID_SOCKET;
    }
    return *this;
}

Socket::~Socket()
{
    close();
}

int Socket::getFd() const
{
    return m_fd;
}
