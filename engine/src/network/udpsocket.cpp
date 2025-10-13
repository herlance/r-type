/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** udpsocket.cpp
*/

#include "../../include/network/udpsocket.hpp"
#include <iostream>
#include <cstring>
#include <stdexcept>

#ifdef _WIN32
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif
    #ifndef NOMINMAX
        #define NOMINMAX
    #endif
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #include <windows.h>
#else
    #include <fcntl.h>
    #include <netdb.h>
    #include <unistd.h>
    #include <arpa/inet.h>
#endif

/**
 * @file UdpSocket.cpp
 * @brief Implémentation d'un socket UDP non bloquant pour envoyer et recevoir des données.
 *
 * Cette classe permet de créer un socket UDP, le binder sur un port,
 * envoyer et recevoir des messages de manière non bloquante.
 */


#ifndef _WIN32
    #include <errno.h>
#endif

/**
 * @class UdpSocket
 * @brief Classe représentant un socket UDP non bloquant.
 *
 * Fournit les fonctionnalités suivantes :
 * - Création d'un socket UDP IPv4.
 * - Bind sur un port spécifique.
 * - Envoi et réception de données de manière non bloquante.
 */

/**
 * @brief Constructeur de UdpSocket
 *
 * Initialise le socket UDP en créant un socket IPv4 (AF_INET, SOCK_DGRAM)
 * et le met en mode non bloquant.
 *
 * @throws std::runtime_error si la création du socket échoue.
 */
UdpSocket::UdpSocket() : sockfd(static_cast<socket_handle>(-1)), isbounded(false) {
#ifdef _WIN32
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
        throw std::runtime_error("Erreur : impossible d'initialiser Winsock");
#endif

    // Création du socket UDP
    sockfd = static_cast<socket_handle>(socket(AF_INET, SOCK_DGRAM, 0));
    if (sockfd == static_cast<socket_handle>(-1)
#ifdef _WIN32
        || sockfd == INVALID_SOCKET
#endif
    )
        throw std::runtime_error("Erreur : impossible de créer le socket UDP");

#ifdef _WIN32
    u_long mode = 1;
    ioctlsocket(sockfd, FIONBIO, &mode);
#else
    fcntl(sockfd, F_SETFL, O_NONBLOCK);
#endif
}

/**
 * @brief Destructeur de UdpSocket
 *
 * Ferme le socket si il est ouvert.
 */
UdpSocket::~UdpSocket() {
    closeSocket();
#ifdef _WIN32
    WSACleanup();
#endif
}

/**
 * @brief Bind le socket sur un port spécifique
 *
 * @param port Port sur lequel binder le socket
 * @throws std::runtime_error si le bind échoue
 */
void UdpSocket::bindSocket(int port) {
    sockaddr_in addr{};               ///< Structure contenant l'adresse IP et le port
    addr.sin_family = AF_INET;         ///< Famille d'adresse IPv4
    addr.sin_addr.s_addr = INADDR_ANY; ///< Accepte toutes les interfaces locales
    addr.sin_port = htons(port);       ///< Convertit le port en format réseau (big-endian)

    if (bind(sockfd, (sockaddr*)&addr, sizeof(addr)) < 0) {
#ifdef _WIN32
        throw std::runtime_error("Erreur : impossible de binder le socket sur le port " + std::to_string(port));
#else
        throw std::runtime_error("Erreur : impossible de binder le socket sur le port " + std::to_string(port));
#endif
    }

    isbounded = true; ///< Marque le socket comme bindé
    std::cout << "[UDP] Socket bindé sur le port " << port << std::endl;
}

/**
 * @brief Envoie des données à une adresse IP et un port spécifiques
 *
 * @param data Données à envoyer
 * @param host Adresse IP du destinataire
 * @param port Port du destinataire
 * @throws std::runtime_error si l'envoi échoue ou si l'adresse est invalide
 */
void UdpSocket::sendTo(const std::vector<uint8_t>& data, const std::string& host, int port) {
    if (sockfd < 0)
        throw std::runtime_error("Erreur : socket non initialisé");

    sockaddr_in dest{};
    dest.sin_family = AF_INET;
    dest.sin_port = htons(port);

    if (inet_pton(AF_INET, host.c_str(), &dest.sin_addr) <= 0) {
        throw std::runtime_error("Erreur : adresse IP invalide (" + host + ")");
    }

    ssize_t sent = static_cast<ssize_t>(sendto(sockfd, reinterpret_cast<const char*>(data.data()), static_cast<int>(data.size()), 0, (sockaddr*)&dest, sizeof(dest)));
    if (sent < 0)
        throw std::runtime_error("Erreur lors de l'envoi UDP");
}

/**
 * @brief Reçoit des données depuis n'importe quel client
 *
 * @param buffer Buffer pour stocker les données reçues
 * @param senderHost Adresse IP du client qui envoie les données
 * @param senderPort Port du client
 * @return Nombre d'octets reçus, -1 si aucune donnée disponible
 * @throws std::runtime_error si le socket n'est pas initialisé
 */
ssize_t UdpSocket::receiveFrom(std::vector<uint8_t>& buffer, std::string& senderHost, int& senderPort) {
    if (sockfd < 0)
        throw std::runtime_error("Erreur : socket non initialisé");

    sockaddr_in sender{};
    socklen_t senderLen = sizeof(sender);

    // Lecture non bloquante
    ssize_t received = static_cast<ssize_t>(recvfrom(sockfd, reinterpret_cast<char*>(buffer.data()), static_cast<int>(buffer.size()), 0, (sockaddr*)&sender, &senderLen));

    if (received > 0) {
        char hostBuffer[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &sender.sin_addr, hostBuffer, sizeof(hostBuffer)); // Convertit IP binaire en string
        senderHost = hostBuffer;
        senderPort = ntohs(sender.sin_port); // Convertit le port en format hôte
    }

    return received; // -1 si aucune donnée, sinon le nombre d’octets lus
}
