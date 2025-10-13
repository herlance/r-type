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
    {
        uint8_t hello = static_cast<uint8_t>(0x01);
        if (socket.send(&hello, sizeof(hello), serverIp, serverPort) != sf::Socket::Done) {
            std::cerr << "failed to send HELLO from GuiApp socket" << std::endl;
        } else {
            std::cout << "HELLO " << localPort << std::endl;
        }
    }
    
    mapPos = {0.f, 0.f};
    if (!mapTexture.loadFromFile("ressources/map.png")) {
        std::cerr << "cannot load ressources/map.png" << std::endl;
    }
    mapSprite.setTexture(mapTexture);
    
    // Debug font/text
    if (!debugFont.loadFromFile("ressources/font.ttf")) {
        std::cerr << "cannot load debug font ressources/font.ttf" << std::endl;
    } else {
        debugText.setFont(debugFont);
        debugText.setCharacterSize(16);
        debugText.setFillColor(sf::Color::White);
<<<<<<< HEAD
        debugText.setPosition(8.f, 8.f);
        
        // Initialiser les textes de score et vies
        scoreText.setFont(debugFont);
        scoreText.setCharacterSize(20);
        scoreText.setFillColor(sf::Color::Yellow);
        scoreText.setPosition(10.f, 40.f);
        scoreText.setString("Score: 0");
        
        livesText.setFont(debugFont);
        livesText.setCharacterSize(20);
        livesText.setFillColor(sf::Color::Red);
        livesText.setPosition(10.f, 70.f);
        livesText.setString("Lives: 3");
    }
    // Chargement des textures pour les sprites
    if (!playerTexture.loadFromFile("ressources/player.png")) {
        std::cerr << "cannot load ressources/player.png" << std::endl;
    }
    if (!enemyTexture.loadFromFile("ressources/ennemi.png")) {
        std::cerr << "cannot load ressources/ennemi.png" << std::endl;
    }
    if (!missileTexture.loadFromFile("ressources/missile.png")) {
        std::cerr << "cannot load ressources/missile.png" << std::endl;
=======
        debugText.setPosition(sf::Vector2f(8.f, 8.f));
>>>>>>> 6a8baa3f1ee75d64b587afb7b652497449ed9c6b
    }

    if (!audio.loadMusic("bgm", "ressources/sounds/sound.ogg")) {
        std::cerr << "cannot load ressources/sounds/sound.ogg" << std::endl;
    } else {
       // audio.playMusic("bgm", true, 70.f);
    }
}

GuiApp::~GuiApp()
{
    running = false;
    try {
        audio.stopAllMusic();
    } catch (...) {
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
<<<<<<< HEAD
=======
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
>>>>>>> 6a8baa3f1ee75d64b587afb7b652497449ed9c6b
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
                    
                    // Mettre à jour l'affichage du score et des vies
                    updateScoreAndLivesDisplay();
                    
                    // Vérifier l'état du jeu - fermer la fenêtre si Game Over
                    if (currentSnapshot.gameState == 1) {
                        std::cout << "GAME OVER! Fermeture de la fenêtre..." << std::endl;
                        window.Handle().close();
                        running = false;
                    }
                } catch (const std::exception& e) {
                    std::cerr << "Snapshot parse error: " << e.what() << std::endl;
                }
            }
        }

        window.clear();
        window.Handle().draw(mapSprite);

        // Afficher score et vies (pour le joueur local / premier joueur reçu)
        if (!currentSnapshot.players.empty()) {
            const auto& p0 = currentSnapshot.players.front();
            std::ostringstream info;
            info << "Score: " << p0.score << "  Lives: " << p0.lives;
            debugText.setString(info.str());
            window.Handle().draw(debugText);
        }

        // Draw players avec sprite
        for (const auto& p : currentSnapshot.players) {
<<<<<<< HEAD
            sf::Sprite s;
            s.setTexture(playerTexture);
            s.setOrigin(playerTexture.getSize().x / 2.f, playerTexture.getSize().y / 2.f);
            s.setScale(0.5f, 0.5f);
            s.setPosition(p.x + mapPos.x, p.y + mapPos.y);
=======
            sf::CircleShape s(12.f);
            s.setOrigin(sf::Vector2f(12.f, 12.f));
            s.setPosition(sf::Vector2f(p.x + mapPos.x, p.y + mapPos.y));
            s.setFillColor(sf::Color::Green);
            // printf("Player %d at (%.2f, %.2f)\n", p.id, p.x, p.y);
>>>>>>> 6a8baa3f1ee75d64b587afb7b652497449ed9c6b
            window.Handle().draw(s);
        }
        // Draw enemies avec sprite
        for (const auto& e : currentSnapshot.enemies) {
<<<<<<< HEAD
            sf::Sprite r;
            r.setTexture(enemyTexture);
            r.setOrigin(enemyTexture.getSize().x / 2.f, enemyTexture.getSize().y / 2.f);
            r.setScale(0.5f, 0.5f);
            r.setPosition(e.x + mapPos.x, e.y + mapPos.y);
=======
            sf::RectangleShape r(sf::Vector2f(28.f, 18.f));
            r.setOrigin(sf::Vector2f(14.f, 9.f));
            r.setPosition(sf::Vector2f(e.x + mapPos.x, e.y + mapPos.y));
            r.setFillColor(sf::Color::Red);
            // printf("Enemy %d at (%.2f, %.2f)\n", e.id, e.x, e.y);
>>>>>>> 6a8baa3f1ee75d64b587afb7b652497449ed9c6b
            window.Handle().draw(r);
        }
        // Draw projectiles avec sprite
        for (const auto& pr : currentSnapshot.projectiles) {
<<<<<<< HEAD
            sf::Sprite c;
            c.setTexture(missileTexture);
            c.setOrigin(missileTexture.getSize().x / 2.f, missileTexture.getSize().y / 2.f);
            c.setScale(0.5f, 0.5f);
            c.setPosition(pr.x + mapPos.x, pr.y + mapPos.y);
            window.Handle().draw(c);
        }
        // Draw powerups
        // for (const auto& pu : currentSnapshot.powerups) {
        //     sf::ConvexShape sh;
        //     sh.setPointCount(4);
        //     float size = 8.f;
        //     sh.setPoint(0, sf::Vector2f(0.f, -size));
        //     sh.setPoint(1, sf::Vector2f(size, 0.f));
        //     sh.setPoint(2, sf::Vector2f(0.f, size));
        //     sh.setPoint(3, sf::Vector2f(-size, 0.f));
        //     sh.setPosition(pu.x + mapPos.x, pu.y + mapPos.y);
        //     sh.setFillColor(sf::Color::Cyan);
=======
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
>>>>>>> 6a8baa3f1ee75d64b587afb7b652497449ed9c6b
            // printf("Powerup %d at (%.2f, %.2f)\n", pu.id, pu.x, pu.y);
           // window.Handle().draw(sh);
        //}
        
        // Afficher le score et les vies
        window.Handle().draw(scoreText);
        window.Handle().draw(livesText);
        }
        window.display();
        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }
    audio.stopAllMusic();
}

void GuiApp::updateScoreAndLivesDisplay() {
    // Mettre à jour l'affichage du score et des vies avec les données du snapshot
    if (!currentSnapshot.playerScores.empty()) {
        // Prendre le score du premier joueur (clientId = 1 généralement)
        auto scoreIt = currentSnapshot.playerScores.begin();
        scoreText.setString("Score: " + std::to_string(scoreIt->second));
    }
    
    if (!currentSnapshot.playerLives.empty()) {
        // Prendre les vies du premier joueur
        auto livesIt = currentSnapshot.playerLives.begin();
        livesText.setString("Lives: " + std::to_string(livesIt->second));
    }
}


