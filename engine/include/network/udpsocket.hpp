/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** udpsocket.hpp
*/

// include/network/UdpSocket.hpp

#include <string>
#include <vector>
#include <stdexcept>
#include <arpa/inet.h>
#include <unistd.h>

class UdpSocket {
public:
    UdpSocket();
    ~UdpSocket();

    void bindSocket(int port);
    void sendTo(const std::vector<uint8_t>& data, const std::string& host, int port);
    ssize_t receiveFrom(std::vector<uint8_t>& buffer, std::string& senderHost, int& senderPort);
    void closeSocket();

private:
    int sockfd;
    bool isbounded;
};
