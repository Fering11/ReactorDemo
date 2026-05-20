#ifndef REACTOR_SOCKET_H
#define REACTOR_SOCKET_H

#include "reactor/noncopyable.h"

namespace reactor {

class InetAddress;

class Socket : Noncopyable {
public:
    explicit Socket(int sockfd) : sockfd_(sockfd) {}
    ~Socket();

    int fd() const { return sockfd_; }

    void bindAddress(const InetAddress& localAddr);
    void listen();
    int accept(InetAddress* peerAddr);
    void shutdownWrite();

    void setReuseAddr(bool on);
    void setReusePort(bool on);
    void setKeepAlive(bool on);

private:
    const int sockfd_;
};

int createNonblockingSocket();

}  // namespace reactor

#endif
