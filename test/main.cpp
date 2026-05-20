#include "reactor/acceptor.h"
#include "reactor/event_loop.h"

#include <cerrno>
#include <cstring>
#include <iostream>
#include <sys/socket.h>
#include <unistd.h>

namespace {

void closeClient(reactor::Channel* client) {
    client->disableAll();
    client->remove();
    ::close(client->fd());
}

}  // namespace

int main() {
    reactor::EventLoop loop;
    reactor::Acceptor acceptor(&loop, reactor::InetAddress(9981));

    acceptor.setNewConnectionCallback([&loop](int sockfd, const reactor::InetAddress&) {
        auto* client = new reactor::Channel(&loop, sockfd);

        client->setReadCallback([client]() {
            char buffer[1024];

            while (true) {
                ssize_t recvLen = ::recv(client->fd(), buffer, sizeof(buffer), 0);
                if (recvLen > 0) {
                    ssize_t sent = 0;
                    while (sent < recvLen) {
                        ssize_t sendLen = ::send(client->fd(), buffer + sent, recvLen - sent, 0);
                        if (sendLen > 0) {
                            sent += sendLen;
                        } else if (sendLen < 0 && errno == EINTR) {
                            continue;
                        } else if (sendLen < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
                            break;
                        } else {
                            std::cerr << "send failed: " << std::strerror(errno) << '\n';
                            closeClient(client);
                            return;
                        }
                    }
                } else if (recvLen == 0) {
                    closeClient(client);
                    return;
                } else {
                    if (errno == EINTR) {
                        continue;
                    }
                    if (errno == EAGAIN || errno == EWOULDBLOCK) {
                        break;
                    }

                    std::cerr << "recv failed: " << std::strerror(errno) << '\n';
                    closeClient(client);
                    return;
                }
            }
        });

        client->setCloseCallback([client]() {
            closeClient(client);
        });
        client->setErrorCallback([client]() {
            closeClient(client);
        });

        client->enableReading();
    });

    acceptor.listen();
    loop.loop();
    return 0;
}
