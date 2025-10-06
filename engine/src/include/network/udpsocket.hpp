#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include <netinet/in.h>   // sockaddr_in
#include <unistd.h>       // close()

class UdpSocket {
public:
    UdpSocket();
    ~UdpSocket();

    bool bind(const std::string& ip, uint16_t port);
    bool sendTo(const std::vector<uint8_t>& data, const sockaddr_in& dest);
    std::vector<uint8_t> recvFrom(sockaddr_in& src);

private:
    int _fd;
};
