/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Network.cpp
*/

#include "../include/Network.hpp"

// Cross-platform socket includes
#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    #define close_socket closesocket
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #define close_socket close
#endif

Network::Network(const std::string& ip, int port)
{
#ifdef _WIN32
    // Initialize Winsock
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        throw std::runtime_error("Erreur: impossible d'initialiser Winsock");
    }
#endif

        // Créer le socket UDP
        sock = socket(AF_INET, SOCK_DGRAM, 0);
        if (sock == -1)
            throw std::runtime_error("Erreur: impossible de créer le socket UDP");
        std::memset(&serverAddr, 0, sizeof(serverAddr));
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(port);
        if (inet_pton(AF_INET, ip.c_str(), &serverAddr.sin_addr) <= 0)
            throw std::runtime_error("Erreur: adresse IP invalide");
}

Network::~Network()
{
    if (sock != -1)
        close_socket(sock);
#ifdef _WIN32
    WSACleanup();
#endif
}

void Network::sendCommand()
{
    uint8_t message = 0x01;
    ssize_t sentBytes = sendto(sock, (const char*)&message, sizeof(message), 0,
                               (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    if (sentBytes == -1) {
        std::cerr << "Erreur: impossible d'envoyer la commande au serveur" << std::endl;
    } else {
        std::cout << "Commande envoyée au serveur" << std::endl;
    }
}
