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
    typedef int socket_t;
#endif
#include "Protocol.hpp"

class Server {
    private:
        socket_t sock;
        Protocol protocol;
        int port;

    public:
        Server(int po);
        ~Server();
        void run();
        void stop();
        void sendWelcome(sockaddr_in& client_addr, socklen_t addr_len);
};
#endif /* SERVER_HPP */
