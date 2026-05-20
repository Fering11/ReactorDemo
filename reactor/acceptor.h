#ifndef REACTOR_ACCEPTOR_H
#define REACTOR_ACCEPTOR_H

#include "reactor/channel.h"
#include "reactor/inet_address.h"
#include "reactor/noncopyable.h"
#include "reactor/socket.h"

#include <functional>

namespace reactor {

class EventLoop;

class Acceptor : Noncopyable {
public:
    using NewConnectionCallback = std::function<void(int sockfd, const InetAddress& peerAddr)>;

    Acceptor(EventLoop* loop, const InetAddress& listenAddr, bool reusePort = true);
    ~Acceptor();

    void setNewConnectionCallback(NewConnectionCallback cb) {
        newConnectionCallback_ = std::move(cb);
    }

    void listen();
    bool listening() const { return listening_; }

private:
    void handleRead();

    EventLoop* loop_;
    Socket acceptSocket_;
    Channel acceptChannel_;
    NewConnectionCallback newConnectionCallback_;
    bool listening_;
};

}  // namespace reactor

#endif
