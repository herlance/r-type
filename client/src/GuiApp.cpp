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
#include <array>
#include <cmath>
#include "../include/MapManager.hpp"
#include "../include/InputManager.hpp"
#include "../include/SnapshotParser.hpp"
#include "../../engine/include/network/serialisation.hpp"

// Intégration ECS (moteur maison)
//#include "../../engine/include/engine/Engine.hpp"
#include "../../engine/include/engine/Entity.hpp"
#include "../../engine/include/components/VelocityComponent.hpp"
#include "../../engine/include/systems/MovementSystem.hpp"

// Client Rendering Constants
namespace {
    constexpr float ENEMY_MISSILE_SCALE = 0.8f;
    constexpr float PLAYER_MISSILE_SCALE = 1.0f;
    constexpr int WINDOW_WIDTH = 1920;
    constexpr int WINDOW_HEIGHT = 1080;
}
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
        
        // Initialiser l'interface de victoire
        showingVictoryScreen = false;
        victoryAnimationTime = 0.0f;
        
        victoryTitle.setFont(debugFont);
        victoryTitle.setCharacterSize(48);
        victoryTitle.setFillColor(sf::Color::Green);
        victoryTitle.setString("NIVEAU TERMINÉ!");
        
        victorySubtitle.setFont(debugFont);
        victorySubtitle.setCharacterSize(24);
        victorySubtitle.setFillColor(sf::Color::White);
        victorySubtitle.setString("Félicitations!");
        
        nextLevelText.setFont(debugFont);
        nextLevelText.setCharacterSize(20);
        nextLevelText.setFillColor(sf::Color::Cyan);
        nextLevelText.setString("Préparation du niveau suivant...");
        
        // Overlay semi-transparent pour l'arrière-plan
        victoryOverlay.setSize(sf::Vector2f(static_cast<float>(width), static_cast<float>(height)));
        victoryOverlay.setFillColor(sf::Color(0, 0, 0, 150)); // Noir semi-transparent
    }
    // Chargement des textures pour les sprites
    if (!playerTexture.loadFromFile("ressources/player.png")) {
        std::cerr << "cannot load ressources/player.png" << std::endl;
    }
    if (!enemyTexture.loadFromFile("ressources/ennemi.png")) {
        std::cerr << "cannot load ressources/ennemi.png" << std::endl;
    }
    if (!missileTexture.loadFromFile("ressources/p_missile.png")) {
        std::cerr << "cannot load ressources/p_missile.png" << std::endl;
    }
    if (!enemyMissileTexture.loadFromFile("ressources/e_missile.png")) {
        std::cerr << "cannot load ressources/e_missile.png" << std::endl;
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
        
        // Victory screen animation disabled for now
        /*
        // Mise à jour de l'animation de victoire
        if (showingVictoryScreen) {
            victoryAnimationTime += dt;
            
            // Après 5 secondes, on remet le jeu en état normal (le serveur devrait avoir reseté)
            if (victoryAnimationTime >= 5.0f && currentSnapshot.gameState == 0) {
                std::cout << "[GuiApp] Victory screen ending - transitioning to next level!" << std::endl;
                showingVictoryScreen = false;
                victoryAnimationTime = 0.0f;
                std::cout << "[GuiApp] Retour au jeu normal - Niveau suivant!" << std::endl;
            }
        }
        */

    {
    auto actions = input.poll();
        // Toujours envoyer un message d'input, même si aucune action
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
        }
    }
        // Non-blocking receive for snapshots
        {
            std::array<char, 4096> recvBuf{};
            std::size_t received = 0;
            sf::IpAddress sender;
            unsigned short senderPort = 0;
            sf::Socket::Status status = socket.receive(recvBuf.data(), recvBuf.size(), received, sender, senderPort);
            if (status == sf::Socket::Done && received > 0) {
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
                    
                    // Vérifier l'état du jeu
                    if (currentSnapshot.gameState == 1) {
                        std::cout << "GAME OVER! Fermeture de la fenêtre..." << std::endl;
                        window.Handle().close();
                        running = false;
                    } else if (currentSnapshot.gameState == 2) {
                        std::cout << "VICTORY! Vous avez survécu 30 secondes! Fermeture de la fenêtre..." << std::endl;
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
        // Draw players avec sprite
        for (const auto& p : currentSnapshot.players) {
            sf::Sprite s;
            s.setTexture(playerTexture);
            s.setOrigin(playerTexture.getSize().x / 2.f, playerTexture.getSize().y / 2.f);
            s.setScale(0.5f, 0.5f);
            s.setPosition(p.x, p.y); // Le joueur reste fixe sur l'écran, pas d'offset de map
            window.Handle().draw(s);
        }
        // Draw enemies avec sprite
        for (const auto& e : currentSnapshot.enemies) {
            sf::Sprite r;
            r.setTexture(enemyTexture);
            r.setOrigin(enemyTexture.getSize().x / 2.f, enemyTexture.getSize().y / 2.f);
            r.setScale(0.5f, 0.5f);
            r.setPosition(e.x + mapPos.x, e.y + mapPos.y);
            window.Handle().draw(r);
        }
        // Draw projectiles avec sprite
        for (const auto& pr : currentSnapshot.projectiles) {
            sf::Sprite c;
            // Utiliser la texture appropriée selon le type de projectile
            if (pr.type == 4) { // enemy projectile
                c.setTexture(enemyMissileTexture);
                c.setOrigin(enemyMissileTexture.getSize().x / 2.f, enemyMissileTexture.getSize().y / 2.f);
                c.setScale(0.3f, 0.3f); // Plus petit pour les missiles ennemis
            } else { // player projectile (type == 3 ou autre)
                c.setTexture(missileTexture);
                c.setOrigin(missileTexture.getSize().x / 2.f, missileTexture.getSize().y / 2.f);
                c.setScale(0.4f, 0.4f); // Légèrement réduit aussi pour les missiles joueur
            }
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
            // printf("Powerup %d at (%.2f, %.2f)\n", pu.id, pu.x, pu.y);
           // window.Handle().draw(sh);
        //}
        
        // Afficher le score et les vies
        window.Handle().draw(scoreText);
        window.Handle().draw(livesText);
        
        // Victory screen rendering disabled for now
        /*
        // Afficher l'écran de victoire par-dessus le jeu
        if (showingVictoryScreen) {
            renderVictoryScreen();
        }
        */
        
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

void GuiApp::renderVictoryScreen() {
    // Animation pulsante pour le titre
    float pulse = (std::sin(victoryAnimationTime * 3.0f) + 1.0f) / 2.0f; // 0 à 1
    sf::Uint8 alpha = static_cast<sf::Uint8>(200 + pulse * 55); // 200 à 255
    
    victoryTitle.setFillColor(sf::Color(0, 255, 0, alpha));
    
    // Centrer les textes
    sf::Vector2u windowSize = window.Handle().getSize();
    float centerX = windowSize.x / 2.0f;
    float centerY = windowSize.y / 2.0f;
    
    // Position du titre
    sf::FloatRect titleBounds = victoryTitle.getLocalBounds();
    victoryTitle.setPosition(centerX - titleBounds.width / 2.0f, centerY - 100.0f);
    
    // Position du sous-titre
    sf::FloatRect subtitleBounds = victorySubtitle.getLocalBounds();
    victorySubtitle.setPosition(centerX - subtitleBounds.width / 2.0f, centerY - 30.0f);
    
    // Position du texte de niveau suivant (apparaît après 2 secondes)
    if (victoryAnimationTime > 2.0f) {
        sf::FloatRect nextLevelBounds = nextLevelText.getLocalBounds();
        nextLevelText.setPosition(centerX - nextLevelBounds.width / 2.0f, centerY + 50.0f);
        
        // Animation clignotante pour le texte de niveau suivant
        float blink = std::sin(victoryAnimationTime * 4.0f);
        if (blink > 0.0f) {
            nextLevelText.setFillColor(sf::Color::Cyan);
        } else {
            nextLevelText.setFillColor(sf::Color(0, 255, 255, 100));
        }
    }
    
    // Dessiner l'overlay et les textes
    window.Handle().draw(victoryOverlay);
    window.Handle().draw(victoryTitle);
    window.Handle().draw(victorySubtitle);
    
    if (victoryAnimationTime > 2.0f) {
        window.Handle().draw(nextLevelText);
    }
}

void GuiApp::sendHello() {
    std::cout << "[GuiApp] Sending HELLO message to rejoin game after victory..." << std::endl;
    uint8_t hello = static_cast<uint8_t>(0x01);
    if (socket.send(&hello, sizeof(hello), serverIp, serverPort) != sf::Socket::Done) {
        std::cerr << "[GuiApp] Failed to send HELLO message for new level" << std::endl;
    } else {
        std::cout << "[GuiApp] HELLO sent for new level transition successfully" << std::endl;
    }
}