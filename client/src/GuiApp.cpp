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
#include <algorithm>
#include "../include/MapManager.hpp"
#include "../include/InputManager.hpp"
#include "../include/SnapshotParser.hpp"
#include "../../engine/include/network/serialisation.hpp"
#include "../../engine/include/network/NetMessage.hpp"
#include "../../engine/include/network/ChatMessage.hpp"
#include "../../engine/include/network/ChatSerializer.hpp"


GuiApp::GuiApp(unsigned int width, unsigned int height, const std::string& title,
           const std::string& ipAddress, unsigned short gamePort, unsigned short hubPortValue)
    : window(width, height, title),
      running(true),
    serverIp(sf::IpAddress::None),
      serverPort(gamePort),
      hubPort(hubPortValue)
{
    if (auto status = socket.bind(sf::Socket::AnyPort); status != sf::Socket::Status::Done) {
        std::cerr << "Client UDP bind failed" << std::endl;
    }
    unsigned short localPort = socket.getLocalPort();
    std::cout << "Client UDP bound to local port: " << localPort << std::endl;
    socket.setBlocking(false);

    if (ipAddress.empty()) {
        serverIp = sf::IpAddress::LocalHost;
    } else {
        serverIp = sf::IpAddress(ipAddress);
        if (serverIp == sf::IpAddress::None) {
            std::cerr << "[GuiApp] Warning: invalid server IP '" << ipAddress
                      << "', defaulting to localhost" << std::endl;
            serverIp = sf::IpAddress::LocalHost;
        }
    }

    std::cout << "[GuiApp] Target server @ " << serverIp.toString()
              << ":" << serverPort;
    if (hubPort != 0) {
        std::cout << " (hub " << hubPort << ")";
    }
    std::cout << std::endl;

    mapPos = {0.f, 0.f};
    if (!mapTexture.loadFromFile("ressources/map.png")) {
        std::cerr << "cannot load ressources/map.png" << std::endl;
    } else {
        mapSprite.emplace(mapTexture);
    }
    
    // Debug font/text
    if (!debugFont.loadFromFile("ressources/font.ttf")) {
        std::cerr << "cannot load debug font ressources/font.ttf" << std::endl;
    } else {
        // Create debug text
        debugText = sf::Text("", debugFont, 16U);
        debugText->setFillColor(sf::Color::White);
        debugText->setPosition(sf::Vector2f{8.f, 8.f});
        
        // Create stats title
        statsTitle = sf::Text("Players", debugFont, 20U);
        statsTitle->setFillColor(sf::Color::White);
        statsTitle->setPosition(sf::Vector2f{10.f, 40.f});
        
        showingVictoryScreen = false;
        victoryAnimationTime = 0.0f;
        
        // Create victory texts
        victoryTitle = sf::Text("NIVEAU TERMINÉ!", debugFont, 48U);
        victoryTitle->setFillColor(sf::Color::Green);
        
        victorySubtitle = sf::Text("Félicitations!", debugFont, 24U);
        victorySubtitle->setFillColor(sf::Color::White);
        
        nextLevelText = sf::Text("Préparation du niveau suivant...", debugFont, 20U);
        nextLevelText->setFillColor(sf::Color::Cyan);
    }
        victoryOverlay.setSize(sf::Vector2f(static_cast<float>(width), static_cast<float>(height)));
    victoryOverlay.setFillColor(sf::Color(0, 0, 0, 150));
    // Chargement des textures pour les sprites
    if (!playerTexture.loadFromFile("ressources/player.png")) {
        std::cerr << "cannot load ressources/player.png" << std::endl;
    }
    if (!enemyTexture.loadFromFile("ressources/ennemi.png")) {
        std::cerr << "cannot load ressources/ennemi.png" << std::endl;
    } else {
        std::cout << "Successfully loaded enemy texture" << std::endl;
    }
    if (!enemyTexture.loadFromFile("ressources/ennemi.png")) {
        std::cerr << "cannot load ressources/ennemi.png" << std::endl;
    }
    if (!missileTexture.loadFromFile("ressources/missile.png")) {
        std::cerr << "cannot load ressources/missile.png" << std::endl;
    }
    if (!enemyMissileTexture.loadFromFile("ressources/e_missile.png")) {
        std::cerr << "cannot load ressources/e_missile.png" << std::endl;
    } else {
        std::cout << "Successfully loaded enemy missile texture" << std::endl;
    }

    // Audio disabled
    /*
    // Audio: try to load and play background music if available
    if (!audio.loadMusic("bgm", "ressources/sounds/sound.ogg")) {
        std::cerr << "cannot load ressources/sounds/sound.ogg" << std::endl;
    } else {
        audio.playMusic("bgm", true, 20.f);
    }
    if (!audio.loadSoundBuffer("shoot", "ressources/sounds/shoot.mp3")) {
    std::cerr << "cannot load ressources/sounds/shoot.mp3" << std::endl;
    } else {
        std::cout << "Shoot sound loaded successfully" << std::endl;
    }
    */

    // Initialize ChatUI
    chatUI.initialize(window.Handle());
    
    // Set callback for sending chat messages
    chatUI.setOnSendMessage([this](const std::string& message) {
        if (message.empty()) return;
        
        // Create chat message
        ChatMessage chatMsg;
        chatMsg.senderId = this->playerId;
        chatMsg.senderName = "Player" + std::to_string(this->playerId);
        chatMsg.content = message;
        chatMsg.timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()
        ).count();
        chatMsg.type = ChatMessageType::GLOBAL;
        
        // Serialize and send
        std::vector<uint8_t> serialized = ChatSerializer::serialize(chatMsg);
        std::vector<uint8_t> packet;
        packet.push_back(static_cast<uint8_t>(MessageType::CHAT));
        packet.insert(packet.end(), serialized.begin(), serialized.end());
        
        sf::Socket::Status status = socket.send(packet.data(), packet.size(), serverIp, serverPort);
        if (status != sf::Socket::Done) {
            std::cerr << "[GuiApp] Failed to send chat message" << std::endl;
        } else {
            std::cout << "[GuiApp] Sent chat message: " << message << std::endl;
            // Add to own chat display
            chatUI.addMessage(chatMsg.senderName, chatMsg.content, sf::Color::Cyan);
        }
    });
    
    std::cout << "[GuiApp] ChatUI initialized" << std::endl;
}

GuiApp::~GuiApp()
{
    // Ensure run loop stops when the GUI is destroyed.
    running = false;
    // Audio disabled
    // try {
    //     audio.stopAllMusic();
    // } catch (...) {
    // }
}

// Attempt to recreate the internal UDP socket to recover from OS/socket errors.
void GuiApp::recreateSocket()
{
    // std::cout << "[GuiApp] Attempting to recreate UDP socket after "
    //           << consecutiveInputErrors << " consecutive send errors" << std::endl;
    // sf::UdpSocket newSocket;
    // if (newSocket.bind(sf::Socket::AnyPort) != sf::Socket::Done) {
    //     std::cerr << "[GuiApp] Failed to bind new UDP socket during recreate" << std::endl;
    //     return;
    // }
    // newSocket.setBlocking(false);
    // unsigned short newPort = newSocket.getLocalPort();
    // // Move-assign the newly created socket into the member socket. If SFML
    // // implementation doesn't support move-assignment this will still be a
    // // reasonable attempt; in practice SFML sockets are movable on modern
    // // compilers.
    // socket = std::move(newSocket);
    // std::cout << "[GuiApp] Recreated UDP socket, new local port: " << newPort << std::endl;
    // consecutiveInputErrors = 0;
}

void GuiApp::run()
{
    sf::Clock clock;
    auto statusToString = [](sf::Socket::Status status) {
        switch (status) {
            case sf::Socket::Done: return "Done";
            case sf::Socket::NotReady: return "NotReady";
            case sf::Socket::Partial: return "Partial";
            case sf::Socket::Disconnected: return "Disconnected";
            case sf::Socket::Error: return "Error";
        }
        return "Unknown";
    };
    while (running && window.isOpen()) {
    float dt = clock.restart().asSeconds();
    
    // Handle events for ChatUI
    sf::Event event;
    while (window.Handle().pollEvent(event)) {
        // Window close event
        if (event.type == sf::Event::Closed) {
            window.Handle().close();
        }
        
        // Handle Escape key
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
            if (chatUI.isVisible()) {
                chatUI.hide();
                continue;
            } else {
                window.Handle().close();
            }
        }
        
        // If chat is visible, let it handle all events first
        if (chatUI.isVisible()) {
            // Handle Enter key for toggling focus/sending
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Return || event.key.code == sf::Keyboard::Enter) {
                    if (!chatToggleKeyPressed) {
                        chatUI.handleEvent(event);
                        chatToggleKeyPressed = true;
                    }
                    continue;
                }
            }
            
            // Reset toggle flag when key released
            if (event.type == sf::Event::KeyReleased) {
                if (event.key.code == sf::Keyboard::Return || event.key.code == sf::Keyboard::Enter) {
                    chatToggleKeyPressed = false;
                }
            }
            
            // Pass all events to ChatUI when visible
            chatUI.handleEvent(event);
        } else {
            // Chat not visible - check for Enter to open it
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Return || event.key.code == sf::Keyboard::Enter) {
                    if (!chatToggleKeyPressed) {
                        chatUI.show();
                        chatToggleKeyPressed = true;
                    }
                    continue;
                }
            }
            
            if (event.type == sf::Event::KeyReleased) {
                if (event.key.code == sf::Keyboard::Return || event.key.code == sf::Keyboard::Enter) {
                    chatToggleKeyPressed = false;
                }
            }
        }
    }
    
    // audio.update();  // Audio disabled
        if (mapSprite) {
            rtype::manageViewMap(*mapSprite, mapPos, mapSpeed, dt);
        }

        // Send heartbeat to hub if connected
        if (heartbeatStarted && playerId >= 0) {
            auto now = std::chrono::steady_clock::now();
            if (std::chrono::duration_cast<std::chrono::milliseconds>(now - lastHeartbeat).count() > 1000) {
                sf::Packet heartbeat;
                heartbeat << static_cast<sf::Uint8>(0x05); // HubMessageType::Heartbeat
                heartbeat << static_cast<sf::Int32>(playerId);
                auto heartbeatStatus = socket.send(heartbeat, serverIp, hubPort);
                static int heartbeatErrors = 0;
                if (heartbeatStatus == sf::Socket::Done) {
                    std::cout << "Sent heartbeat for player " << playerId << std::endl;
                    heartbeatErrors = 0;
                } else {
                    heartbeatErrors++;
                    std::cerr << "[GuiApp] Heartbeat send failed status="
                              << statusToString(heartbeatStatus)
                              << " localPort=" << socket.getLocalPort()
                              << " target=" << serverIp << ":" << hubPort
                              << " consecutiveFailures=" << heartbeatErrors << std::endl;
                }
                lastHeartbeat = now;
            }
        }

    {
    // Préparer les inputs
    int8_t dx = 0;
    int8_t dy = 0;
    uint8_t shoot = 0;
    
    // Ne poll et traiter les inputs QUE si le chat est fermé
    if (!chatUI.isFocused() && !chatUI.isVisible()) {
        auto actions = input.poll();

        for (auto& action : actions) {
            switch (action) {
                case InputType::LEFT: dx = -1; break;
                case InputType::RIGHT: dx = 1; break;
                case InputType::UP: dy = -1; break;
                case InputType::DOWN: dy = 1; break;
                case InputType::SHOOT: shoot = 2; break;
                 shoot = 2;
            // Jouer le son de tir
            // audio.playSound("shoot", 100.f);  // Audio disabled
            break;
            }
        }
    }
    // Si le chat est ouvert, on envoie des inputs neutres (0,0,0)
    // pour que le serveur sache que le joueur est toujours connecté
    
    // Toujours envoyer les inputs au serveur (même si neutres)
    InputMsg msg{};
    msg.playerId = static_cast<uint8_t>(playerId >= 0 ? playerId : 0);
    msg.shoot = shoot;
    msg.dx = dx;
    msg.dy = dy;

    // Debug: log les inputs envoyés toutes les 60 frames
    static int inputLogCounter = 0;
    if ((++inputLogCounter % 60) == 0 && (dx != 0 || dy != 0 || shoot != 0)) {
        std::cout << "[Client] Sending INPUT with playerId=" << static_cast<int>(msg.playerId)
                  << " dx=" << static_cast<int>(dx)
                  << " dy=" << static_cast<int>(dy)
                  << " shoot=" << static_cast<int>(shoot) << std::endl;
    }

    auto payload = Serializer::serializeInput(msg);
    auto sendStatus = socket.send(payload.data(), payload.size(), serverIp, serverPort);
    static int inputSendCounter = 0;
    static int consecutiveInputErrors = 0;
    if (sendStatus != sf::Socket::Status::Done) {
        consecutiveInputErrors++;
        std::cerr << "[GuiApp] INPUT send failed status=" << statusToString(sendStatus)
                  << " localPort=" << socket.getLocalPort()
                  << " target=" << serverIp << ":" << serverPort
                  << " consecutiveFailures=" << consecutiveInputErrors << std::endl;

        // If we've reached the threshold, attempt to recreate the socket to
        // recover from transient OS/socket errors (network interface reset,
        // ephemeral port exhaustion, etc.)
        if (consecutiveInputErrors >= socketRecreateThreshold) {
            std::cerr << "[GuiApp] Recreate threshold reached (" << socketRecreateThreshold
                      << "), attempting socket recreation" << std::endl;
            recreateSocket();
        }
    } else if ((++inputSendCounter % 60) == 0) {
        consecutiveInputErrors = 0;
        std::cout << "INPUT envoyé (sample) dx=" << static_cast<int>(dx)
                  << " dy=" << static_cast<int>(dy)
                  << " shoot=" << static_cast<int>(shoot)
                  << " to " << serverIp << ":" << serverPort << std::endl;
    }
    }
        // Non-blocking receive for hub messages and snapshots
        {
            sf::Packet packet;
            sf::IpAddress sender;
            unsigned short senderPort = 0;
            sf::Socket::Status status = socket.receive(packet, sender, senderPort);
            
            if (status == sf::Socket::Done) {
                sf::Uint8 messageType;
                if (packet >> messageType) {
                    if (senderPort == hubPort) {
                        switch (messageType) {
                            case 0x02: { // HelloAck
                                sf::Int32 assignedId;
                                std::string playerName;
                                if (packet >> assignedId >> playerName) {
                                    std::cout << "Received hub HelloAck: assigned ID " << assignedId
                                              << " with name " << playerName << std::endl;
                                    this->playerId = assignedId;
                                }
                                break;
                            }
                            case 0x03: { // QueueUpdate
                                sf::Uint32 position;
                                if (packet >> position) {
                                    std::cout << "Queue position update: " << position << std::endl;
                                }
                                break;
                            }
                            case 0x04: { // RoomAssignment
                                sf::Int32 roomId;
                                std::string hostAddress;
                                sf::Uint16 hostPortValue;
                                if (packet >> roomId >> hostAddress >> hostPortValue) {
                                    std::cout << "Assigned to room " << roomId << " @ "
                                              << hostAddress << ":" << hostPortValue << std::endl;
                                    // TODO: Connect to game server with provided host/port
                                }
                                break;
                            }
                        }
                        if (messageType == 0x02 && !heartbeatStarted) {
                            heartbeatStarted = true;
                            lastHeartbeat = std::chrono::steady_clock::now();
                        }
                    } else if (senderPort == serverPort) {
                        auto msgType = static_cast<MessageType>(messageType);
                        switch (msgType) {
                            case MessageType::HELLO_ACK: {
                                // Recevoir le clientId du serveur (4 bytes après le type)
                                if (packet.getDataSize() >= 5) {
                                    const char* data = static_cast<const char*>(packet.getData());
                                    int receivedClientId;
                                    std::memcpy(&receivedClientId, data + 1, sizeof(receivedClientId));
                                    playerId = receivedClientId;
                                    std::cout << "========================================" << std::endl;
                                    std::cout << "[CLIENT] Received HELLO_ACK from game server" << std::endl;
                                    std::cout << "[CLIENT] My assigned clientId = " << playerId << std::endl;
                                    std::cout << "========================================" << std::endl;
                                } else {
                                    std::cout << "Received game HELLO_ACK (legacy, no clientId)" << std::endl;
                                }
                                break;
                            }
                            case MessageType::SNAPSHOT: {
                                std::array<char, 4096> recvBuf;
                                std::size_t received = 0;

                                const void* packetData = packet.getData();
                                std::size_t packetSize = packet.getDataSize();
                                if (packetSize > 1) {
                                    std::memcpy(recvBuf.data(), static_cast<const char*>(packetData) + 1, packetSize - 1);
                                    received = packetSize - 1;
                                }

                                try {
                                    SnapshotParser parser(reinterpret_cast<const uint8_t*>(recvBuf.data()), received);
                                    currentSnapshot = parser.parse();

                                    updateScoreAndLivesDisplay();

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
                                break;
                            }
                            case MessageType::CHAT: {
                                // Recevoir un message de chat
                                const void* packetData = packet.getData();
                                std::size_t packetSize = packet.getDataSize();
                                
                                if (packetSize > 1) {
                                    // Extraire les données après le type de message
                                    std::vector<uint8_t> chatData(
                                        static_cast<const uint8_t*>(packetData) + 1,
                                        static_cast<const uint8_t*>(packetData) + packetSize
                                    );
                                    
                                    try {
                                        // Désérialiser le message
                                        ChatMessage msg = ChatSerializer::deserialize(chatData);
                                        
                                        // Ne pas afficher notre propre message (déjà affiché localement)
                                        if (msg.senderId != playerId) {
                                            // Choisir la couleur selon le type
                                            sf::Color msgColor = sf::Color::White;
                                            if (msg.type == ChatMessageType::SYSTEM) {
                                                msgColor = sf::Color::Yellow;
                                            } else if (msg.type == ChatMessageType::PRIVATE) {
                                                msgColor = sf::Color::Magenta;
                                            } else if (msg.type == ChatMessageType::GLOBAL) {
                                                msgColor = sf::Color::Green;
                                            }
                                            
                                            // Afficher dans l'UI
                                            chatUI.addMessage(msg.senderName, msg.content, msgColor);
                                            std::cout << "[CHAT] Received from " << msg.senderName 
                                                      << ": " << msg.content << std::endl;
                                        }
                                    } catch (const std::exception& e) {
                                        std::cerr << "[CHAT] Failed to deserialize message: " << e.what() << std::endl;
                                    }
                                }
                                break;
                            }
                            default:
                                std::cout << "Received unexpected game message type "
                                          << static_cast<int>(messageType) << std::endl;
                                break;
                        }
                    } else {
                        std::cout << "Received packet from unexpected port " << senderPort
                                  << " (type=" << static_cast<int>(messageType) << ")" << std::endl;
                    }
                }
            }
        }

        window.clear();
        if (mapSprite) {
            window.Handle().draw(*mapSprite);
        }
        
        // Debug: log player count every 60 frames
        static int debugFrameCounter = 0;
        if ((++debugFrameCounter % 60) == 0 && !currentSnapshot.players.empty()) {
            std::cout << "[Client] Drawing " << currentSnapshot.players.size() << " players:" << std::endl;
            for (const auto& p : currentSnapshot.players) {
                std::cout << "  Player ID " << p.id << " at (" << p.x << ", " << p.y << ")" << std::endl;
            }
        }
        
        const bool fontReady = statsTitle.has_value();

        // Draw players avec sprite et afficher leur nom au-dessus du vaisseau
        for (const auto& p : currentSnapshot.players) {
            sf::Sprite s(playerTexture);
            s.setOrigin(sf::Vector2f{playerTexture.getSize().x / 2.f, playerTexture.getSize().y / 2.f});
            s.setScale(sf::Vector2f{0.5f, 0.5f});
            s.setPosition(sf::Vector2f{p.x, p.y});
            window.Handle().draw(s);

            if (fontReady) {
                std::string displayName = !p.name.empty() ? p.name : ("Player " + std::to_string(static_cast<int>(p.id) + 1));

                sf::Text nameText;
                nameText.setFont(debugFont);
                nameText.setCharacterSize(16U);
                nameText.setString(displayName);
                nameText.setFillColor((playerId >= 0 && static_cast<int>(p.id) == playerId)
                    ? sf::Color::Yellow
                    : sf::Color::White);
                nameText.setOutlineThickness(1.f);
                nameText.setOutlineColor(sf::Color::Black);

                const float scaleFactor = 0.5f;
                const float spriteHalfHeight = static_cast<float>(playerTexture.getSize().y) * 0.5f * scaleFactor;
                const sf::Vector2f labelPos{p.x, p.y - spriteHalfHeight - 12.f};
                sf::FloatRect bounds = nameText.getLocalBounds();
                nameText.setOrigin(bounds.left + bounds.width / 2.f, bounds.top + bounds.height);
                nameText.setPosition(labelPos);

                window.Handle().draw(nameText);
            }
        }
        // Draw enemies avec sprite
        for (const auto& e : currentSnapshot.enemies) {
            sf::Sprite r(enemyTexture);
            r.setOrigin(sf::Vector2f{enemyTexture.getSize().x / 2.f, enemyTexture.getSize().y / 2.f});
            r.setScale(sf::Vector2f{0.5f, 0.5f});
            r.setPosition(sf::Vector2f{e.x, e.y});
            window.Handle().draw(r);
        }
        // Draw projectiles avec sprite
        for (const auto& pr : currentSnapshot.projectiles) {
            // Choisir la texture selon le spriteId
            sf::Texture& texture = (pr.spriteId == 4) ? enemyMissileTexture : missileTexture;
            sf::Sprite c(texture);
            c.setOrigin(sf::Vector2f{texture.getSize().x / 2.f, texture.getSize().y / 2.f});
            // Missiles ennemis plus petits (0.25) que les missiles joueurs (0.5)
            float scale = (pr.spriteId == 4) ? 0.25f : 0.5f;
            c.setScale(sf::Vector2f{scale, scale});
            c.setPosition(sf::Vector2f{pr.x, pr.y});
            window.Handle().draw(c);
        }

        // Afficher les scores et vies de tous les joueurs avec design moderne
        if (statsTitle) {
            window.Handle().draw(*statsTitle);
            
            // Dessiner les jauges de vie et panneaux de score pour chaque joueur
            for (const auto& healthBar : playerHealthBars) {
                // Dessiner le nom du joueur
                window.Handle().draw(healthBar.nameText);
                
                // Dessiner la jauge de vie (HP)
                window.Handle().draw(healthBar.healthLabel);        // Label "HP"
                window.Handle().draw(healthBar.healthBackground);   // Fond noir
                window.Handle().draw(healthBar.healthForeground);   // Barre colorée
                
                // Dessiner le panneau de score (NOUVEAU DESIGN)
                window.Handle().draw(healthBar.scorePanel);         // Panneau de fond
                window.Handle().draw(healthBar.scoreStar);          // Étoile dorée
                window.Handle().draw(healthBar.scoreLabel);         // Label "SCORE"
                window.Handle().draw(healthBar.scoreValue);         // Valeur du score
            }
        }
        
        // Render chat UI (always last, so it appears on top)
        chatUI.render(window.Handle());

        window.display();
        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }
    // audio.stopAllMusic();  // Disabled for now
}

void GuiApp::updateScoreAndLivesDisplay() {
    if (!statsTitle) {
        playerStatTexts.clear();
        playerHealthBars.clear();
        return;
    }

    std::vector<int> playerIds;
    playerIds.reserve(currentSnapshot.playerScores.size() + currentSnapshot.playerLives.size());

    for (const auto& [id, _] : currentSnapshot.playerScores) {
        playerIds.push_back(id);
    }
    for (const auto& [id, _] : currentSnapshot.playerLives) {
        if (std::find(playerIds.begin(), playerIds.end(), id) == playerIds.end()) {
            playerIds.push_back(id);
        }
    }

    std::sort(playerIds.begin(), playerIds.end());

    const std::size_t playerCount = playerIds.size();
    statsTitle->setString("Players (" + std::to_string(playerCount) + ")");

    playerStatTexts.clear();
    playerHealthBars.clear();
    playerHealthBars.reserve(playerCount);

    const float baseX = statsTitle->getPosition().x;
    const float baseY = statsTitle->getPosition().y + 24.f;
    const float lineHeight = 60.f;  // Plus d'espace pour les deux jauges

    std::size_t index = 0;
    for (int id : playerIds) {
        const auto scoreIt = currentSnapshot.playerScores.find(id);
        const auto livesIt = currentSnapshot.playerLives.find(id);

        const int score = scoreIt != currentSnapshot.playerScores.end() ? scoreIt->second : 0;
        const int lives = livesIt != currentSnapshot.playerLives.end() ? livesIt->second : 3;

        const auto nameIt = currentSnapshot.playerNames.find(id);
        const std::string displayName = (nameIt != currentSnapshot.playerNames.end() && !nameIt->second.empty())
            ? nameIt->second
            : ("Player " + std::to_string(id + 1));

        // Créer la barre de vie et de score
        HealthBar healthBar;
        healthBar.playerId = id;

        // Position de base pour ce joueur
        const float yPos = baseY + static_cast<float>(index) * lineHeight;

        // Nom du joueur (plus gros et stylé)
        healthBar.nameText.setFont(debugFont);
        healthBar.nameText.setCharacterSize(18U);
        healthBar.nameText.setString(displayName);
        healthBar.nameText.setPosition(sf::Vector2f{baseX, yPos});
        healthBar.nameText.setOutlineThickness(1.f);
        healthBar.nameText.setOutlineColor(sf::Color::Black);
        
        if (playerId >= 0 && id == playerId) {
            healthBar.nameText.setFillColor(sf::Color::Yellow);
        } else {
            healthBar.nameText.setFillColor(sf::Color::White);
        }

        // === JAUGE DE VIE (HP) - Plus grande ===
        const float healthBarWidth = 220.f;  // Augmenté encore plus
        const float healthBarHeight = 18.f;  // Plus épais
        const float healthBarX = baseX + 200.f;
        const float healthBarY = yPos + 2.f;

        // Label "HP" - Plus gros et stylé
        healthBar.healthLabel.setFont(debugFont);
        healthBar.healthLabel.setCharacterSize(16U);  // Augmenté de 12 à 16
        healthBar.healthLabel.setString("HP");
        healthBar.healthLabel.setPosition(sf::Vector2f{healthBarX - 30.f, healthBarY - 2.f});
        healthBar.healthLabel.setFillColor(sf::Color(255, 80, 80));  // Rouge vif
        healthBar.healthLabel.setOutlineThickness(1.f);
        healthBar.healthLabel.setOutlineColor(sf::Color::Black);

        // Fond de la barre HP
        healthBar.healthBackground.setSize(sf::Vector2f(healthBarWidth, healthBarHeight));
        healthBar.healthBackground.setPosition(sf::Vector2f(healthBarX, healthBarY));
        healthBar.healthBackground.setFillColor(sf::Color(30, 30, 30));
        healthBar.healthBackground.setOutlineThickness(2.f);
        healthBar.healthBackground.setOutlineColor(sf::Color(80, 80, 80));

        // Calculer le pourcentage de vie
        const int maxLives = 3;
        const float lifePercentage = static_cast<float>(lives) / static_cast<float>(maxLives);
        const float healthFilledWidth = healthBarWidth * lifePercentage;

        // Couleur de la barre selon les PV
        sf::Color healthColor;
        if (lives >= 3) {
            healthColor = sf::Color(50, 255, 50);  // Vert vif avec effet brillant
        } else if (lives == 2) {
            healthColor = sf::Color(255, 220, 0);  // Jaune-Orange
        } else if (lives == 1) {
            healthColor = sf::Color(255, 40, 40);  // Rouge vif
        } else {
            healthColor = sf::Color(60, 60, 60);   // Gris foncé
        }

        // Barre de vie (avant-plan)
        healthBar.healthForeground.setSize(sf::Vector2f(healthFilledWidth, healthBarHeight));
        healthBar.healthForeground.setPosition(sf::Vector2f(healthBarX, healthBarY));
        healthBar.healthForeground.setFillColor(healthColor);

        // === PANNEAU DE SCORE - Design moderne ! ===
        const float scorePanelX = healthBarX;
        const float scorePanelY = healthBarY + healthBarHeight + 8.f;
        const float scorePanelWidth = 220.f;
        const float scorePanelHeight = 28.f;

        // Couleur du score selon le palier
        sf::Color scoreColor;
        if (score >= 400) {
            scoreColor = sf::Color(255, 100, 255);  // Violet (légende)
        } else if (score >= 300) {
            scoreColor = sf::Color(255, 150, 0);    // Orange (excellent)
        } else if (score >= 200) {
            scoreColor = sf::Color(0, 200, 255);    // Cyan (bon)
        } else if (score >= 100) {
            scoreColor = sf::Color(100, 255, 100);  // Vert (moyen)
        } else {
            scoreColor = sf::Color(180, 180, 180);  // Gris clair (débutant)
        }

        // Panneau de fond avec gradient (simulé avec transparence)
        healthBar.scorePanel.setSize(sf::Vector2f(scorePanelWidth, scorePanelHeight));
        healthBar.scorePanel.setPosition(sf::Vector2f(scorePanelX, scorePanelY));
        healthBar.scorePanel.setFillColor(sf::Color(20, 20, 35, 230));  // Fond sombre semi-transparent
        healthBar.scorePanel.setOutlineThickness(2.f);
        healthBar.scorePanel.setOutlineColor(scoreColor);  // Bordure colorée selon le score

        // Étoile décorative (cercle pour simuler)
        healthBar.scoreStar.setRadius(6.f);
        healthBar.scoreStar.setPosition(sf::Vector2f{scorePanelX + 8.f, scorePanelY + 8.f});
        healthBar.scoreStar.setFillColor(sf::Color(255, 215, 0));  // Doré
        healthBar.scoreStar.setOutlineThickness(1.5f);
        healthBar.scoreStar.setOutlineColor(sf::Color(200, 150, 0));

        // Label "SCORE" - Plus gros et stylé
        healthBar.scoreLabel.setFont(debugFont);
        healthBar.scoreLabel.setCharacterSize(14U);  // Augmenté de 10 à 14
        healthBar.scoreLabel.setString("SCORE");
        healthBar.scoreLabel.setPosition(sf::Vector2f{scorePanelX + 24.f, scorePanelY + 6.f});
        healthBar.scoreLabel.setFillColor(sf::Color(200, 200, 200));
        healthBar.scoreLabel.setOutlineThickness(1.f);
        healthBar.scoreLabel.setOutlineColor(sf::Color::Black);

        // Valeur du score - Grande et dorée
        healthBar.scoreValue.setFont(debugFont);
        healthBar.scoreValue.setCharacterSize(18U);  // Augmenté de 11 à 18
        healthBar.scoreValue.setString(std::to_string(score));
        healthBar.scoreValue.setPosition(sf::Vector2f{scorePanelX + scorePanelWidth - 70.f, scorePanelY + 4.f});
        healthBar.scoreValue.setFillColor(scoreColor);  // Même couleur que la bordure
        healthBar.scoreValue.setOutlineThickness(1.5f);
        healthBar.scoreValue.setOutlineColor(sf::Color::Black);

        playerHealthBars.push_back(healthBar);
        ++index;
    }

    // Diagnostic: si le joueur local est absent des données, log toutes les secondes pour faciliter le debug
    static int debugCounter = 0;
    if ((++debugCounter % 60) == 0 && playerId >= 0) {
        const bool hasScore = currentSnapshot.playerScores.count(playerId) != 0;
        const bool hasLives = currentSnapshot.playerLives.count(playerId) != 0;
        if (!hasScore || !hasLives) {
            std::cout << "[GuiApp] Debug: playerId=" << playerId << " absent des données (score="
                      << hasScore << ", lives=" << hasLives << ")" << std::endl;
        }
    }
}

void GuiApp::renderVictoryScreen() {
    if (!victoryTitle || !victorySubtitle || !nextLevelText) {
        return;
    }
    // Animation pulsante pour le titre
    float pulse = (std::sin(victoryAnimationTime * 3.0f) + 1.0f) / 2.0f;
    std::uint8_t alpha = static_cast<std::uint8_t>(200.f + pulse * 55.f);
    
    victoryTitle->setFillColor(sf::Color(0, 255, 0, alpha));
    
    // Centrer les textes
    sf::Vector2u windowSize = window.Handle().getSize();
    float centerX = windowSize.x / 2.0f;
    float centerY = windowSize.y / 2.0f;
    
    // Position du titre
    sf::FloatRect titleBounds = victoryTitle->getLocalBounds();
    victoryTitle->setPosition(sf::Vector2f(centerX - titleBounds.width / 2.0f, centerY - 100.0f));

    // Position du sous-titre
    sf::FloatRect subtitleBounds = victorySubtitle->getLocalBounds();
    victorySubtitle->setPosition(sf::Vector2f(centerX - subtitleBounds.width / 2.0f, centerY - 30.0f));

    // Position du texte de niveau suivant (apparaît après 2 secondes)
    if (victoryAnimationTime > 2.0f) {
        sf::FloatRect nextLevelBounds = nextLevelText->getLocalBounds();
        nextLevelText->setPosition(sf::Vector2f(centerX - nextLevelBounds.width / 2.0f, centerY + 50.0f));

        // Animation clignotante pour le texte de niveau suivant
        float blink = std::sin(victoryAnimationTime * 4.0f);
        if (blink > 0.0f) {
            nextLevelText->setFillColor(sf::Color::Cyan);
        } else {
            nextLevelText->setFillColor(sf::Color(0, 255, 255, 100));
        }
    }

    // Dessiner l'overlay et les textes
    window.Handle().draw(victoryOverlay);
    window.Handle().draw(*victoryTitle);
    window.Handle().draw(*victorySubtitle);

    if (victoryAnimationTime > 2.0f) {
        window.Handle().draw(*nextLevelText);
    }
}

// Note: parameterless sendHello was removed. Use sendHello(playerName) instead.

void GuiApp::sendHello(const std::string& playerName)
{
    const unsigned short localPort = socket.getLocalPort();

    // Send HELLO to hub for matchmaking/state tracking.
    sf::Packet hubPacket;
    hubPacket << static_cast<sf::Uint8>(0x01); // HubMessageType::Hello
    hubPacket << playerName;
    if (socket.send(hubPacket, serverIp, hubPort) != sf::Socket::Done) {
        std::cerr << "[GuiApp] Failed to send HELLO to hub on port " << hubPort << std::endl;
    } else {
        std::cout << "[GuiApp] HELLO sent to hub on port " << hubPort
                  << " from local port " << localPort << " name=" << playerName << std::endl;
    }

    // Also send HELLO directly to the game server using the shared serializer.
    HelloMsg helloMsg{};
    helloMsg.playerName = playerName;
    helloMsg.version = 1;
    auto payload = Serializer::serializeHello(helloMsg);
    if (socket.send(payload.data(), payload.size(), serverIp, serverPort) != sf::Socket::Done) {
        std::cerr << "[GuiApp] Failed to send HELLO to game server on port " << serverPort << std::endl;
    } else {
        std::cout << "[GuiApp] HELLO sent to game server on port " << serverPort << std::endl;
    }
}

void GuiApp::startMatchmaking(const std::string& playerName)
{
    // Called after the client-side menu reports the player is ready.
    sendHello(playerName);
}