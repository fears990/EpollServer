cmake_minimum_required(VERSION 3.22)

project(EpollServer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(EpollServer main.cpp
    include/socket.h
    source/socket.cpp
    include/server_socket.h
    source/server_socket.cpp
    include/tcp_connection.h
    source/tcp_connection.cpp
    include/epoll_manager.h
    source/epoll_manager.cpp
    include/server.h
    source/server.cpp
    include/parser.h
    source/parser.cpp
    include/server_stats.h
    source/server_stats.cpp
    include/tcp_command_handle.h
    source/tcp_command_handle.cpp
    include/udp_command_handle.h
    source/udp_command_handle.cpp)

include(GNUInstallDirs)
install(TARGETS EpollServer
    #LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION /usr/local/bin
)

install(FILES EpollServer.service
        DESTINATION /etc/systemd/system)
