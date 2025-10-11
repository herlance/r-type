/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** main.cpp
*/

#include <iostream>
#include <memory>
#include "../include/engine/Entity.hpp"
#include "../include/systems/PhysicsSystem.hpp"
#include "../include/systems/InputSystem.hpp"

// int main() {
//     Engine engine;

//     // Ajout des systèmes
//     engine.addSystem(std::make_shared<InputSystem>());
//     engine.addSystem(std::make_shared<PhysicsSystem>());
//     engine.addSystem(std::make_shared<RenderSystem>());

//     // Création d'entités à l'aide de l'EntityFactory
//     auto player = EntityFactory::createPlayer(100, 200);
//     engine.addEntity(player);

//     // Création de quelques ennemis
//     auto enemy1 = EntityFactory::createEnemy(500, 100);
//     auto enemy2 = EntityFactory::createEnemy(600, 200);
//     engine.addEntity(enemy1);
//     engine.addEntity(enemy2);

//     // Création d'un missile tiré par le joueur
//     auto missile = EntityFactory::createMissile(110, 200, 300, 0); // Missile rapide se déplaçant vers la droite
//     engine.addEntity(missile);

//     // Boucle de jeu simulée
//     const float deltaTime = 0.1f; // Augmentons le deltaTime pour voir les mouvements plus clairement
//     for (int frame = 0; frame < 20; ++frame) {
//         std::cout << "Frame " << frame + 1 << ":\n";
//         engine.update(deltaTime);
//         std::cout << "--------------------------\n";
//     }

//     return 0;
// }

#include "../include/network/udpsocket.hpp"
#include "../src/network/udpsocket.cpp"

#include <iostream>
#include <thread>
#include <chrono>
#include <cassert>

int main()
{
    try {
        UdpSocket server;
        UdpSocket client;

        int port = 5000;
        server.bindSocket(port);

        std::string message = "Hello UDP!";
        std::vector<uint8_t> data(message.begin(), message.end());

        // thread qui écoute côté serveur
        std::thread serverThread([&]() {
            std::string senderHost;
            int senderPort;
            std::vector<uint8_t> buffer;

            // attendre un peu le temps que le client envoie
            std::this_thread::sleep_for(std::chrono::milliseconds(100));

            ssize_t received = -1;
            while (received <= 0) {
                received = server.receiveFrom(buffer, senderHost, senderPort);
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }

            std::string receivedMsg(buffer.begin(), buffer.end());
            std::cout << "[Server] Received: " << receivedMsg << " from "
                      << senderHost << ":" << senderPort << std::endl;

            assert(receivedMsg == message);
        });

        // côté client
        client.sendTo(data, "127.0.0.1", port);
        std::cout << "[Client] Sent message to localhost:" << port << std::endl;

        serverThread.join();
        std::cout << "✅ UDP socket test passed!" << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "❌ Exception: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
