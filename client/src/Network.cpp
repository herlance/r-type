/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Network.cpp
*/

#include "../include/Network.hpp"
#include <cstdint>

// Cross-platform socket includes
#ifdef _WIN32
    #ifndef _WIN32_WINNT
    #  define _WIN32_WINNT 0x0601
    #endif
    #ifndef WIN32_LEAN_AND_MEAN
    #  define WIN32_LEAN_AND_MEAN
    #endif
    #ifndef NOMINMAX
    #  define NOMINMAX
    #endif
    #include <winsock2.h>
    // Include mstcpip first to ensure dependent types are visible
    #include <mstcpip.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    #define close_socket closesocket
    typedef int socklen_t;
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
#ifdef _WIN32
    if (sock == INVALID_SOCKET)
        throw std::runtime_error("Erreur: impossible de créer le socket UDP");
#else
    if (sock == -1)
            throw std::runtime_error("Erreur: impossible de créer le socket UDP");
#endif
        std::memset(&serverAddr, 0, sizeof(serverAddr));
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(static_cast<u_short>(port));
        if (inet_pton(AF_INET, ip.c_str(), &serverAddr.sin_addr) <= 0)
            throw std::runtime_error("Erreur: adresse IP invalide");
}

Network::~Network()
{
#ifdef _WIN32
    if (sock != INVALID_SOCKET)
        close_socket(sock);
    WSACleanup();
#else
    if (sock != -1)
        close_socket(sock);
#endif
}

void Network::sendCommand()
{
    // Créer un message HELLO avec le protocole correct
    HelloMsg helloMsg;
    helloMsg.playerName = "Player";
    helloMsg.version = 1;

    // Sérialiser le message HELLO
    std::vector<uint8_t> message = Serializer::serializeHello(helloMsg);

    // Vérifier la taille du message avant l'envoi
    if (message.size() > static_cast<size_t>(std::numeric_limits<int>::max())) {
        throw std::runtime_error("Message trop grand pour sendto");
    }
    
    int sentBytes = sendto(sock, (const char*)message.data(), static_cast<int>(message.size()), 0,
                            (struct sockaddr*)&serverAddr, sizeof(serverAddr));
#ifdef _WIN32
    if (sentBytes == SOCKET_ERROR)
#else
    if (sentBytes == -1)
#endif
    {
        std::cerr << "Erreur: impossible d'envoyer la commande au serveur" << std::endl;
    } else {
        std::cout << "Commande envoyée au serveur" << std::endl;
    }
}

bool Network::handler()
{
    sendCommand();

    // Prépare le select avec timeout 2s
    fd_set readfds;
    FD_ZERO(&readfds);
    FD_SET(sock, &readfds);

    struct timeval tv;
    tv.tv_sec = 2;  
    tv.tv_usec = 0;

#ifdef _WIN32
    int activity = select(0, &readfds, NULL, NULL, &tv);  // Sur Windows, le premier paramètre est ignoré
#else
    int activity = select(sock + 1, &readfds, NULL, NULL, &tv);
#endif
    if (activity <= 0) {
        std::cerr << "Aucun serveur ne répond (timeout)" << std::endl;
        return false;
    }

    char buffer[32] = {0};
    socklen_t addrLen = sizeof(serverAddr);
    int recvBytes = recvfrom(sock, buffer, sizeof(buffer) - 1, 0,
                             (struct sockaddr*)&serverAddr, &addrLen);

    if (recvBytes > 0) {
        if (static_cast<uint8_t>(buffer[0]) == static_cast<uint8_t>(MessageType::HELLO_ACK)) { // HELLO_ACK = 0x02
            std::cout << "Serveur trouvé. Handler réussi" << std::endl;
            return true;
        } else {
            std::cerr << "Réponse inattendue du serveur: 0x"
                      << std::hex << (int)(uint8_t)buffer[0] << std::dec << std::endl;
        }
    } else {
        std::cerr << "Erreur de réception du serveur" << std::endl;
    }

    return false;
}
