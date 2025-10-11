/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** udpsocket.cpp
*/

#include "../../include/network/udpsocket.hpp"
#include <iostream>
#include <cstring>
#include <fcntl.h>
#include <netdb.h>

UdpSocket::UdpSocket() : sockfd(-1), isbounded(false) {
    // Création du socket UDP
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0)
        throw std::runtime_error("Erreur : impossible de créer le socket UDP");

    // Mettre le socket en mode non bloquant
    fcntl(sockfd, F_SETFL, O_NONBLOCK);
}

UdpSocket::~UdpSocket() {
    closeSocket();
}

void UdpSocket::bindSocket(int port) {
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (bind(sockfd, (sockaddr*)&addr, sizeof(addr)) < 0) {
        throw std::runtime_error("Erreur : impossible de binder le socket sur le port " + std::to_string(port));
    }

    isbounded = true;
    std::cout << "[UDP] Socket bindé sur le port " << port << std::endl;
}

void UdpSocket::sendTo(const std::vector<uint8_t>& data, const std::string& host, int port) {
    if (sockfd < 0)
        throw std::runtime_error("Erreur : socket non initialisé");

    sockaddr_in dest{};
    dest.sin_family = AF_INET;
    dest.sin_port = htons(port);

    if (inet_pton(AF_INET, host.c_str(), &dest.sin_addr) <= 0) {
        throw std::runtime_error("Erreur : adresse IP invalide (" + host + ")");
    }

    ssize_t sent = sendto(sockfd, data.data(), data.size(), 0, (sockaddr*)&dest, sizeof(dest));
    if (sent < 0)
        throw std::runtime_error("Erreur lors de l'envoi UDP : " + std::string(strerror(errno)));
}

ssize_t UdpSocket::receiveFrom(std::vector<uint8_t>& buffer, std::string& senderHost, int& senderPort) {
    if (sockfd < 0)
        throw std::runtime_error("Erreur : socket non initialisé");

    sockaddr_in sender{};
    socklen_t senderLen = sizeof(sender);

    // Lecture non bloquante
    ssize_t received = recvfrom(sockfd, buffer.data(), buffer.size(), 0, (sockaddr*)&sender, &senderLen);

    if (received > 0) {
        char hostBuffer[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &sender.sin_addr, hostBuffer, sizeof(hostBuffer));
        senderHost = hostBuffer;
        senderPort = ntohs(sender.sin_port);
    }

    return received; // -1 si aucune donnée, sinon le nombre d’octets lus
