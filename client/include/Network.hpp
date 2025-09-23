/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Network.hpp
*/

#ifndef NETWORK_HPP
    #define NETWORK_HPP
    #pragma once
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
    #include "../include/AudioManager.hpp"
    #include "../include/Window.hpp"
    #include <SFML/Graphics.hpp>
    #include <SFML/Window.hpp>

// Cross-platform socket includes
#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
#endif

class Network {
    public:
        Network(const std::string& ip, int port);
        ~Network();
        void sendCommand();

    private:
        int sock;
        sockaddr_in serverAddr{};
};

#endif