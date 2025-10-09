/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** udpsocket.cpp
*/

#include "../../include/network/udpsocket.hpp"

UdpSocket::UdpSocket() : sockfd(-1), isbounded(false)
{
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0)
        throw std::runtime_error("Failed to create UDPsocket");
}

UdpSocket::~UdpSocket()
{
    closeSocket();
}

void UdpSocket::bindSocket(int port)
{
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (bind(sockfd, (struct sockaddr*)&addr, sizeof(addr)) < 0)
        throw std::runtime_error("Failed to bind UDP socket");

    isbounded = true;
}

void UdpSocket::sendTo(const std::vector<uint8_t>& data, const std::string& host, int port)
{
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr(host.c_str());

    ssize_t send = sendto(sockfd, data.data(), data.size(), 0,
                          (struct sockaddr*)&addr, sizeof(addr));
    if (send < 0)
        perror("sendto failed");
}
