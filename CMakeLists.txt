cmake_minimum_required(VERSION 3.20)
project(reactor)

set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_CXX_STANDARD 20)

add_library(reactor
    src/acceptor.cpp
    src/channel.cpp
    src/epoll_poller.cpp
    src/event_loop.cpp
    src/inet_address.cpp
    src/poller.cpp
    src/socket.cpp
)

target_include_directories(reactor PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_subdirectory(test)
