/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Server.cpp - Version simplifiée sans ECS
*/

#include "../../include/network/Server.hpp"
#include <sstream>
#include <iomanip>

// Static member initialization
std::atomic<bool> Server::shutdownRequested{false};

// Cross-platform socket initialization
#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    #define close_socket closesocket
    typedef int socklen_t;
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #include <signal.h>
    #define close_socket close
#endif

Server::Server(int po) : port(po), running(false)
{
#ifdef _WIN32
    // Initialize Winsock
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed" << std::endl;
        exit(EXIT_FAILURE);
    }
#endif

#ifndef _WIN32
    // Setup signal handler for graceful shutdown
    signal(SIGINT, Server::signalHandler);
    signal(SIGTERM, Server::signalHandler);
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

    std::cout << "[Server] Server started on port " << port << std::endl;
}

Server::~Server() {
    stop();
    if (sock != -1) {
        close_socket(sock);
    }
#ifdef _WIN32
    WSACleanup();
#endif
}

void Server::run() {
    running.store(true);
    shutdownRequested.store(false);

    std::cout << "[Server] Game server starting..." << std::endl;

    // Initialiser le GameState
    gameState.init();

    auto lastTime = std::chrono::steady_clock::now();

    while (running.load() && !shutdownRequested.load()) {
        auto currentTime = std::chrono::steady_clock::now();
        float deltaTime = std::chrono::duration<float>(currentTime - lastTime).count();
        lastTime = currentTime;

        // 1. Récupérer les inputs des clients
        processNetworkMessages();

        // 2. Mettre à jour le monde (boucle de jeu)
        gameState.update(deltaTime);

        // 3. Envoyer les snapshots aux clients
        gameState.sendSnapshotToClients();

        // 4. Vérifier les conditions de fin de jeu
        if (gameState.isGameOver()) {
            std::cout << "[Server] GAME OVER!" << std::endl;
            break;
        }

        // Petite pause pour éviter de surcharger le CPU
        std::this_thread::sleep_for(std::chrono::milliseconds(16)); // ~60 FPS
    }

    std::cout << "[Server] Game server stopped" << std::endl;
}

void Server::stop() {
    if (!running.load()) {
        return;
    }

    std::cout << "[Server] Shutting down..." << std::endl;
    running.store(false);
    shutdownRequested.store(true);

    std::cout << "[Server] Server stopped" << std::endl;
}

void Server::processNetworkMessages() {
    sockaddr_in client_addr{};
    socklen_t addr_len = sizeof(client_addr);
    char buffer[1024];

    // Utiliser select avec timeout pour ne pas bloquer
    fd_set readfds;
    FD_ZERO(&readfds);
    FD_SET(sock, &readfds);

    struct timeval tv;
    tv.tv_sec = 0;
    tv.tv_usec = 10000; // 10ms timeout

    int select_result = select(sock + 1, &readfds, nullptr, nullptr, &tv);

    if (select_result > 0) {
        int bytes_received = recvfrom(sock, buffer, sizeof(buffer), 0,
                                      (struct sockaddr*)&client_addr, &addr_len);

        if (bytes_received > 0) {
            MessageType type = static_cast<MessageType>(buffer[0]);

            std::cout << "[Server] Message received from " << getClientInfo(client_addr)
                      << " - Type: " << static_cast<int>(type)
                      << " - Size: " << bytes_received << " bytes" << std::endl;

            switch(type) {
                case MessageType::HELLO:
                    processHello(client_addr, addr_len);
                    break;
                case MessageType::INPUT:
                    processInput(buffer, bytes_received, client_addr, addr_len);
                    break;
                case MessageType::DISCONNECT:
                    processDisconnect(client_addr, addr_len);
                    break;
                default:
                    std::cout << "[Server] Unknown message type: " << static_cast<int>(type) << std::endl;
            }
        }
    }
}

void Server::processHello(const sockaddr_in& client_addr, socklen_t addr_len) {
    std::cout << "[Server] Processing HELLO from " << getClientInfo(client_addr) << std::endl;

    // Créer un joueur pour ce client
    int clientId = getClientIdFromAddr(client_addr);
    gameState.createPlayer(clientId);

    // Envoyer la confirmation
    char response[2];
    response[0] = static_cast<char>(MessageType::HELLO_ACK);
    response[1] = 0x01; // Version du protocole

    sendto(sock, response, sizeof(response), 0,
           (struct sockaddr*)&client_addr, addr_len);
    std::cout << "[Server] HELLO_ACK sent to " << getClientInfo(client_addr) << std::endl;
}

void Server::processInput(const char* buffer, int bytes_received,
                         const sockaddr_in& client_addr, socklen_t addr_len) {
    int clientId = getClientIdFromAddr(client_addr);

    // Parser les inputs (buffer[1] contient le premier input, etc.)
    for (int i = 1; i < bytes_received; ++i) {
        InputType input = static_cast<InputType>(buffer[i]);
        gameState.processInput(clientId, input);
    }

    std::cout << "[Server] Input processed for client " << clientId << std::endl;
}

void Server::processDisconnect(const sockaddr_in& client_addr, socklen_t addr_len) {
    int clientId = getClientIdFromAddr(client_addr);
    std::cout << "[Server] Client " << clientId << " disconnected" << std::endl;

    // TODO: Nettoyer les ressources du client
    // gameState.removePlayer(clientId);
}

void Server::sendWelcome(sockaddr_in& client_addr, socklen_t addr_len) {
    char response[1];
    response[0] = static_cast<char>(MessageType::HELLO_ACK);
    sendto(sock, response, 1, 0, (struct sockaddr*)&client_addr, addr_len);
    std::cout << "[Server] HELLO_ACK sent" << std::endl;
}

std::string Server::getClientInfo(const sockaddr_in& client_addr) const {
    char ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(client_addr.sin_addr), ip, INET_ADDRSTRLEN);
    int port = ntohs(client_addr.sin_port);

    std::stringstream ss;
    ss << ip << ":" << port;
    return ss.str();
}

int Server::getClientIdFromAddr(const sockaddr_in& client_addr) {
    // Pour l'instant, utiliser l'IP comme identifiant
    // TODO: Implémenter un système d'authentification/session
    char ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(client_addr.sin_addr), ip, INET_ADDRSTRLEN);
    return std::hash<std::string>{}(ip); // Simple hash pour l'exemple
}

void Server::signalHandler(int signal) {
    std::cout << "[Server] Signal " << signal << " received, shutting down..." << std::endl;
    shutdownRequested.store(true);
}
