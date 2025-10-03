/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** main.cpp
*/
#include "../include/network/Protocol.hpp"
#include "../include/Error.hpp"
#include "../../engine/include/network/Server.hpp"
#include "../../engine/include/network/serialisation.hpp"

#include <iostream>

int main(int argc, char** argv)
{
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <port>" << std::endl;
        throw Error("Invalid arguments");
    }
    Server server(std::atoi(argv[1]));
    server.run();
    std::cout << "r-type_server starting on port " << argv[1] << std::endl;
    
    HelloMsg hello{"Anne", 1};
    auto bufHello = Serializer::serializeHello(hello);
    HelloMsg hello2 = Serializer::deserializeHello(bufHello);

    std::cout << "[HELLO] Name=" << hello2.playerName
              << " Version=" << (int)hello2.version << std::endl;

    // ==== TEST INPUT ====
    InputMsg in{42, 1, -1, 0};
    auto bufIn = Serializer::serializeInput(in);
    InputMsg in2 = Serializer::deserializeInput(bufIn);

    std::cout << "[INPUT] PlayerId=" << (int)in2.playerId
              << " Shoot=" << (int)in2.shoot
              << " dx=" << (int)in2.dx
              << " dy=" << (int)in2.dy << std::endl;

    // ==== TEST SNAPSHOT ====
    SnapshotMsg snap;
    snap.entityCount = 2;
    snap.entities = {
        {1, 100, 200, 1},
        {2, -50, 75, 0}
    };

    auto bufSnap = Serializer::serializeSnapshot(snap);
    SnapshotMsg snap2 = Serializer::deserializeSnapshot(bufSnap);

    std::cout << "[SNAPSHOT] EntityCount=" << (int)snap2.entityCount << std::endl;
    for (auto &e : snap2.entities) {
        std::cout << "  EntityId=" << (int)e.entityId
                  << " Pos=(" << e.x << "," << e.y << ")"
                  << " State=" << (int)e.state << std::endl;
    }

    return 0;
}
