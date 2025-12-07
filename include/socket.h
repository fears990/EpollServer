#pragma once
#include <fcntl.h>
#include <netinet/in.h>
#include <unistd.h>

constexpr int INVALID_SOCKET                  = -1;
using CloseSocketFunc                         = int (*)(int);
static constexpr CloseSocketFunc close_socket = ::close;

class Socket
{
public:
    Socket() = default;
    explicit Socket(int fd);
    Socket(Socket&& other) noexcept;
    Socket& operator=(Socket&& other) noexcept;
    Socket(const Socket&)            = delete;
    Socket& operator=(const Socket&) = delete;
    ~Socket();

    /// Возвращает fd.
    /// @return
    /// int  - файловый дискриптор.
    int  getFd() const;

    /// RAII закрывает соединение.
    void close();

private:
    int m_fd = INVALID_SOCKET;

    // static bool SetReuseAddr(int fd);
    static bool setNonBlocking(int fd);
};
