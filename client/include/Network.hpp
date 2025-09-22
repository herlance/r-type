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
    #include <unistd.h>
    #include <arpa/inet.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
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