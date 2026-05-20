#include "reactor/inet_address.h"

#include <arpa/inet.h>

#include <cstring>
#include <stdexcept>

namespace reactor {

InetAddress::InetAddress(uint16_t port, const std::string& ip) {
    std::memset(&addr_, 0, sizeof(addr_));
    addr_.sin_family = AF_INET;
    addr_.sin_port = htons(port);

    if (::inet_pton(AF_INET, ip.c_str(), &addr_.sin_addr) <= 0) {
        throw std::runtime_error("invalid IPv4 address: " + ip);
    }
}

std::string InetAddress::toIp() const {
    char buf[INET_ADDRSTRLEN] = "";
    ::inet_ntop(AF_INET, &addr_.sin_addr, buf, sizeof(buf));
    return buf;
}

std::string InetAddress::toIpPort() const {
    return toIp() + ":" + std::to_string(port());
}

uint16_t InetAddress::port() const {
    return ntohs(addr_.sin_port);
}

}  // namespace reactor
