/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Server.hpp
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
#include <functional>
// Cross-platform socket includes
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
    typedef SOCKET socket_t;
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    typedef int socket_t;
#endif
#include "Protocol.hpp"
// Accès aux messages réseau sérialisés (Hello/Input/Snapshot)
#include "serialisation.hpp"

class Server {
    private:
        socket_t sock;
        Protocol protocol;
        int port;
        std::function<void(const sockaddr_in&, socklen_t)> _onClientHello;
        std::function<void(const sockaddr_in&, socklen_t)> _onClientDisconnect;
        std::function<void(const sockaddr_in&, socklen_t, const InputMsg&)> _onClientInput;

    public:
        Server(int po);
        ~Server();
        void run();
        void stop();
        void sendWelcome(sockaddr_in& client_addr, socklen_t addr_len);
        // Envoie un snapshot sérialisé à un client spécifique (UDP)
        void sendSnapshot(sockaddr_in& client_addr, socklen_t addr_len, const SnapshotMsg& snapshot);
        void setOnClientHello(std::function<void(const sockaddr_in&, socklen_t)> callback) { _onClientHello = std::move(callback); }
        void setOnClientDisconnect(std::function<void(const sockaddr_in&, socklen_t)> callback) { _onClientDisconnect = std::move(callback); }
        void setOnClientInput(std::function<void(const sockaddr_in&, socklen_t, const InputMsg&)> callback) { _onClientInput = std::move(callback); }
};
#endif /* SERVER_HPP */
