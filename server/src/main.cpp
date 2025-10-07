/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** main.cpp
*/
#include "../../engine/include/network/Protocol.hpp"
#include "../include/Error.hpp"
#include "../../engine/include/network/Server.hpp"
#include "../../engine/include/network/serialisation.hpp"

#include <iostream>

int main(int argc, char** argv) {
    int port = 12345;
    if (argc >= 2) {
        try {
            port = std::stoi(argv[1]);
        } catch (...) {
            std::cerr << "Port invalide, utilisation du port par défaut 12345" << std::endl;
        }
    }
    Server server(port);
    server.run();
    return 0;
}
