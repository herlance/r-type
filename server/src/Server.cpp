/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Server.cpp
*/

#include "Server.hpp"

Server::Server(int port) {
    _port = port;
    _running = false;
}

Server::~Server() {}

void Server::start()
{
    _running = true;
    while (_running) {
        handleIncomingMessages();
    }
}

void Server::stop()
{
    _running = false;
}

void Server::handleIncomingMessages()
{
    // TODO: Implement message handling logic
    // For now, just a placeholder to avoid linker errors
    std::cout << "Server is handling incoming messages..." << std::endl;
    // In a real implementation, this would:
    // - Poll for incoming network messages
    // - Process client connections
    // - Handle game state updates
}

void Server::handleDisconnect(int clientId)
{
    // TODO: Implement client disconnect handling
    std::cout << "Client " << clientId << " disconnected" << std::endl;
}
