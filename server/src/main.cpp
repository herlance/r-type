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
#include "../../engine/include/network/ChatMessage.hpp"
#include "../../engine/include/network/ChatSerializer.hpp"

#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>
#include <csignal>
#include <unordered_map>
#include <string>
#include <algorithm>

static constexpr std::uint16_t HUB_DEFAULT_PORT = 4243;
// static constexpr std::uint16_t GAME_DEFAULT_PORT = 12347;

namespace {
std::atomic<bool> g_shouldStop {false};

void handleShutdownSignal(int)
{
    g_shouldStop.store(true, std::memory_order_relaxed);
}
} // namespace

static int runServer(int ac, char** av)
{
    try {
    g_shouldStop.store(false, std::memory_order_relaxed);
    // Évite que le processus soit tué si la sortie standard est fermée (ex: `| head`)
    if (ac != 2) {
        std::cerr << "Usage: " << av[0] << " <server_port>" << std::endl;
        throw Error("Invalid arguments");
    }

    const int requestedPort = std::atoi(av[1]);
    if (requestedPort == 4242 || requestedPort < 1024 || requestedPort > 65535) {
        throw Error("Invalid port number");
    }
    std::signal(SIGINT, handleShutdownSignal);
    std::signal(SIGTERM, handleShutdownSignal);
#ifndef _WIN32
    std::signal(SIGPIPE, SIG_IGN);
#endif
    // Start the hub that tracks rooms and players
    rtype::hub::HubServer hub(HUB_DEFAULT_PORT);
    hub.setGamePort(static_cast<unsigned short>(requestedPort));
        hub.start();

        // Create the UDP game server
    Server gameServer(requestedPort);

        GameState gameState;
        gameState.init();
        gameState.setNetworkServer(&gameServer);

        // Association endpoint -> player info pour nettoyage correct à la déconnexion
        struct ClientInfo {
            int clientId;
            std::string playerName;
            sockaddr_in addr;
        };
        std::unordered_map<std::string, ClientInfo> endpointMap;
        auto endpointKey = [](const sockaddr_in& a) {
            char ip_str[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &a.sin_addr, ip_str, INET_ADDRSTRLEN);
            return std::string(ip_str) + ":" + std::to_string(ntohs(a.sin_port));
        };

    gameServer.setOnClientHello([&gameServer, &gameState, &endpointMap, &endpointKey](const sockaddr_in& addr, socklen_t addrLen, const HelloMsg& hello) {
            (void)addrLen;
            const auto key = endpointKey(addr);
            
            // Si ce endpoint (IP:port) est déjà enregistré, renvoyer juste le HELLO_ACK
            if (endpointMap.find(key) != endpointMap.end()) {
                char ip_str[INET_ADDRSTRLEN];
                inet_ntop(AF_INET, &addr.sin_addr, ip_str, INET_ADDRSTRLEN);
                std::cout << "[Server] HELLO re-received from already-registered client "
                          << ip_str << ":" << ntohs(addr.sin_port) << std::endl;
                if (!hello.playerName.empty()) {
                    endpointMap[key].playerName = hello.playerName;
                }
                gameState.touchClient(addr);
                gameState.registerClient(addr, addrLen);
                // Renvoyer le clientId existant
                int existingClientId = endpointMap[key].clientId;
                gameServer.sendWelcome(const_cast<sockaddr_in&>(addr), addrLen, existingClientId);
                return;
            }

            // Nouveau client : même si l'IP existe déjà, un port différent = nouveau joueur
            char ip_str[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &addr.sin_addr, ip_str, INET_ADDRSTRLEN);
            std::cout << "[Server] New client from " << ip_str << ":" << ntohs(addr.sin_port) << std::endl;
            static int fakeClientId = 1;
            int assignedClientId = fakeClientId++;
            gameState.createPlayer(assignedClientId, hello.playerName);

            // Enregistrer ce client pour les diffusions périodiques
            gameState.registerClient(addr, addrLen);
            gameState.touchClient(addr);

            // Mémoriser le mapping pour la déconnexion
            ClientInfo info{assignedClientId, hello.playerName, addr};
            endpointMap[key] = info;
            
            // Envoyer HELLO_ACK avec le clientId assigné
            std::cout << "[Server] Assigned clientId=" << assignedClientId << " to " << ip_str << ":" << ntohs(addr.sin_port) << std::endl;
            gameServer.sendWelcome(const_cast<sockaddr_in&>(addr), addrLen, assignedClientId);
        });

        auto cleanupEndpoint = [&](const sockaddr_in& addr) {
            auto key = endpointKey(addr);
            if (auto it = endpointMap.find(key); it != endpointMap.end()) {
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
                
                // Debug: vérifier que le msg.playerId correspond au clientId
                if (msg.playerId != clientId) {
                    std::cout << "[Server] WARNING: INPUT from clientId=" << clientId
                              << " but msg.playerId=" << static_cast<int>(msg.playerId) << std::endl;
                }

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

        // Handler pour les messages de chat
        gameServer.setOnClientChat([&](const sockaddr_in& addr, socklen_t addrLen, const std::vector<uint8_t>& chatData) {
            (void)addrLen;
            try {
                // Désérialiser le message reçu
                ChatMessage msg = ChatSerializer::deserialize(chatData);
                
                auto key = endpointKey(addr);
                if (auto it = endpointMap.find(key); it != endpointMap.end()) {
                    std::cout << "[Server] CHAT from " << msg.senderName << ": " << msg.content << std::endl;
                    
                    // Broadcast le message à tous les clients connectés
                    std::vector<uint8_t> packet;
                    packet.push_back(static_cast<uint8_t>(MessageType::CHAT));
                    
                    std::vector<uint8_t> serialized = ChatSerializer::serialize(msg);
                    packet.insert(packet.end(), serialized.begin(), serialized.end());
                    
                    // Envoyer à tous les clients
                    for (const auto& [clientKey, clientInfo] : endpointMap) {
                        gameServer.sendRaw(packet.data(), packet.size(), clientInfo.addr);
                    }
                    
                    std::cout << "[Server] Broadcasted chat message to " << endpointMap.size() << " clients" << std::endl;
                } else {
                    std::cout << "[Server] CHAT from unknown endpoint " << key << std::endl;
                }
            } catch (const std::exception& e) {
                std::cerr << "[Server] Failed to process chat message: " << e.what() << std::endl;
            }
        });

        // Handler pour les paquets VOICE (Opus frames) : on relaie aux autres clients
        // sequence counter per endpoint
        std::unordered_map<std::string, uint32_t> voiceSeqCounters;

        gameServer.setOnClientVoice([&](const sockaddr_in& addr, socklen_t addrLen, const std::vector<uint8_t>& voiceData) {
            (void)addrLen;
            try {
                auto key = endpointKey(addr);
                if (auto it = endpointMap.find(key); it != endpointMap.end()) {
                    // Debug log (size only)
                    std::cout << "[Server] VOICE from " << it->second.playerName << " size=" << voiceData.size() << " bytes" << std::endl;
                        // Build packet: [MessageType::VOICE][VoiceHeader][raw voice payload]
                        uint32_t seq = ++voiceSeqCounters[key];
                        using clock = std::chrono::steady_clock;
                        uint64_t ts = static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::milliseconds>(clock::now().time_since_epoch()).count());
                        VoiceHeader hdr{};
                        hdr.seq = seq;
                        hdr.timestamp_ms = ts;
                        hdr.senderId = it->second.clientId;
                        hdr.sampleRate = 48000;
                        hdr.frameSamples = 960;

                        std::vector<uint8_t> packet;
                        packet.push_back(static_cast<uint8_t>(MessageType::VOICE));
                        // serialize header little-endian
                        auto append_le = [&](auto val) {
                            using T = decltype(val);
                            uint8_t buf[sizeof(T)];
                            for (size_t i = 0; i < sizeof(T); ++i) buf[i] = (uint8_t)((val >> (8 * i)) & 0xFF);
                            packet.insert(packet.end(), buf, buf + sizeof(T));
                        };
                        append_le(hdr.seq);
                        append_le(hdr.timestamp_ms);
                        append_le(hdr.senderId);
                        append_le(hdr.sampleRate);
                        append_le(hdr.frameSamples);
                        packet.insert(packet.end(), voiceData.begin(), voiceData.end());

                        // Relay to all other clients (skip sender)
                        for (const auto& [clientKey, clientInfo] : endpointMap) {
                            if (clientKey == key) continue; // skip sender
                            gameServer.sendRaw(packet.data(), packet.size(), clientInfo.addr);
                        }
                } else {
                    std::cout << "[Server] VOICE from unknown endpoint " << key << std::endl;
                }
            } catch (const std::exception& e) {
                std::cerr << "[Server] Failed to process voice packet: " << e.what() << std::endl;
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

        while (!g_shouldStop.load(std::memory_order_relaxed)) {
            auto now = std::chrono::steady_clock::now();
            float dt = std::chrono::duration<float>(now - last).count();
            last = now;
            accum += dt;

            // Nettoyer les clients inactifs pour éviter l'envoi de snapshots fantômes
            gameState.pruneInactiveClients(3.0f);

            // Update logique à 60 FPS
            while (accum >= tickDt) {
                if (g_shouldStop.load(std::memory_order_relaxed)) {
                    break;
                }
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
            if (g_shouldStop.load(std::memory_order_relaxed)) {
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }

        gameServer.stop();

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

int main(int ac, char** av)
{
    return runServer(ac, av);
}
