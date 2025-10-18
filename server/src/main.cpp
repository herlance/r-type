/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** main.cpp - R-Type Server Entry Point and Main Game Loop
**
** This file contains the main server application that orchestrates:
** - Hub server for matchmaking and player management
** - Game server for UDP network communication
** - Game state management and logic processing
** - Client connection/disconnection handling
** - Real-time game loop with fixed timestep updates
*/
#include "../include/Error.hpp"
#include "../include/GameState.hpp"
#include "../include/hub/HubServer.hpp"
#include "../../engine/include/network/Server.hpp"
#include "../../engine/include/network/NetMessage.hpp"
#include "../../engine/include/network/serialisation.hpp"

#include <chrono>
#include <iostream>
#include <thread>
#include <csignal>
#include <unordered_map>
#include <string>
#include <algorithm>

static constexpr std::uint16_t HUB_DEFAULT_PORT = 4243;
// static constexpr std::uint16_t GAME_DEFAULT_PORT = 12347;

int main(int ac, char** av) {
    try {
    // Évite que le processus soit tué si la sortie standard est fermée (ex: `| head`)
    if (ac != 2) {
        std::cerr << "Usage: " << av[0] << " <server_port>" << std::endl;
        throw Error("Invalid arguments");
    } else if (std::atoi(av[1]) == 4242 || std::atoi(av[1]) < 1024 || std::atoi(av[1]) > 65535) {
        throw Error("Invalid port number");
    }
#ifndef _WIN32
    std::signal(SIGPIPE, SIG_IGN);
#endif
        // Start the hub that tracks rooms and players
        rtype::hub::HubServer hub(HUB_DEFAULT_PORT);
        hub.start();

        // Create the UDP game server
        Server gameServer(std::atoi(av[1]));

        GameState gameState;
        gameState.init();
        gameState.setNetworkServer(&gameServer);

        // Association endpoint -> player info pour nettoyage correct à la déconnexion
        struct ClientInfo {
            int clientId;
            std::string playerId;
            sockaddr_in addr;
        };
        std::unordered_map<std::string, ClientInfo> endpointMap;
        auto endpointKey = [](const sockaddr_in& a) {
            char ip_str[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &a.sin_addr, ip_str, INET_ADDRSTRLEN);
            return std::string(ip_str) + ":" + std::to_string(ntohs(a.sin_port));
        };

    gameServer.setOnClientHello([&hub, &gameState, &endpointMap, &endpointKey](const sockaddr_in& addr, socklen_t addrLen) {
            (void)addrLen;
            const auto key = endpointKey(addr);
            if (endpointMap.find(key) != endpointMap.end()) {
                char ip_str[INET_ADDRSTRLEN];
                inet_ntop(AF_INET, &addr.sin_addr, ip_str, INET_ADDRSTRLEN);
                std::cout << "[Server] HELLO ignored for already-registered client "
                          << ip_str << ":" << ntohs(addr.sin_port) << std::endl;
                gameState.touchClient(addr);
                gameState.registerClient(addr, addrLen);
                return;
            }

            auto existingIt = std::find_if(endpointMap.begin(), endpointMap.end(), [&](const auto& entry) {
                return entry.second.addr.sin_addr.s_addr == addr.sin_addr.s_addr;
            });
            if (existingIt != endpointMap.end()) {
                char ip_str[INET_ADDRSTRLEN];
                inet_ntop(AF_INET, &addr.sin_addr, ip_str, INET_ADDRSTRLEN);
                std::cout << "[Server] HELLO port update for client " << existingIt->second.clientId
                          << " (" << ip_str << ":" << ntohs(existingIt->second.addr.sin_port)
                          << " -> " << ntohs(addr.sin_port) << ")" << std::endl;
                ClientInfo info = existingIt->second;
                endpointMap.erase(existingIt);
                info.addr = addr;
                endpointMap[key] = info;
                gameState.registerClient(addr, addrLen);
                gameState.touchClient(addr);
                return;
            }

            char ip_str[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &addr.sin_addr, ip_str, INET_ADDRSTRLEN);
            std::cout << "[Server] New client from " << ip_str << ":" << ntohs(addr.sin_port) << std::endl;
            static int fakeClientId = 1;
            int assignedClientId = fakeClientId++;
            gameState.createPlayer(assignedClientId);


            rtype::hub::PlayerSession session;
            session.playerId = std::to_string(assignedClientId);
            session.displayName = "Player" + session.playerId;
            hub.upsertPlayer(std::move(session));

            // Enregistrer ce client pour les diffusions périodiques
            gameState.registerClient(addr, addrLen);
            gameState.touchClient(addr);

            // Mémoriser le mapping pour la déconnexion
            ClientInfo info{assignedClientId, std::to_string(assignedClientId), addr};
            endpointMap[key] = info;
        });

        auto cleanupEndpoint = [&](const sockaddr_in& addr) {
            auto key = endpointKey(addr);
            if (auto it = endpointMap.find(key); it != endpointMap.end()) {
                hub.removePlayer(it->second.playerId);
                gameState.removePlayer(it->second.clientId);
                endpointMap.erase(it);
                std::cout << "[Server] Client cleanup done for " << key << std::endl;
            } else {
                std::cout << "[Server] Client cleanup (unknown mapping) for " << key << std::endl;
            }

            if (!gameState.hasClients()) {
                gameState.init();
            }
        };

        gameState.setOnClientRemoved([&](const sockaddr_in& addr){
            cleanupEndpoint(addr);
        });

        gameServer.setOnClientDisconnect([&](const sockaddr_in& addr, socklen_t addrLen) {
            (void)addrLen;
            gameState.touchClient(addr);
            gameState.removeClient(addr, addrLen);
        });

        gameServer.setOnClientInput([&](const sockaddr_in& addr, socklen_t addrLen, const InputMsg& msg) {
            (void)addrLen;
            gameState.touchClient(addr);
            auto key = endpointKey(addr);
            if (auto it = endpointMap.find(key); it != endpointMap.end()) {
                int clientId = it->second.clientId;

                if (msg.dx < 0)
                    gameState.processInput(clientId, InputType::LEFT);
                else if (msg.dx > 0)
                    gameState.processInput(clientId, InputType::RIGHT);

                if (msg.dy < 0)
                    gameState.processInput(clientId, InputType::UP);
                else if (msg.dy > 0)
                    gameState.processInput(clientId, InputType::DOWN);

                if (msg.shoot)
                    gameState.processInput(clientId, InputType::SHOOT);
            } else {
                std::cout << "[Server] INPUT reçu pour endpoint inconnu " << key << std::endl;
            }
        });

        // Boucle principale simple: fait tourner la logique de jeu et envoie des snapshots périodiques
        auto last = std::chrono::steady_clock::now();
        const float tickDt = 1.0f / 60.0f;
        float accum = 0.0f;
        int snapshotCounter = 0;
        const int snapshotIntervalTicks = 3; // ~20 Hz

        std::thread netThread([&]() {
            // Run the UDP loop in its own thread
            gameServer.run();
        });

        while (true) {
            auto now = std::chrono::steady_clock::now();
            float dt = std::chrono::duration<float>(now - last).count();
            last = now;
            accum += dt;
            // Update logique à 60 FPS
            while (accum >= tickDt) {
                // Ne pas avancer la logique si aucun client connecté
                if (!gameState.hasClients()) {
                    accum -= tickDt;
                    continue;
                }
                // Advance the game simulation
                gameState.update(tickDt);
                accum -= tickDt;
                if ((++snapshotCounter % snapshotIntervalTicks) == 0) {
                    if (gameState.hasClients()) {
                        // Send the latest snapshot
                        gameState.broadcastSnapshot();
                    }
                }
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }

        netThread.join();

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
