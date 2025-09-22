/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Server.cpp
*/

#include "Server.hpp"

Server::Server(int port) {
    _port = port;
    }

Server::~Server() {}

void Server::start()
{
    _running = true;
    while (_running) {
        handleIncomingMessages();
    }
}
