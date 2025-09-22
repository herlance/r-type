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
#include <sys/socket.h>
#include "Error.hpp"

class Server {
    public:
        Server(int port);
        ~Server();
    
        void start();
        void stop();
    
        void handleIncomingMessages();
        // void broadcastSnapshot(const Snapshot& snapshot);
    
    private:
        int _port;
        bool _running;
    
        // Map clientID -> session
        // std::unordered_map<int, std::unique_ptr<ClientSession>> _clients;
    
        // GameState _gameState;
    
        // void handleNewConnection(const NetMessage& msg);
        // void handleInput(int clientId, const NetMessage& msg);
        void handleDisconnect(int clientId);
    };

#endif /* SERVER_HPP */
