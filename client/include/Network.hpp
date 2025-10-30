/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Network.hpp
*/

#ifndef NETWORK_HPP
    #define NETWORK_HPP
    #pragma once

// Cross-platform socket includes (must come BEFORE any Windows/SFML headers)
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
    using socket_t = SOCKET;
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    using socket_t = int;
#endif

    #include <SFML/Network.hpp>
    #include <string>
    #include <iostream>
    #include <cstring>
    #include <thread>
    #include <mutex>
    #include <vector>
    #include <unordered_map>
    #include <chrono>
    #include "../include/Error.hpp"
    #include "../include/HUD.hpp"
    // #include "../include/AudioManager.hpp"  // Disabled for now
    #include "../include/Window.hpp"
    #include <SFML/Graphics.hpp>
    #include <SFML/Window.hpp>
    #include "../../engine/include/network/serialisation.hpp"

class Network {
    public:
        Network(const std::string& ip, int port);
        ~Network();
        void sendCommand();
        bool handler();

    private:
    socket_t sock;
    struct sockaddr_in serverAddr{};
};

#endif