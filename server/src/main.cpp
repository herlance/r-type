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

int main() {
    Server server(12345);
    server.run();
    return 0;
}
