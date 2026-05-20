#ifndef REACTOR_INET_ADDRESS_H
#define REACTOR_INET_ADDRESS_H

#include <netinet/in.h>

#include <cstdint>
#include <string>

namespace reactor {

class InetAddress {
public:
    explicit InetAddress(uint16_t port = 0, const std::string& ip = "0.0.0.0");
    explicit InetAddress(const sockaddr_in& addr) : addr_(addr) {}

    const sockaddr_in* addr() const { return &addr_; }
    sockaddr_in* addr() { return &addr_; }
    socklen_t addrLen() const { return sizeof(addr_); }

    std::string toIp() const;
    std::string toIpPort() const;
    uint16_t port() const;

private:
    sockaddr_in addr_;
};

}  // namespace reactor

#endif
