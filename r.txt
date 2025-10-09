/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** main.cpp
*/
#include "../include/Error.hpp"
#include "../include/GameState.hpp"
#include "../include/hub/HubServer.hpp"
#include "../../engine/include/network/Server.hpp"
#include "../../engine/include/network/Protocol.hpp"
#include "../../engine/include/network/serialisation.hpp"

#include <chrono>
#include <iostream>
#include <thread>

static constexpr std::uint16_t HUB_DEFAULT_PORT = 4242;
static constexpr std::uint16_t GAME_DEFAULT_PORT = 12345;

int main() {
    try {
        rtype::hub::HubServer hub(HUB_DEFAULT_PORT);
        hub.start();

        Server gameServer(GAME_DEFAULT_PORT);

        GameState gameState;
        gameState.init();

        gameServer.setOnClientHello([&hub, &gameState](const sockaddr_in& addr, socklen_t addrLen) {
            (void)addrLen;
            std::cout << "[Server] New client from " << inet_ntoa(addr.sin_addr) << ":" << ntohs(addr.sin_port) << std::endl;
            static int fakeClientId = 1;
            gameState.createPlayer(fakeClientId++);

            rtype::hub::PlayerSession session;
            session.playerId = std::to_string(fakeClientId);
            session.displayName = "Player" + session.playerId;
            hub.upsertPlayer(std::move(session));
        });

        gameServer.run();

        hub.stop();
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Server fatal error: " << e.what() << std::endl;
        return 84;
    } catch (...) {
        std::cerr << "Server fatal error: unknown" << std::endl;
        return 84;
    }
}
