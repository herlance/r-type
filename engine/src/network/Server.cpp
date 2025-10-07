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
    // By default we keep the socket in blocking mode so the server will
    // wait indefinitely for client messages. Previously a recv timeout
    // of 5s was configured which caused the server to stop if no client
    // connected quickly. Removing the timeout makes behavior match the
    // expectation: server waits for clients.
    std::cout << "Server started on port " << port << " (blocking recv)" << std::endl;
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
            std::cout << "Timeout atteint, arrêt du serveur" << std::endl;
            break;
        }
        if (bytes_received > 0) {
            MessageType type = static_cast<MessageType>(buffer[0]);
            switch(type) {
                case MessageType::HELLO:
                    if (_onClientHello) {
                        _onClientHello(client_addr, addr_len);
                    }
                    sendWelcome(client_addr, addr_len);
                    break;
                case MessageType::DISCONNECT:
                    std::cout << "Client déconnecté" << std::endl;
                    stop();
                    running = false;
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
