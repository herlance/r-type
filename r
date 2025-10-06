/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** main.cpp
*/
#include "../include/network/Protocol.hpp"
#include "../include/Error.hpp"
#include "../include/hub/HubServer.hpp"
#include "../../engine/include/network/Server.hpp"
#include "../../engine/include/network/serialisation.hpp"
#include "../../engine/include/engine/Entity.hpp"
#include "../../engine/include/engine/Engine.hpp"
#include "../../engine/include/components/PositionComponent.hpp"
#include "../../engine/include/components/VelocityComponent.hpp"
#include "../../engine/include/systems/InputSystem.hpp"
#include "../../engine/include/systems/PhysicsSystem.hpp"
#include <csignal>
#include <chrono>
#include <iostream>
#include <string>
#include <thread>
#include <memory>

namespace {
std::atomic_bool g_shouldStop {false};

void signalHandler(int)
{
    g_shouldStop.store(true);
}
}

int main(int argc, char** argv)
{
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <port>" << std::endl;
        throw Error("Invalid arguments");
    }

    const int port = std::atoi(argv[1]);
    if (port <= 0) {
        throw Error("Invalid port number");
    }

    std::signal(SIGINT, signalHandler);
    std::signal(SIGTERM, signalHandler);

    rtype::hub::HubServer hub(static_cast<std::uint16_t>(port));
    hub.start();
    Server server(std::atoi(argv[1]));

    server.setOnClientHello([&hub, port](const sockaddr_in& clientAddr, socklen_t) {
        char ipBuffer[INET_ADDRSTRLEN] = {0};
        if (inet_ntop(AF_INET, &clientAddr.sin_addr, ipBuffer, sizeof(ipBuffer)) == nullptr) {
            std::snprintf(ipBuffer, sizeof(ipBuffer), "unknown");
        }
        const std::uint16_t clientPort = ntohs(clientAddr.sin_port);
        std::string playerId = std::string(ipBuffer) + ":" + std::to_string(clientPort);

        rtype::hub::PlayerSession session;
        session.playerId = playerId;
        session.displayName = playerId;
        hub.upsertPlayer(std::move(session));

        std::string assignedRoomId;
        auto rooms = hub.listRooms();
        for (const auto& room : rooms) {
            if (hub.assignPlayerToRoom(playerId, room.roomId)) {
                assignedRoomId = room.roomId;
                break;
            }
        }

        if (assignedRoomId.empty()) {
            assignedRoomId = hub.createRoom(ipBuffer, static_cast<std::uint16_t>(port), 4);
            hub.assignPlayerToRoom(playerId, assignedRoomId);
        }

        std::cout << "[Hub] Player " << playerId << " assigned to room " << assignedRoomId << std::endl;
    });

    server.run();
    std::cout << "[Hub] Running on port " << port << std::endl;
    while (!g_shouldStop.load()) {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    std::cout << "[Hub] Shutdown requested" << std::endl;
    hub.stop();

    return 0;
}
