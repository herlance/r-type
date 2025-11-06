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
#include "../include/Menu.hpp"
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
            hubPort(hubPortValue),
            currentScore(0)
{
    if (auto status = socket.bind(sf::Socket::AnyPort); status != sf::Socket::Status::Done) {
    }
    socket.setBlocking(false);

    if (ipAddress.empty()) {
        serverIp = sf::IpAddress::LocalHost;
    } else {
        serverIp = sf::IpAddress(ipAddress);
        if (serverIp == sf::IpAddress::None) {
            serverIp = sf::IpAddress::LocalHost;
        }
    }

    mapPos = {0.f, 0.f};
    if (!mapTexture.loadFromFile("ressources/map.png")) {
    } else {
        mapSprite.emplace(mapTexture);
    }
    
    if (!debugFont.loadFromFile("ressources/font.ttf")) {
    } else {
        debugText = sf::Text("", debugFont, 16U);
        debugText->setFillColor(sf::Color::White);
        debugText->setPosition(sf::Vector2f{8.f, 8.f});
        
        statsTitle = sf::Text("Players", debugFont, 20U);
        statsTitle->setFillColor(sf::Color::White);
        statsTitle->setPosition(sf::Vector2f{10.f, 40.f});
        
        showingVictoryScreen = false;
        victoryAnimationTime = 0.0f;
        
        victoryTitle = sf::Text("NIVEAU TERMINÉ!", debugFont, 48U);
        victoryTitle->setFillColor(sf::Color::Green);
        
        victorySubtitle = sf::Text("Félicitations!", debugFont, 24U);
        victorySubtitle->setFillColor(sf::Color::White);
        
        nextLevelText = sf::Text("Préparation du niveau suivant...", debugFont, 20U);
        nextLevelText->setFillColor(sf::Color::Cyan);
    }
    victoryOverlay.setSize(sf::Vector2f(static_cast<float>(width), static_cast<float>(height)));
    victoryOverlay.setFillColor(sf::Color(0, 0, 0, 150));
    endGameScreen.loadFont("ressources/Font/PressStart2P-Regular.ttf");
    
    playerTexture.loadFromFile("ressources/player.png");
    enemyTexture.loadFromFile("ressources/ennemi.png");
    missileTexture.loadFromFile("ressources/missile.png");
    enemyMissileTexture.loadFromFile("ressources/e_missile.png");

    menu.loadFont("ressources/Font/PressStart2P-Regular.ttf");

    chatUI.initialize(window.Handle());
    
    chatUI.setOnSendMessage([this](const std::string& message) {
        if (message.empty()) return;

        ChatMessage chatMsg;
        chatMsg.senderId = this->playerId;
        chatMsg.senderName = "Player" + std::to_string(this->playerId);
        chatMsg.content = message;
        chatMsg.timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()
        ).count();
        chatMsg.type = ChatMessageType::GLOBAL;
        
        std::vector<uint8_t> serialized = ChatSerializer::serialize(chatMsg);
        std::vector<uint8_t> packet;
        packet.push_back(static_cast<uint8_t>(MessageType::CHAT));
        packet.insert(packet.end(), serialized.begin(), serialized.end());
        
        sf::Socket::Status status = socket.send(packet.data(), packet.size(), serverIp, serverPort);
        if (status == sf::Socket::Done) {
            chatUI.addMessage(chatMsg.senderName, chatMsg.content, sf::Color::Cyan);
        }
    });

    this->voiceChat = std::make_unique<VoiceChat>([this](const std::vector<uint8_t>& payload) {
        std::vector<uint8_t> packet;
        packet.push_back(static_cast<uint8_t>(MessageType::VOICE));
        packet.insert(packet.end(), payload.begin(), payload.end());
        if (packet.empty()) return;
        socket.send(packet.data(), packet.size(), serverIp, serverPort);
    });
}

GuiApp::~GuiApp()
{
    running = false;
}

void GuiApp::run()
{
    sf::Clock clock;
    while (running && window.isOpen()) {
    float dt = clock.restart().asSeconds();
    
    sf::Event event;
    while (window.Handle().pollEvent(event)) {
        if (endGameActive) {
            endGameScreen.processEvent(event, window.Handle());
            if (endGameScreen.getAction() != EndGameAction::NONE) {
                EndGameAction action = endGameScreen.getAction();
                endGameScreen.close();
                endGameActive = false;
                if (action == EndGameAction::RESTART) {
                    lastPlayerIdBeforeMenu = playerId;
                    sendDisconnect();
                    auto preservedPlayers = currentSnapshot.players;
                    currentSnapshot = GameSnapshot{};
                    currentSnapshot.players = preservedPlayers;
                    playerStatTexts.clear();

                    displayPlayerId = lastPlayerIdBeforeMenu;
                    if (displayPlayerId >= 0) {
                        currentSnapshot.playerScores[displayPlayerId] = 0;
                        currentSnapshot.playerLives[displayPlayerId] = INITIAL_LIVES;
                    }

                    hideOtherPlayers = true;
                    hideOtherPlayersFrames = 180;

                    playerId = -1;
                    heartbeatStarted = false;

                    if (savedPlayerName.empty()) savedPlayerName = "Player";
                    startMatchmaking(savedPlayerName);

                    showingMenu = false;
                } else if (action == EndGameAction::QUIT) {
                    running = false;
                    window.Handle().close();
                } else if (action == EndGameAction::NEXT_LEVEL) {
                    running = false;
                    window.Handle().close();
                }
            }
            continue;
        }

        if (showingMenu) {
            menu.handleEvent(event, window.Handle());
            // If the menu requested an action, handle it immediately
            if (menu.getAction() == MenuAction::START) {
                std::string name = menu.getPlayerName();
                if (name.empty()) {
                    menu.resetAction();
                } else {
                    sendDisconnect();
                    savedPlayerName = name;
                    playerId = -1;
                    heartbeatStarted = false;
                    startMatchmaking(savedPlayerName);
                    menu = Menu();
                    menu.loadFont("ressources/Font/PressStart2P-Regular.ttf");
                    showingMenu = false;
                }
            } else if (menu.getAction() == MenuAction::QUIT) {
                running = false;
                window.Handle().close();
            }
            continue;
        }
        if (event.type == sf::Event::Closed) {
            window.Handle().close();
        }
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
            if (chatUI.isVisible()) {
                chatUI.hide();
                continue;
            } else {
                window.Handle().close();
            }
        }
        
        if (chatUI.isVisible()) {
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Return || event.key.code == sf::Keyboard::Enter) {
                    if (!chatToggleKeyPressed) {
                        chatUI.handleEvent(event);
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
            
            chatUI.handleEvent(event);
        } else {
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Return || event.key.code == sf::Keyboard::Enter) {
                    if (!chatToggleKeyPressed) {
                        chatUI.show();
                        chatToggleKeyPressed = true;
                    }
                    continue;
                }
                // Push-to-Talk: press T to start capturing
                if (event.key.code == sf::Keyboard::T) {
                    if (!pttPressed && voiceChat) {
                        if (voiceChat->startCapture()) {
                            pttPressed = true;
                        }
                    }
                }
            }
            
            if (event.type == sf::Event::KeyReleased) {
                if (event.key.code == sf::Keyboard::Return || event.key.code == sf::Keyboard::Enter) {
                    chatToggleKeyPressed = false;
                }
                if (event.key.code == sf::Keyboard::T) {
                    if (pttPressed && voiceChat) {
                        voiceChat->stopCapture();
                        pttPressed = false;
                    chatToggleKeyPressed = false;
                }
            }
        }
    }
    
    if (hideOtherPlayers && hideOtherPlayersFrames > 0) {
        --hideOtherPlayersFrames;
        if (hideOtherPlayersFrames <= 0) {
            hideOtherPlayers = false;
            displayPlayerId = -1;
        }
    }

    if (mapSprite) {
            rtype::manageViewMap(*mapSprite, mapPos, mapSpeed, dt);
        }

        if (heartbeatStarted && playerId >= 0) {
            auto now = std::chrono::steady_clock::now();
            if (std::chrono::duration_cast<std::chrono::milliseconds>(now - lastHeartbeat).count() > 1000) {
                sf::Packet heartbeat;
                heartbeat << static_cast<sf::Uint8>(0x05);
                heartbeat << static_cast<sf::Int32>(playerId);
                socket.send(heartbeat, serverIp, hubPort);
                lastHeartbeat = now;
            }
        }

    {
    int8_t dx = 0;
    int8_t dy = 0;
    uint8_t shoot = 0;
    
    if (!chatUI.isFocused() && !chatUI.isVisible()) {
        auto actions = input.poll();

        for (auto& action : actions) {
            switch (action) {
                case InputType::LEFT: dx = -1; break;
                case InputType::RIGHT: dx = 1; break;
                case InputType::UP: dy = -1; break;
                case InputType::DOWN: dy = 1; break;
                case InputType::SHOOT: shoot = 2; break;
            }
        }
    }
    InputMsg msg{};
    msg.playerId = static_cast<uint8_t>(playerId >= 0 ? playerId : 0);
    msg.shoot = shoot;
    msg.dx = dx;
    msg.dy = dy;

    if (playerId >= 0) {
        auto payload = Serializer::serializeInput(msg);
        socket.send(payload.data(), payload.size(), serverIp, serverPort);
    }
    }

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
                            case 0x02: {
                                sf::Int32 assignedId;
                                std::string playerName;
                                if (packet >> assignedId >> playerName) {
                                    this->playerId = assignedId;
                                }
                                break;
                            }
                            case 0x03: {
                                sf::Uint32 position;
                                packet >> position;
                                break;
                            }
                            case 0x04: {
                                sf::Int32 roomId;
                                std::string hostAddress;
                                sf::Uint16 hostPortValue;
                                packet >> roomId >> hostAddress >> hostPortValue;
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
                                if (packet.getDataSize() >= 5) {
                                    const char* data = static_cast<const char*>(packet.getData());
                                    int receivedClientId;
                                    std::memcpy(&receivedClientId, data + 1, sizeof(receivedClientId));
                                    playerId = receivedClientId;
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
                                        std::string displayName = "Player";
                                        int scoreToShow = 0;
                                        if (playerId >= 0) {
                                            auto it = currentSnapshot.playerNames.find(playerId);
                                            if (it != currentSnapshot.playerNames.end() && !it->second.empty()) displayName = it->second;
                                            auto sit = currentSnapshot.playerScores.find(playerId);
                                            if (sit != currentSnapshot.playerScores.end()) scoreToShow = sit->second;
                                        } else if (!savedPlayerName.empty()) {
                                            displayName = savedPlayerName;
                                            for (const auto& kv : currentSnapshot.playerNames) {
                                                if (kv.second == savedPlayerName) {
                                                    auto sit = currentSnapshot.playerScores.find(kv.first);
                                                    if (sit != currentSnapshot.playerScores.end()) {
                                                        scoreToShow = sit->second;
                                                        break;
                                                    }
                                                }
                                            }
                                        }
                                        endGameScreen.open(EndGameType::GAME_OVER, scoreToShow, displayName);
                                        endGameActive = true;
                                    } else if (currentSnapshot.gameState == 2) {
                                        std::string displayName = "Player";
                                        int scoreToShow = 0;
                                        if (playerId >= 0) {
                                            auto it = currentSnapshot.playerNames.find(playerId);
                                            if (it != currentSnapshot.playerNames.end() && !it->second.empty()) displayName = it->second;
                                            auto sit = currentSnapshot.playerScores.find(playerId);
                                            if (sit != currentSnapshot.playerScores.end()) scoreToShow = sit->second;
                                        } else if (!savedPlayerName.empty()) {
                                            displayName = savedPlayerName;
                                            for (const auto& kv : currentSnapshot.playerNames) {
                                                if (kv.second == savedPlayerName) {
                                                    auto sit = currentSnapshot.playerScores.find(kv.first);
                                                    if (sit != currentSnapshot.playerScores.end()) {
                                                        scoreToShow = sit->second;
                                                        break;
                                                    }
                                                }
                                            }
                                        }
                                        endGameScreen.open(EndGameType::VICTORY, scoreToShow, displayName);
                                        endGameActive = true;
                                    }
                                } catch (const std::exception&) {
                                }
                                break;
                            }
                            case MessageType::CHAT: {
                                const void* packetData = packet.getData();
                                std::size_t packetSize = packet.getDataSize();
                                
                                if (packetSize > 1) {
                                    std::vector<uint8_t> chatData(
                                        static_cast<const uint8_t*>(packetData) + 1,
                                        static_cast<const uint8_t*>(packetData) + packetSize
                                    );
                                    
                                    try {
                                        ChatMessage msg = ChatSerializer::deserialize(chatData);
                                        
                                        if (msg.senderId != playerId) {
                                            sf::Color msgColor = sf::Color::White;
                                            if (msg.type == ChatMessageType::SYSTEM) {
                                                msgColor = sf::Color::Yellow;
                                            } else if (msg.type == ChatMessageType::PRIVATE) {
                                                msgColor = sf::Color::Magenta;
                                            } else if (msg.type == ChatMessageType::GLOBAL) {
                                                msgColor = sf::Color::Green;
                                            }
                                            
                                            chatUI.addMessage(msg.senderName, msg.content, msgColor);
                                        }
                                    } catch (const std::exception&) {
                                    }
                                }
                                break;
                            }
                            default:
                                break;
                        }
                    }
                }
            }
        }

        window.clear();
        if (mapSprite) {
            window.Handle().draw(*mapSprite);
        }
        
        
        const bool fontReady = statsTitle.has_value();

        for (const auto& p : currentSnapshot.players) {
            if (hideOtherPlayers && displayPlayerId >= 0 && static_cast<int>(p.id) != displayPlayerId) {
                continue;
            }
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

  
                if (hideOtherPlayers && displayPlayerId >= 0) {
                    if (static_cast<int>(p.id) == displayPlayerId) {
                        nameText.setFillColor(sf::Color::Yellow);
                    } else {
                        nameText.setFillColor(sf::Color::White);
                    }
                }
                window.Handle().draw(nameText);
            }
        }
        for (const auto& e : currentSnapshot.enemies) {
            sf::Sprite r(enemyTexture);
            r.setOrigin(sf::Vector2f{enemyTexture.getSize().x / 2.f, enemyTexture.getSize().y / 2.f});
                r.setScale(sf::Vector2f{0.5f, 0.5f});
            r.setPosition(sf::Vector2f{e.x, e.y});
            window.Handle().draw(r);
        }
        for (const auto& pr : currentSnapshot.projectiles) {
            sf::Texture& texture = (pr.spriteId == 4) ? enemyMissileTexture : missileTexture;
            sf::Sprite c(texture);
            c.setOrigin(sf::Vector2f{texture.getSize().x / 2.f, texture.getSize().y / 2.f});
            float scale = (pr.spriteId == 4) ? 0.25f : 0.5f;
            c.setScale(sf::Vector2f{scale, scale});
            c.setPosition(sf::Vector2f{pr.x, pr.y});
            window.Handle().draw(c);
        }

        if (statsTitle) {
            window.Handle().draw(*statsTitle);
            
            for (const auto& healthBar : playerHealthBars) {
                window.Handle().draw(healthBar.healthCircle);
                window.Handle().draw(healthBar.livesText);
                
                window.Handle().draw(healthBar.healthBackgroundLeft);
                window.Handle().draw(healthBar.healthBackground);
                window.Handle().draw(healthBar.healthBackgroundRight);
                
                window.Handle().draw(healthBar.healthForegroundLeft);
                window.Handle().draw(healthBar.healthForeground);
                window.Handle().draw(healthBar.healthForegroundRight);
                
                window.Handle().draw(healthBar.nameText);
                window.Handle().draw(healthBar.scoreText);
            }
        }
        
        chatUI.render(window.Handle());

        if (endGameActive) {
            endGameScreen.draw(window.Handle());
        }

        if (showingMenu) {
            sf::RectangleShape bg(sf::Vector2f(static_cast<float>(window.Handle().getSize().x), static_cast<float>(window.Handle().getSize().y)));
            bg.setFillColor(sf::Color(0,0,0,200));
            window.Handle().draw(bg);
            menu.draw(window.Handle());
        }

        if (voiceChat) voiceChat->update();

        window.display();
        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }
}

void GuiApp::updateScoreAndLivesDisplay() {
    if (!statsTitle) {
        playerStatTexts.clear();
        playerHealthBars.clear();
        return;
    }

    std::vector<int> playerIds;
    playerIds.reserve(currentSnapshot.playerScores.size() + currentSnapshot.playerLives.size());

    if (hideOtherPlayers && displayPlayerId >= 0) {
        bool hasScore = currentSnapshot.playerScores.count(displayPlayerId) != 0;
        bool hasLives = currentSnapshot.playerLives.count(displayPlayerId) != 0;
        if (hasScore || hasLives) {
            playerIds.push_back(displayPlayerId);
        }
    } else {
        for (const auto& [id, _] : currentSnapshot.playerScores) {
            playerIds.push_back(id);
        }
        for (const auto& [id, _] : currentSnapshot.playerLives) {
            if (std::find(playerIds.begin(), playerIds.end(), id) == playerIds.end()) {
                playerIds.push_back(id);
            }
        }

        std::sort(playerIds.begin(), playerIds.end());
    }

    const std::size_t playerCount = playerIds.size();
    statsTitle->setString("");

    playerStatTexts.clear();
    playerHealthBars.clear();
    playerHealthBars.reserve(playerCount);

    const float screenWidth = 1920.f;
    const float topMargin = 50.f;

    std::size_t index = 0;
    for (int id : playerIds) {
        const auto scoreIt = currentSnapshot.playerScores.find(id);
        const auto livesIt = currentSnapshot.playerLives.find(id);

        const int score = scoreIt != currentSnapshot.playerScores.end() ? scoreIt->second : 0;
        const int lives = livesIt != currentSnapshot.playerLives.end() ? livesIt->second : 3;

        const auto nameIt = currentSnapshot.playerNames.find(id);
        std::string displayName = (nameIt != currentSnapshot.playerNames.end() && !nameIt->second.empty())
            ? nameIt->second
            : ("P" + std::to_string(id + 1));

        float xPos = (index == 0) ? 20.f : (screenWidth - 280.f);

        HealthBar healthBar;
        healthBar.playerId = id;

        // === Dimensions ===
        const float circleRadius = 25.f;
        const float barWidth = 200.f;
        const float barHeight = 18.f;
        const float cornerRadius = barHeight / 2.f;
        
        // Positions
        const float baseY = topMargin + 35.f;
        const float circleX = xPos + 10.f;
        const float circleY = baseY - circleRadius;  // Cercle centré sur la barre
        const float barX = xPos + 65.f;
        const float barY = baseY - (barHeight / 2.f);

        healthBar.nameText.setFont(debugFont);
        healthBar.nameText.setCharacterSize(20U);
        healthBar.nameText.setString(displayName);
        healthBar.nameText.setPosition(sf::Vector2f{xPos + 15.f, 15.f});
        healthBar.nameText.setFillColor(sf::Color::White);
        healthBar.nameText.setOutlineThickness(2.f);
        healthBar.nameText.setOutlineColor(sf::Color::Black);
        healthBar.nameText.setStyle(sf::Text::Bold);

        healthBar.healthCircle.setRadius(circleRadius);
        healthBar.healthCircle.setPosition(sf::Vector2f{circleX, circleY});
        healthBar.healthCircle.setFillColor(sf::Color(50, 25, 50));
        healthBar.healthCircle.setOutlineThickness(3.f);
        healthBar.healthCircle.setOutlineColor(sf::Color(220, 120, 220));

        healthBar.livesText.setFont(debugFont);
        healthBar.livesText.setCharacterSize(15U);
        healthBar.livesText.setString(std::to_string(score));
        healthBar.livesText.setFillColor(sf::Color::White);
        healthBar.livesText.setStyle(sf::Text::Bold);
        sf::FloatRect textBounds = healthBar.livesText.getLocalBounds();
        healthBar.livesText.setOrigin(textBounds.left + textBounds.width / 2.f,
                                       textBounds.top + textBounds.height / 2.f);
        healthBar.livesText.setPosition(circleX + circleRadius, circleY + circleRadius);

        healthBar.healthBackground.setSize(sf::Vector2f{barWidth - barHeight, barHeight});
        healthBar.healthBackground.setPosition(sf::Vector2f{barX + cornerRadius, barY});
        healthBar.healthBackground.setFillColor(sf::Color(20, 10, 25));

        healthBar.healthBackgroundLeft.setRadius(cornerRadius);
        healthBar.healthBackgroundLeft.setPosition(sf::Vector2f{barX, barY});
        healthBar.healthBackgroundLeft.setFillColor(sf::Color(20, 10, 25));

        healthBar.healthBackgroundRight.setRadius(cornerRadius);
        healthBar.healthBackgroundRight.setPosition(sf::Vector2f{barX + barWidth - barHeight, barY});
        healthBar.healthBackgroundRight.setFillColor(sf::Color(20, 10, 25));

        float healthPercent = std::clamp(static_cast<float>(lives) / 3.f, 0.f, 1.f);
        float filledWidth = barWidth * healthPercent;

        sf::Color fillColor;
        if (healthPercent > 0.75f) {
            fillColor = sf::Color(255, 100, 255);
        } else if (healthPercent > 0.5f) {
            fillColor = sf::Color(200, 80, 200);
        } else if (healthPercent > 0.25f) {
            fillColor = sf::Color(150, 60, 150);
        } else if (healthPercent > 0.f) {
            fillColor = sf::Color(120, 40, 120);
        } else {
            fillColor = sf::Color::Transparent;
        }

        if (filledWidth > 0.f) {
            healthBar.healthForegroundLeft.setRadius(cornerRadius);
            healthBar.healthForegroundLeft.setPosition(sf::Vector2f{barX, barY});
            healthBar.healthForegroundLeft.setFillColor(fillColor);
        } else {
            healthBar.healthForegroundLeft.setRadius(0.f);
        }

        if (filledWidth > barHeight * 2.f) {
            healthBar.healthForeground.setSize(sf::Vector2f{filledWidth - barHeight * 2.f, barHeight});
            healthBar.healthForeground.setPosition(sf::Vector2f{barX + cornerRadius, barY});
            healthBar.healthForeground.setFillColor(fillColor);
        } else if (filledWidth > barHeight) {
            healthBar.healthForeground.setSize(sf::Vector2f{filledWidth - barHeight, barHeight});
            healthBar.healthForeground.setPosition(sf::Vector2f{barX + cornerRadius, barY});
            healthBar.healthForeground.setFillColor(fillColor);
        } else {
            healthBar.healthForeground.setSize(sf::Vector2f{0.f, 0.f});
        }

        if (filledWidth >= barWidth - cornerRadius) {
            healthBar.healthForegroundRight.setRadius(cornerRadius);
            healthBar.healthForegroundRight.setPosition(sf::Vector2f{barX + barWidth - barHeight, barY});
            healthBar.healthForegroundRight.setFillColor(fillColor);
        } else {
            healthBar.healthForegroundRight.setRadius(0.f);
        }

        healthBar.scoreText.setFont(debugFont);
        healthBar.scoreText.setCharacterSize(12U);
        healthBar.scoreText.setString("HP: " + std::to_string(lives) + "/3");
        healthBar.scoreText.setPosition(sf::Vector2f{xPos + 15.f, barY + barHeight + 3.f});
        healthBar.scoreText.setFillColor(sf::Color(140, 120, 160));

        playerHealthBars.push_back(healthBar);
        ++index;
    }

    if (playerId >= 0) {
        auto scoreIt = currentSnapshot.playerScores.find(playerId);
        if (scoreIt != currentSnapshot.playerScores.end()) {
            currentScore = scoreIt->second;
        }
    } else if (displayPlayerId >= 0) {
        auto scoreIt = currentSnapshot.playerScores.find(displayPlayerId);
        if (scoreIt != currentSnapshot.playerScores.end()) {
            currentScore = scoreIt->second;
        }
    }
}

void GuiApp::renderVictoryScreen() {
    if (!victoryTitle || !victorySubtitle || !nextLevelText) {
        return;
    }
    float pulse = (std::sin(victoryAnimationTime * 3.0f) + 1.0f) / 2.0f;
    std::uint8_t alpha = static_cast<std::uint8_t>(200.f + pulse * 55.f);
    
    victoryTitle->setFillColor(sf::Color(0, 255, 0, alpha));
    
    sf::Vector2u windowSize = window.Handle().getSize();
    float centerX = windowSize.x / 2.0f;
    float centerY = windowSize.y / 2.0f;
    
    sf::FloatRect titleBounds = victoryTitle->getLocalBounds();
    victoryTitle->setPosition(sf::Vector2f(centerX - titleBounds.width / 2.0f, centerY - 100.0f));

    sf::FloatRect subtitleBounds = victorySubtitle->getLocalBounds();
    victorySubtitle->setPosition(sf::Vector2f(centerX - subtitleBounds.width / 2.0f, centerY - 30.0f));

    if (victoryAnimationTime > 2.0f) {
        sf::FloatRect nextLevelBounds = nextLevelText->getLocalBounds();
        nextLevelText->setPosition(sf::Vector2f(centerX - nextLevelBounds.width / 2.0f, centerY + 50.0f));

        float blink = std::sin(victoryAnimationTime * 4.0f);
        if (blink > 0.0f) {
            nextLevelText->setFillColor(sf::Color::Cyan);
        } else {
            nextLevelText->setFillColor(sf::Color(0, 255, 255, 100));
        }
    }

    window.Handle().draw(victoryOverlay);
    window.Handle().draw(*victoryTitle);
    window.Handle().draw(*victorySubtitle);

    if (victoryAnimationTime > 2.0f) {
        window.Handle().draw(*nextLevelText);
    }
}

void GuiApp::sendHello(const std::string& playerName)
{
    sf::Packet hubPacket;
    hubPacket << static_cast<sf::Uint8>(0x01);
    hubPacket << playerName;
    socket.send(hubPacket, serverIp, hubPort);

    HelloMsg helloMsg{};
    helloMsg.playerName = playerName;
    helloMsg.version = 1;
    auto payload = Serializer::serializeHello(helloMsg);
    socket.send(payload.data(), payload.size(), serverIp, serverPort);
}

void GuiApp::sendDisconnect()
{
    // Send DISCONNECT to hub (if connected)
    if (hubPort != 0) {
        int idToSend = (playerId >= 0) ? playerId : lastPlayerIdBeforeMenu;
        if (idToSend >= 0) {
            sf::Packet p;
            p << static_cast<sf::Uint8>(0x06); // HubMessageType::Disconnect
            p << static_cast<sf::Int32>(idToSend);
            if (socket.send(p, serverIp, hubPort) != sf::Socket::Done) {
            } else {
                std::cout << "GuiApp Sent DISCONNECT to hub for playerId=" << idToSend << std::endl;
            }
        } else {
        }
    }

    // Send DISCONNECT to game server (simple 1-byte message)
    std::vector<uint8_t> buf;
    buf.push_back(static_cast<uint8_t>(MessageType::DISCONNECT));
    if (socket.send(buf.data(), buf.size(), serverIp, serverPort) != sf::Socket::Done) {
        std::cerr << "Failed to send DISCONNECT to game server" << std::endl;
    } else {
        std::cout << "Sent DISCONNECT to game server" << std::endl;
    }
}

void GuiApp::startMatchmaking(const std::string& playerName)
{
    savedPlayerName = playerName;
    sendHello(playerName);
}