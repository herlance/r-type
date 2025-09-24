/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Server.hpp - Version simplifiée sans ECS
*/

#pragma once
#ifndef SERVER_HPP
#define SERVER_HPP
#include <iostream>
#include <cstdlib>
#include <cstddef>
#include <cassert>
#include <cstring>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstddef>
#include <cstdarg>
#include <cstdint>
#include <atomic>
#include <thread>
#include <chrono>
#include <mutex>
#include <condition_variable>

// Cross-platform socket includes
#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    typedef SOCKET socket_t;
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #include <signal.h>
    typedef int socket_t;
#endif
#include "Protocol.hpp"
#include "../../server/include/GameState.hpp"

class Server {
    private:
        socket_t sock;
        Protocol protocol;
        int port;
        std::atomic<bool> running;
        GameState gameState;

        // Configuration
        static constexpr int MAX_BUFFER_SIZE = 4096;

    public:
        Server(int po);
        ~Server();

        // Méthodes principales
        void run();
        void stop();
        bool isRunning() const { return running.load(); }

    private:
        // Traitement des messages réseau
        void processNetworkMessages();
        void processHello(const sockaddr_in& client_addr, socklen_t addr_len);
        void processInput(const char* buffer, int bytes_received,
                         const sockaddr_in& client_addr, socklen_t addr_len);
        void processDisconnect(const sockaddr_in& client_addr, socklen_t addr_len);
        void sendWelcome(sockaddr_in& client_addr, socklen_t addr_len);

        // Utilitaires
        std::string getClientInfo(const sockaddr_in& client_addr) const;
        int getClientIdFromAddr(const sockaddr_in& client_addr);

        // Gestion des signaux
        static void signalHandler(int signal);
        static std::atomic<bool> shutdownRequested;
};

#endif /* SERVER_HPP */
