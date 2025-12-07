#pragma once
#include "tcp_connection.h"
#include <functional>
#include <memory>
#include <sys/epoll.h>
#include <unordered_map>

constexpr int MAX_EVENTS = 50;

class EpollManager
{
public:
    using CallbackFunc = std::function<void(uint32_t events)>;

    EpollManager();
    ~EpollManager();

    /// Выполняет регистрацию в epoll.
    ///
    /// @param[in]  fd   - файловый дискриптор.
    /// @param[in]  events - событие для epoll.
    /// @param[in]  callback   - map, которая хранит fd и функцию которая будет вызвана для fd.
    ///
    /// @return
    /// true  - успешно зарегистрирован в epoll.
    /// false - регистрация закончилась с ошибкой.
    bool addEpollCtl(int fd, uint32_t events, CallbackFunc callback);

    /// Выполняет изменение событий в epoll..
    ///
    /// @param[in]  fd   - файловый дискриптор.
    /// @param[in]  events - событие для epoll.
    ///
    /// @return
    /// true  - изменение успешно перерегистрировано в epoll.
    /// false - перерегистрирование закончилась с ошибкой.
    bool modEpollCtl(int fd, uint32_t events);

    /// Выполняет удаление событий в epoll.
    ///
    /// @param[in]  fd   - файловый дискриптор.
    ///
    /// @return
    /// true  - событие успешно удалено из epoll.
    /// false - событие не удалено - ошибкой.
    bool delEpollCtl(int fd);

    /// Выполняет удаление события из двух map(если сокет tcp), из одной, если сокет udp.
    ///
    /// @param[in]  fd   - файловый дискриптор.
    ///
    /// @return
    /// true  - событие успешно удалено из epoll.
    /// false - событие не удалено - ошибкой.
    void delFomMaps(int fd);

    /// Основной цикл событий epoll.
    void run();

    /// Выполняет регистрацию объекта соединения tcp в m_fdToConns.
    ///
    /// @param[in]  fd   - файловый дискриптор.
    /// @param[in]  conn   -  соудинение tcp.
    void addTcpConnection(int fd, std::shared_ptr<TCPConnection> conn);

    /// Удаление объекта соединения для tcp.
    ///
    /// @param[in]  fd   - файловый дискриптор.
    void delTcpConnection(int fd);

private:
    int                                                     m_epollFd;
    bool                                                    m_running;
    std::unordered_map<int, CallbackFunc>                   m_fdToCallFunc;
    std::unordered_map<int, std::shared_ptr<TCPConnection>> m_fdToConns;
};
