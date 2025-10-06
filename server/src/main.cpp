/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** main.cpp
*/
#include "../include/network/Protocol.hpp"
#include "../include/Error.hpp"
#include "../include/network/Server.hpp"  // Utilisation de notre version temporaire
#include <iostream>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <port>" << std::endl;
        return 1;  // Erreur simple plutôt que throw pour éviter les dépendances
    }
    Server server(std::atoi(argv[1]));
    server.run();
    std::cout << "r-type_server starting on port " << argv[1] << std::endl;
    return 0;

}