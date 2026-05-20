#include "reactor/acceptor.h"

#include "reactor/event_loop.h"

#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <iostream>

namespace reactor {

Acceptor::Acceptor(EventLoop* loop, const InetAddress& listenAddr, bool reusePort)
    : loop_(loop),
      acceptSocket_(createNonblockingSocket()),
      acceptChannel_(loop, acceptSocket_.fd()),
      listening_(false) {
    acceptSocket_.setReuseAddr(true);
    acceptSocket_.setReusePort(reusePort);
    acceptSocket_.bindAddress(listenAddr);
    acceptChannel_.setReadCallback([this] { handleRead(); });
}

Acceptor::~Acceptor() {
    if (listening_) {
        acceptChannel_.disableAll();
    }
    acceptChannel_.remove();
}

void Acceptor::listen() {
    loop_->assertInLoopThread();
    listening_ = true;
    acceptSocket_.listen();
    acceptChannel_.enableReading();
}

void Acceptor::handleRead() {
    loop_->assertInLoopThread();

    InetAddress peerAddr;
    int connfd = acceptSocket_.accept(&peerAddr);
    if (connfd >= 0) {
        if (newConnectionCallback_) {
            newConnectionCallback_(connfd, peerAddr);
        } else {
            ::close(connfd);
        }
        return;
    }

    if (errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR) {
        std::cerr << "accept failed: " << std::strerror(errno) << '\n';
    }
}

}  // namespace reactor
