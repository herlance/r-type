/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** main.cpp
*/
#include "../include/network/Protocol.hpp"
#include "../include/Error.hpp"
#include "../../engine/include/network/Server.hpp"
#include <iostream>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <port>" << std::endl;
        throw Error("Invalid arguments");
    }
    Server server(std::atoi(argv[1]));
    server.run();
    std::cout << "r-type_server starting on port " << argv[1] << std::endl;
    return 0;

}