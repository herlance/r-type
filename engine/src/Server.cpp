/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Server.cpp
*/

#include "../include/network/Server.hpp"

Server::Server(int po) : port(po)
{
    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if (bind(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    std::cout << "Server started on port " << port << std::endl;
}

void Server::run() {
    while (true) {
        sockaddr_in client_addr{};
        socklen_t addr_len = sizeof(client_addr);
        char buffer[1024];
        int bytes_received = recvfrom(sock, buffer, sizeof(buffer), 0,
                                        (struct sockaddr*)&client_addr, &addr_len);
        if (bytes_received > 0) {
            MessageType type = static_cast<MessageType>(buffer[0]);
            switch(type) {
                case MessageType::HELLO:
                    sendWelcome(client_addr, addr_len);
                    break;
                default:
                    std::cout << "Message inconnu reçu" << std::endl;
            }
        }
    }
}

void Server::sendWelcome(sockaddr_in& client_addr, socklen_t addr_len) {
    char response[1];
    response[0] = static_cast<char>(MessageType::HELLO_ACK);
    sendto(sock, response, 1, 0, (struct sockaddr*)&client_addr, addr_len);
    std::cout << "HELLO_ACK envoyé" << std::endl;
}
