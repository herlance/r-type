/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** GuiApp.cpp
*/
#include "../include/GuiApp.hpp"
#include <cstdint>
#include <iostream>
#include <thread>
#include <chrono>
#include <string>
#include "../include/MapManager.hpp"
#include "../include/InputManager.hpp"
#include "../include/SnapshotParser.hpp"
#include "../../engine/include/network/serialisation.hpp"

// Intégration ECS (moteur maison)
//#include "../../engine/include/engine/Engine.hpp"
#include "../../engine/include/engine/Entity.hpp"
#include "../../engine/include/components/VelocityComponent.hpp"
#include "../../engine/include/systems/MovementSystem.hpp"

GuiApp::GuiApp(unsigned int width, unsigned int height, const std::string& title,
                             unsigned short port)
        : window(width, height, title),
      running(true),
      serverIp("127.0.0.1"),
      serverPort(port)
{
    socket.bind(sf::Socket::AnyPort);
    unsigned short localPort = socket.getLocalPort();
    std::cout << "Client UDP bound to local port: " << localPort << std::endl;
    socket.setBlocking(false);
    // Send a HELLO from this UDP socket so server will send snapshots to this port
    {
        uint8_t hello = static_cast<uint8_t>(0x01); // MessageType::HELLO
        if (socket.send(&hello, sizeof(hello), serverIp, serverPort) != sf::Socket::Done) {
            std::cerr << "Warning: failed to send HELLO from GuiApp socket" << std::endl;
        } else {
            std::cout << "HELLO envoyé depuis GuiApp (port " << localPort << ")" << std::endl;
        }
    }
    
    mapPos = {0.f, 0.f};
    if (!mapTexture.loadFromFile("ressources/map.png")) {
        std::cerr << "Erreur: impossible de charger ressources/map.png" << std::endl;
    }
    mapSprite.setTexture(mapTexture);
    
    // Debug font/text
    if (!debugFont.loadFromFile("ressources/font.ttf")) {
        std::cerr << "Warning: cannot load debug font ressources/font.ttf" << std::endl;
    } else {
        debugText.setFont(debugFont);
        debugText.setCharacterSize(16);
        debugText.setFillColor(sf::Color::White);
        debugText.setPosition(sf::Vector2f(8.f, 8.f));
    }

    // if (!audio.loadMusic("bgm", "ressources/sounds/sound.ogg")) {
    //     std::cerr << "Erreur: impossible de charger ressources/sounds/sound.ogg" << std::endl;
    // } else {
    //     // audio.playMusic("bgm", true, 70.f);
    // }
}

GuiApp::~GuiApp()
{
    // Ensure run loop stops and audio is cleaned up
    running = false;
    try {
        audio.stopAllMusic();
    } catch (...) {
        // best-effort cleanup
    }
}

void GuiApp::run()
{
    sf::Clock clock;
    while (running && window.isOpen()) {
    float dt = clock.restart().asSeconds();
        window.pollEvents();
        audio.update();
        rtype::manageViewMap(mapSprite, mapPos, mapSpeed, dt);

    {
    auto actions = input.poll();
        if (!actions.empty()) {
            std::cout << "Detected actions:";
            for (auto& a : actions) {
                switch (a) {
                    case InputType::LEFT: std::cout << " LEFT"; break;
                    case InputType::RIGHT: std::cout << " RIGHT"; break;
                    case InputType::UP: std::cout << " UP"; break;
                    case InputType::DOWN: std::cout << " DOWN"; break;
                    case InputType::SHOOT: std::cout << " SHOOT"; break;
                }
            }
            std::cout << std::endl;

<<<<<<< HEAD
            sf::Packet packet;
            packet << std::string("INPUT");
            packet << static_cast<uint32_t>(actions.size());
            for (auto& action : actions) {
                packet << static_cast<uint8_t>(action);
            }
            if (socket.send(packet, serverIp, serverPort) != sf::Socket::Status::Done) {
                // ignore send failure for now
=======
            int8_t dx = 0;
            int8_t dy = 0;
            uint8_t shoot = 0;
            for (auto& action : actions) {
                switch (action) {
                    case InputType::LEFT: dx = -1; break;
                    case InputType::RIGHT: dx = 1; break;
                    case InputType::UP: dy = -1; break;
                    case InputType::DOWN: dy = 1; break;
                    case InputType::SHOOT: shoot = 2; break;
                }
            }

            InputMsg msg{};
            msg.playerId = 0;
            msg.shoot = shoot;
            msg.dx = dx;
            msg.dy = dy;

            auto payload = Serializer::serializeInput(msg);
            if (socket.send(payload.data(), payload.size(), serverIp, serverPort) != sf::Socket::Done) {
                std::cerr << "Erreur: impossible d'envoyer INPUT" << std::endl;
>>>>>>> 6b25c8afbd3cfe14dad9e00c13649355eed4789f
            }
        }
        // Non-blocking receive for snapshots
        {
            std::array<char, 4096> recvBuf{};
            std::size_t received = 0;
            std::optional<sf::IpAddress> sender;
            unsigned short senderPort = 0;
            sf::Socket::Status status = socket.receive(recvBuf.data(), recvBuf.size(), received, sender, senderPort);
            if (status == sf::Socket::Status::Done && received > 0) {
                const uint8_t* dataPtr = reinterpret_cast<const uint8_t*>(recvBuf.data());
                size_t dataSize = received;
                // If first byte is MessageType::SNAPSHOT (0x04), skip it
                if (dataSize >= 1 && dataPtr[0] == static_cast<uint8_t>(4)) {
                    dataPtr += 1;
                    dataSize -= 1;
                }
                try {
                    SnapshotParser parser(dataPtr, dataSize);
                    currentSnapshot = parser.parse();
                } catch (const std::exception& e) {
                    std::cerr << "Snapshot parse error: " << e.what() << std::endl;
                }
            }
        }

        window.clear();
        window.Handle().draw(mapSprite);

        // Draw players
        for (const auto& p : currentSnapshot.players) {
            sf::CircleShape s(12.f);
            s.setOrigin(sf::Vector2f(12.f, 12.f));
            s.setPosition(sf::Vector2f(p.x + mapPos.x, p.y + mapPos.y));
            s.setFillColor(sf::Color::Green);
            // printf("Player %d at (%.2f, %.2f)\n", p.id, p.x, p.y);
            window.Handle().draw(s);
        }
        // Draw enemies
        for (const auto& e : currentSnapshot.enemies) {
            sf::RectangleShape r(sf::Vector2f(28.f, 18.f));
            r.setOrigin(sf::Vector2f(14.f, 9.f));
            r.setPosition(sf::Vector2f(e.x + mapPos.x, e.y + mapPos.y));
            r.setFillColor(sf::Color::Red);
            // printf("Enemy %d at (%.2f, %.2f)\n", e.id, e.x, e.y);
            window.Handle().draw(r);
        }
        // Draw projectiles
        for (const auto& pr : currentSnapshot.projectiles) {
            sf::CircleShape c(4.f);
            c.setOrigin(sf::Vector2f(4.f, 4.f));
            c.setPosition(sf::Vector2f(pr.x + mapPos.x, pr.y + mapPos.y));
            c.setFillColor(sf::Color::Yellow);
            // printf("Projectile %d at (%.2f, %.2f)\n", pr.id, pr.x, pr.y);
            window.Handle().draw(c);
        }
        // Draw powerups
        for (const auto& pu : currentSnapshot.powerups) {
            sf::ConvexShape sh;
            sh.setPointCount(4);
            float size = 8.f;
            sh.setPoint(0, sf::Vector2f(0.f, -size));
            sh.setPoint(1, sf::Vector2f(size, 0.f));
            sh.setPoint(2, sf::Vector2f(0.f, size));
            sh.setPoint(3, sf::Vector2f(-size, 0.f));
            sh.setPosition(sf::Vector2f(pu.x + mapPos.x, pu.y + mapPos.y));
            sh.setFillColor(sf::Color::Cyan);
            // printf("Powerup %d at (%.2f, %.2f)\n", pu.id, pu.x, pu.y);
            window.Handle().draw(sh);
        }
        }
        window.display();
        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }
    audio.stopAllMusic();
}


