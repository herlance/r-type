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
#include <csignal>
#include <unordered_map>
#include <string>

static constexpr std::uint16_t HUB_DEFAULT_PORT = 4242;
static constexpr std::uint16_t GAME_DEFAULT_PORT = 12345;

int main() {
    try {
    // Évite que le processus soit tué si la sortie standard est fermée (ex: `| head`)
    std::signal(SIGPIPE, SIG_IGN);
        rtype::hub::HubServer hub(HUB_DEFAULT_PORT);
        hub.start();

        Server gameServer(GAME_DEFAULT_PORT);

        GameState gameState;
        gameState.init();
        gameState.setNetworkServer(&gameServer);

        // Association endpoint -> player info pour nettoyage correct à la déconnexion
        struct ClientInfo { int clientId; std::string playerId; };
        std::unordered_map<std::string, ClientInfo> endpointMap;
        auto endpointKey = [](const sockaddr_in& a) {
            return std::string(inet_ntoa(a.sin_addr)) + ":" + std::to_string(ntohs(a.sin_port));
        };

        gameServer.setOnClientHello([&hub, &gameState, &gameServer, &endpointMap, &endpointKey](const sockaddr_in& addr, socklen_t addrLen) {
            (void)addrLen;
            std::cout << "[Server] New client from " << inet_ntoa(addr.sin_addr) << ":" << ntohs(addr.sin_port) << std::endl;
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
            endpointMap[endpointKey(addr)] = ClientInfo{assignedClientId, std::to_string(assignedClientId)};
        });

        gameState.setOnClientRemoved([&](const sockaddr_in& addr){
            // Quand le dernier endpoint est retiré, stopper l'activité de jeu
            if (!gameState.hasClients()) {
                // Vider les entités/état pour éviter les logs/logic
                gameState.init(); // réinitialise sans auto-spawn
            }
        });

        gameServer.setOnClientDisconnect([&hub, &gameState, &endpointMap, &endpointKey](const sockaddr_in& addr, socklen_t addrLen) {
            (void)addrLen;
            gameState.touchClient(addr);
            auto key = endpointKey(addr);
            if (auto it = endpointMap.find(key); it != endpointMap.end()) {
                // Mise à jour du hub (décrémenter le nombre de joueurs)
                hub.removePlayer(it->second.playerId);
                // Retirer des destinataires de snapshots
                gameState.removeClient(addr, addrLen);
                // Optionnel: retirer le joueur de la logique de jeu
                gameState.removePlayer(it->second.clientId);
                endpointMap.erase(it);
                std::cout << "[Server] Client cleanup done for " << key << std::endl;
            } else {
                // Fail-safe: retirer au moins l'endpoint des snapshots
                gameState.removeClient(addr, addrLen);
                std::cout << "[Server] Client disconnect (unknown mapping) for " << key << std::endl;
            }
        });

        // Boucle principale simple: fait tourner la logique de jeu et envoie des snapshots périodiques
        auto last = std::chrono::steady_clock::now();
        const float tickDt = 1.0f / 60.0f;
        float accum = 0.0f;
        int snapshotCounter = 0;
        const int snapshotIntervalTicks = 3; // ~20 Hz

        std::thread netThread([&]() {
            // Garde la réception UDP dans son thread comme avant
            gameServer.run();
        });

        while (true) {
            auto now = std::chrono::steady_clock::now();
            float dt = std::chrono::duration<float>(now - last).count();
            last = now;
            accum += dt;
            // Update logique à 60 FPS
            while (accum >= tickDt) {
                gameState.update(tickDt);
                accum -= tickDt;
                if ((++snapshotCounter % snapshotIntervalTicks) == 0) {
                    if (gameState.hasClients()) {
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
