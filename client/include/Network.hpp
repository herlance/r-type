/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Network.hpp
*/

#ifndef NETWORK_HPP
    #define NETWORK_HPP
    #pragma once

    // Prevent inclusion of old winsock.h before winsock2.h
    #ifdef _WIN32
        #ifndef WIN32_LEAN_AND_MEAN
            #define WIN32_LEAN_AND_MEAN
        #endif
        #ifndef _WINSOCKAPI_
            #define _WINSOCKAPI_
        #endif
        #ifndef NOMINMAX
            #define NOMINMAX
        #endif
        #include <winsock2.h>
        #include <ws2tcpip.h>
        #pragma comment(lib, "ws2_32.lib")
        typedef SOCKET socket_t;
        typedef int ssize_t;  // Define ssize_t for Windows
        #define CLOSE_SOCKET closesocket
        #define INVALID_SOCK INVALID_SOCKET
        #define SOCKET_ERR SOCKET_ERROR
    #else
        #include <sys/socket.h>
        #include <netinet/in.h>
        #include <arpa/inet.h>
        #include <unistd.h>
        typedef int socket_t;
        #define CLOSE_SOCKET close
        #define INVALID_SOCK (-1)
        #define SOCKET_ERR (-1)
    #endif

    #include <string>
    #include <cstring>

class Network {
    public:
        Network(const std::string& ip, int port);
        ~Network();
        void sendCommand();

    private:
        socket_t sock;
        sockaddr_in serverAddr{};
};

#endif