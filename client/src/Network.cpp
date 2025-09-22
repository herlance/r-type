/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Network.cpp
*/

#include "../include/Network.hpp"

Network::Network(const std::string& ip, int port) 
{
        // Créer le socket UDP
        sock = socket(AF_INET, SOCK_DGRAM, 0);
        if (sock < 0)
            throw std::runtime_error("Erreur: impossible de créer le socket UDP");

        // Préparer l'adresse du serveur
        std::memset(&serverAddr, 0, sizeof(serverAddr));
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(port);
        if (inet_pton(AF_INET, ip.c_str(), &serverAddr.sin_addr) <= 0)
            throw std::runtime_error("Erreur: adresse IP invalide");
}
    
Network::~Network()
{
    if (sock >= 0)
        close(sock);
}

void Network::sendCommand()
{
    const char* message = "HELLO";
    ssize_t sentBytes = sendto(sock, message, std::strlen(message), 0,
                               (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    if (sentBytes < 0) {
        std::cerr << "Erreur: impossible d'envoyer la commande au serveur" << std::endl;
    } else {
        std::cout << "Commande envoyée au serveur" << std::endl;
    }
}
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                