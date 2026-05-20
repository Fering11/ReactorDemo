#include "reactor/socket.h"

#include "reactor/inet_address.h"

#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <stdexcept>

namespace reactor {

namespace {

void throwSystemError(const char* message) {
    throw std::runtime_error(std::string(message) + ": " + std::strerror(errno));
}

}  // namespace

int createNonblockingSocket() {
    int sockfd = ::socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK | SOCK_CLOEXEC, IPPROTO_TCP);
    if (sockfd < 0) {
        throwSystemError("socket failed");
    }
    return sockfd;
}

Socket::~Socket() {
    ::close(sockfd_);
}

void Socket::bindAddress(const InetAddress& localAddr) {
    if (::bind(sockfd_, reinterpret_cast<const sockaddr*>(localAddr.addr()), localAddr.addrLen()) < 0) {
        throwSystemError("bind failed");
    }
}

void Socket::listen() {
    if (::listen(sockfd_, SOMAXCONN) < 0) {
        throwSystemError("listen failed");
    }
}

int Socket::accept(InetAddress* peerAddr) {
    sockaddr_in addr{};
    socklen_t addrLen = sizeof(addr);
    int connfd = ::accept4(
        sockfd_,
        reinterpret_cast<sockaddr*>(&addr),
        &addrLen,
        SOCK_NONBLOCK | SOCK_CLOEXEC);

    if (connfd >= 0) {
        *peerAddr = InetAddress(addr);
    }

    return connfd;
}

void Socket::shutdownWrite() {
    if (::shutdown(sockfd_, SHUT_WR) < 0) {
        throwSystemError("shutdownWrite failed");
    }
}

void Socket::setReuseAddr(bool on) {
    int optval = on ? 1 : 0;
    if (::setsockopt(sockfd_, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) < 0) {
        throwSystemError("setsockopt SO_REUSEADDR failed");
    }
}

void Socket::setReusePort(bool on) {
    int optval = on ? 1 : 0;
    if (::setsockopt(sockfd_, SOL_SOCKET, SO_REUSEPORT, &optval, sizeof(optval)) < 0) {
        throwSystemError("setsockopt SO_REUSEPORT failed");
    }
}

void Socket::setKeepAlive(bool on) {
    int optval = on ? 1 : 0;
    if (::setsockopt(sockfd_, SOL_SOCKET, SO_KEEPALIVE, &optval, sizeof(optval)) < 0) {
        throwSystemError("setsockopt SO_KEEPALIVE failed");
    }
}

}  // namespace reactor
