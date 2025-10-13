/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Server.cpp
*/

#include "../../include/network/Server.hpp"

// Cross-platform socket initialization
#ifdef _WIN32
    #ifndef _WIN32_WINNT
    #  define _WIN32_WINNT 0x0601
    #endif
    #ifndef WIN32_LEAN_AND_MEAN
    #  define WIN32_LEAN_AND_MEAN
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

Server::Server(int po) : port(po)
{
#ifdef _WIN32
    // Initialize Winsock
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed" << std::endl;
        exit(EXIT_FAILURE);
    }
#endif

    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
#ifdef _WIN32
        std::cerr << "socket failed: " << WSAGetLastError() << std::endl;
#else
        perror("socket failed");
#endif
        exit(EXIT_FAILURE);
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(static_cast<u_short>(port));

    if (bind(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
#ifdef _WIN32
        std::cerr << "bind failed: " << WSAGetLastError() << std::endl;
#else
        perror("bind failed");
#endif
        exit(EXIT_FAILURE);
    }
    struct timeval timeout;
    timeout.tv_sec = 1; // poll every second to allow responsive shutdown
    timeout.tv_usec = 0;
    if (setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0) {
        throw std::runtime_error("Erreur: setsockopt timeout échoué");
    }
    std::cout << "Server started on port " << port << std::endl;
}

Server::~Server() {
    if (sock != -1) {
        close_socket(sock);
    }
#ifdef _WIN32
    WSACleanup();
#endif
}

void Server::stop() {
    if (sock != -1) {
        close_socket(sock);
        sock = -1;
    }
}

void Server::run() {
    bool running = true;
    while (running) {
        sockaddr_in client_addr{};
        socklen_t addr_len = sizeof(client_addr);
        char buffer[1024];
        int bytes_received = recvfrom(sock, buffer, sizeof(buffer), 0,
                                        (struct sockaddr*)&client_addr, &addr_len);
        if (bytes_received < 0) {
            // timeout: continue loop to keep server alive
            continue;
        }
        if (bytes_received > 0) {
            MessageType type = static_cast<MessageType>(buffer[0]);
            switch(type) {
                case MessageType::HELLO:
                    // Répond d'abord par HELLO_ACK pour stabiliser le handshake côté client,
                    // puis déclenche la logique applicative.
                    sendWelcome(client_addr, addr_len);
                    if (_onClientHello) {
                        _onClientHello(client_addr, addr_len);
                    }
                    break;
                case MessageType::DISCONNECT:
                    std::cout << "Client déconnecté" << std::endl;
                    if (_onClientDisconnect) {
                        _onClientDisconnect(client_addr, addr_len);
                    }
                    break;
                case MessageType::INPUT:
                    if (_onClientInput) {
                        try {
                            std::cout << "INPUT reçu" << std::endl;
                            std::vector<uint8_t> payload(buffer, buffer + bytes_received);
                            InputMsg msg = Serializer::deserializeInput(payload);
                            _onClientInput(client_addr, addr_len, msg);
                        } catch (const std::exception& e) {
                            std::cerr << "Erreur de désérialisation INPUT: " << e.what() << std::endl;
                        }
                    }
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

void Server::sendSnapshot(sockaddr_in& client_addr, socklen_t addr_len, const SnapshotMsg& snapshot)
{
    // 1. Sérialiser le snapshot
    std::vector<uint8_t> payload = Serializer::serializeSnapshot(snapshot);
    // 2. Préfixer avec le type de message SNAPSHOT
    if (payload.empty()) {
        // s'assurer d'avoir au moins l'octet de type
        payload.push_back(static_cast<uint8_t>(MessageType::SNAPSHOT));
    } else {
        // Le serializer actuel n'ajoute pas le type; on l'insère en tête
        payload.insert(payload.begin(), static_cast<uint8_t>(MessageType::SNAPSHOT));
    }
    // 3. Envoyer via UDP
    ssize_t sent = sendto(sock, reinterpret_cast<const char*>(payload.data()), static_cast<int>(payload.size()), 0,
                          (struct sockaddr*)&client_addr, addr_len);
    if (sent < 0) {
        std::perror("sendto snapshot failed");
    } else {
        std::cout << "SNAPSHOT envoyé (" << sent << " bytes, entities="
                  << static_cast<int>(snapshot.entityCount) << ")" << std::endl;
    }
}

