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
    // Initialize restart timestamp in the past so initial snapshots are not ignored
    lastRestartTime = std::chrono::steady_clock::now() - std::chrono::seconds(10);
    // Ensure savedPlayerName is empty until the menu provides one
    savedPlayerName = std::string();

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
    
    // Initialize EndGameScreen
    if (!endGameScreen.loadFont("ressources/Font/PressStart2P-Regular.ttf")) {
        std::cerr << "[GuiApp] Failed to load font for EndGameScreen" << std::endl;
    }
    isGameOver = false;
    
    // Initialize restart time to a very old time (so we don't ignore the first Game Over)
    lastRestartTime = std::chrono::steady_clock::now() - std::chrono::hours(24);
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

void GuiApp::run()
{
    sf::Clock clock;
    // Lambda pour convertir le statut du socket en string (utilisé pour debug)
    [[maybe_unused]] auto statusToString = [](sf::Socket::Status status) {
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
            sendDisconnect();
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            window.Handle().close();
        }
        
        // If Game Over screen is open, handle its events first
        if (endGameScreen.isOpen()) {
            endGameScreen.processEvent(event, window.Handle());
            
            // Check if user made a choice
            EndGameAction action = endGameScreen.getAction();
            if (action == EndGameAction::QUIT) {
                std::cout << "[GuiApp] User chose to quit from Game Over screen" << std::endl;
                sendDisconnect();
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
                window.Handle().close();
                running = false;
            } else if (action == EndGameAction::RESTART) {
                const int oldGameId = playerId;
                const int oldHubId = hubPlayerId;
                std::cout << "[GuiApp] User chose RESTART - requesting clean disconnect (hubId="
                          << oldHubId << ", gameId=" << oldGameId << ")" << std::endl;

                sendDisconnect();
                std::this_thread::sleep_for(std::chrono::milliseconds(50));

                // std::cout << "[GuiApp] ============================================" << std::endl;
                // std::cout << "[GuiApp] User chose to RESTART - Full game reset" << std::endl;
                // std::cout << "[GuiApp] ============================================" << std::endl;
                
                // 1. Fermer l'écran Game Over
                endGameScreen.close();
                isGameOver = false;
                
                // Enregistrer le moment du restart pour ignorer les anciens Game Over du serveur
                lastRestartTime = std::chrono::steady_clock::now();
                std::cout << "[GuiApp] Restart timestamp recorded - will ignore Game Over for 3 seconds" << std::endl;
                
                // 2. Réinitialiser complètement le snapshot de jeu
                currentSnapshot = GameSnapshot{};
                currentSnapshot.players.clear();
                currentSnapshot.enemies.clear();
                currentSnapshot.projectiles.clear();
                currentSnapshot.playerScores.clear();
                currentSnapshot.playerLives.clear();
                currentSnapshot.playerNames.clear();
                currentSnapshot.gameState = 0; // État de jeu normal
                
                // 3. Réinitialiser les barres de vie affichées
                playerHealthBars.clear();
                playerStatTexts.clear();
                // Mettre à jour l'affichage des scores/vies pour refléter le reset immédiat
                updateScoreAndLivesDisplay();
                
                // 4. Utiliser le nom sauvegardé (choisi par le joueur) si présent
                std::string nameToUse = savedPlayerName.empty()
                    ? (oldGameId >= 0 ? ("Player" + std::to_string(oldGameId)) : std::string("Player"))
                    : savedPlayerName;
                
                // 5. Fermer et rouvrir la socket pour forcer une vraie reconnexion
                std::cout << "[GuiApp] Closing old socket connection (playerId=" << oldGameId << ")..." << std::endl;
                socket.unbind();
                
                // Attendre un peu pour être sûr que la socket est bien fermée
                std::this_thread::sleep_for(std::chrono::milliseconds(200));
                
                // 6. Réinitialiser l'ID du joueur et le heartbeat
                int oldPlayerId = oldGameId;
                hubPlayerId = -1;
                playerId = -1;
                heartbeatStarted = false;
                
                // 7. Rebinder la socket sur un nouveau port
                if (auto status = socket.bind(sf::Socket::AnyPort); status != sf::Socket::Status::Done) {
                    std::cerr << "[GuiApp] ERROR: Failed to rebind socket after restart!" << std::endl;
                } else {
                    unsigned short newPort = socket.getLocalPort();
                    std::cout << "[GuiApp] Socket rebound to new local port: " << newPort << std::endl;
                    socket.setBlocking(false);
                    
                    // 8. Envoyer un nouveau HELLO au serveur comme un nouveau client
                    std::cout << "[GuiApp] Sending HELLO as NEW player (was hubId=" << oldHubId
                              << ", gameId=" << oldPlayerId << ", name=" << nameToUse << ")" << std::endl;
                    
                    // Attendre un peu avant d'envoyer le HELLO
                    std::this_thread::sleep_for(std::chrono::milliseconds(100));
                    
                    sendHello(nameToUse);
                    
                    std::cout << "[GuiApp] Game restart initiated! Waiting for HELLO_ACK from server..." << std::endl;
                }
            }
            continue; // Skip other event handling when Game Over is shown
        }
        
        // Handle Escape key
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
            if (chatUI.isVisible()) {
                chatUI.hide();
                continue;
            } else {
                sendDisconnect();
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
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
        if (heartbeatStarted && hubPlayerId >= 0) {
            auto now = std::chrono::steady_clock::now();
            if (std::chrono::duration_cast<std::chrono::milliseconds>(now - lastHeartbeat).count() > 1000) {
                sf::Packet heartbeat;
                heartbeat << static_cast<sf::Uint8>(0x05); // HubMessageType::Heartbeat
                heartbeat << static_cast<sf::Int32>(hubPlayerId);
                auto heartbeatStatus = socket.send(heartbeat, serverIp, hubPort);
                [[maybe_unused]] static int heartbeatErrors = 0;
                if (heartbeatStatus == sf::Socket::Done) {
                    std::cout << "Sent heartbeat for hub player " << hubPlayerId << std::endl;
                    heartbeatErrors = 0;
                } else {
                    heartbeatErrors++;
                    // std::cerr << "[GuiApp] Heartbeat send failed status="
                    //           << statusToString(heartbeatStatus)
                    //           << " localPort=" << socket.getLocalPort()
                    //           << " target=" << serverIp << ":" << hubPort
                    //           << " consecutiveFailures=" << heartbeatErrors << std::endl;
                }
                lastHeartbeat = now;
            }
        }

    {
    // Préparer les inputs
    int8_t dx = 0;
    int8_t dy = 0;
    uint8_t shoot = 0;
    
    // Ne poll et traiter les inputs QUE si le chat est fermé ET que l'écran Game Over n'est pas affiché
    if (!chatUI.isFocused() && !chatUI.isVisible() && !endGameScreen.isOpen()) {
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
            // audio.playSound("shoot", 100.f");  // Audio disabled
            break;
            }
        }
    }
    // Si le chat est ouvert ou l'écran Game Over est affiché, on envoie des inputs neutres (0,0,0)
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
        // std::cout << "[Client] Sending INPUT with playerId=" << static_cast<int>(msg.playerId)
        //           << " dx=" << static_cast<int>(dx)
        //           << " dy=" << static_cast<int>(dy)
        //           << " shoot=" << static_cast<int>(shoot) << std::endl;
    }

    auto payload = Serializer::serializeInput(msg);
    auto sendStatus = socket.send(payload.data(), payload.size(), serverIp, serverPort);
    static int inputSendCounter = 0;
    [[maybe_unused]] static int consecutiveInputErrors = 0;
    if (sendStatus != sf::Socket::Status::Done) {
        consecutiveInputErrors++;
        // std::cerr << "[GuiApp] INPUT send failed status=" << statusToString(sendStatus)
        //           << " localPort=" << socket.getLocalPort()
        //           << " target=" << serverIp << ":" << serverPort
        //           << " consecutiveFailures=" << consecutiveInputErrors << std::endl;
    } else if ((++inputSendCounter % 60) == 0) {
        consecutiveInputErrors = 0;
        // std::cout << "INPUT envoyé (sample) dx=" << static_cast<int>(dx)
        //           << " dy=" << static_cast<int>(dy)
        //           << " shoot=" << static_cast<int>(shoot)
        //           << " to " << serverIp << ":" << serverPort << std::endl;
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
                                    hubPlayerId = assignedId;
                                    std::cout << "Received hub HelloAck: assigned ID " << assignedId
                                              << " with name " << playerName << std::endl;
                                    if (playerId < 0) {
                                        this->playerId = assignedId;
                                    }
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
                                std::cout << "[GuiApp] *** HELLO_ACK received from server! ***" << std::endl;
                                // Recevoir le clientId du serveur (4 bytes après le type)
                                if (packet.getDataSize() >= 5) {
                                    const char* data = static_cast<const char*>(packet.getData());
                                    int receivedClientId;
                                    std::memcpy(&receivedClientId, data + 1, sizeof(receivedClientId));
                                    int oldId = playerId;
                                    playerId = receivedClientId;
                                    std::cout << "[GuiApp] Player ID assigned: " << playerId << " (was: " << oldId << ")" << std::endl;

                                    // Ensure the client's chosen name is associated with the new id
                                    if (!savedPlayerName.empty()) {
                                        currentSnapshot.playerNames[playerId] = savedPlayerName;
                                        std::cout << "[GuiApp] Assigned saved player name '" << savedPlayerName << "' to id " << playerId << std::endl;
                                    }

                                    // Reset this player's score and lives to defaults so they can play
                                    currentSnapshot.playerScores[playerId] = 0;
                                    currentSnapshot.playerLives[playerId] = 3;
                                    std::cout << "[GuiApp] Reset score=0 and lives=3 for playerId=" << playerId << std::endl;

                                    // Refresh displayed score/lives
                                    updateScoreAndLivesDisplay();
                                } else {
                                    std::cout << "[GuiApp] Received game HELLO_ACK (legacy, no clientId)" << std::endl;
                                }
                                std::cout << "[GuiApp] Connection established! Ready to play." << std::endl;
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

                                    // Vérifier si on doit ignorer le Game Over (juste après un restart)
                                    auto now = std::chrono::steady_clock::now();
                                    auto timeSinceRestart = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastRestartTime).count();
                                    bool ignoreGameOver = (timeSinceRestart < 3000); // Ignorer pendant 3 secondes

                                    if (currentSnapshot.gameState == 1 && !isGameOver) {
                                        if (ignoreGameOver) {
                                            std::cout << "[GuiApp] Ignoring Game Over state (just restarted " << timeSinceRestart << "ms ago)" << std::endl;
                                        } else {
                                            std::cout << "[GuiApp] GAME OVER! Opening Game Over screen..." << std::endl;
                                            isGameOver = true;
                                            
                                            // Get player score for display
                                            int finalScore = 0;
                                            if (playerId >= 0) {
                                                auto scoreIt = currentSnapshot.playerScores.find(playerId);
                                                if (scoreIt != currentSnapshot.playerScores.end()) {
                                                    finalScore = scoreIt->second;
                                                }
                                            }
                                            
                                            // Open Game Over screen
                                            endGameScreen.open(EndGameType::GAME_OVER, finalScore);
                                        }
                                    } else if (currentSnapshot.gameState == 2 && !isGameOver) {
                                        std::cout << "[GuiApp] VICTORY! Opening Victory screen..." << std::endl;
                                        isGameOver = true;
                                        
                                        // Get player score for display
                                        int finalScore = 0;
                                        if (playerId >= 0) {
                                            auto scoreIt = currentSnapshot.playerScores.find(playerId);
                                            if (scoreIt != currentSnapshot.playerScores.end()) {
                                                finalScore = scoreIt->second;
                                            }
                                        }
                                        
                                        // Open Victory screen
                                        endGameScreen.open(EndGameType::VICTORY, finalScore);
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
            
            // Dessiner les barres de vie style DAYS/FELLER avec bords arrondis
            for (const auto& healthBar : playerHealthBars) {
                // 1. Cercle score (derrière tout)
                window.Handle().draw(healthBar.healthCircle);
                window.Handle().draw(healthBar.livesText);
                
                // 2. Fond de la barre (rectangle + coins arrondis)
                window.Handle().draw(healthBar.healthBackgroundLeft);
                window.Handle().draw(healthBar.healthBackground);
                window.Handle().draw(healthBar.healthBackgroundRight);
                
                // 3. Barre remplie (rectangle + coins arrondis)
                window.Handle().draw(healthBar.healthForegroundLeft);
                window.Handle().draw(healthBar.healthForeground);
                window.Handle().draw(healthBar.healthForegroundRight);
                
                // 4. Textes
                window.Handle().draw(healthBar.nameText);
                window.Handle().draw(healthBar.scoreText);
            }
        }
        
        // Render chat UI (always last, so it appears on top)
        chatUI.render(window.Handle());
        
        // Render Game Over screen if active (on top of everything)
        if (endGameScreen.isOpen()) {
            endGameScreen.draw(window.Handle());
        }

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
        const float barX = xPos + 65.f;  // Barre commence après le cercle
        const float barY = baseY - (barHeight / 2.f);  // Centrée

        // === NOM ===
        healthBar.nameText.setFont(debugFont);  // TEST: using debugFont
        healthBar.nameText.setCharacterSize(20U);  // Plus grand
        healthBar.nameText.setString(displayName);
        healthBar.nameText.setPosition(sf::Vector2f{xPos + 15.f, 15.f});  // Plus bas
        healthBar.nameText.setFillColor(sf::Color::White);
        healthBar.nameText.setOutlineThickness(2.f);
        healthBar.nameText.setOutlineColor(sf::Color::Black);
        healthBar.nameText.setStyle(sf::Text::Bold);
        std::cout << "[DEBUG] Name configured: \"" << displayName << "\" at (" << (xPos + 15.f) << ", 15) size=20" << std::endl;

        // === CERCLE (derrière) ===
        healthBar.healthCircle.setRadius(circleRadius);
        healthBar.healthCircle.setPosition(sf::Vector2f{circleX, circleY});
        healthBar.healthCircle.setFillColor(sf::Color(50, 25, 50));
        healthBar.healthCircle.setOutlineThickness(3.f);
        healthBar.healthCircle.setOutlineColor(sf::Color(220, 120, 220));

        // Score
        healthBar.livesText.setFont(debugFont);
        healthBar.livesText.setCharacterSize(15U);
        healthBar.livesText.setString(std::to_string(score));
        healthBar.livesText.setFillColor(sf::Color::White);
        healthBar.livesText.setStyle(sf::Text::Bold);
        sf::FloatRect textBounds = healthBar.livesText.getLocalBounds();
        healthBar.livesText.setOrigin(textBounds.left + textBounds.width / 2.f,
                                       textBounds.top + textBounds.height / 2.f);
        healthBar.livesText.setPosition(circleX + circleRadius, circleY + circleRadius);

        // === BARRE FOND ===
        healthBar.healthBackground.setSize(sf::Vector2f{barWidth - barHeight, barHeight});
        healthBar.healthBackground.setPosition(sf::Vector2f{barX + cornerRadius, barY});
        healthBar.healthBackground.setFillColor(sf::Color(20, 10, 25));

        healthBar.healthBackgroundLeft.setRadius(cornerRadius);
        healthBar.healthBackgroundLeft.setPosition(sf::Vector2f{barX, barY});
        healthBar.healthBackgroundLeft.setFillColor(sf::Color(20, 10, 25));

        healthBar.healthBackgroundRight.setRadius(cornerRadius);
        healthBar.healthBackgroundRight.setPosition(sf::Vector2f{barX + barWidth - barHeight, barY});
        healthBar.healthBackgroundRight.setFillColor(sf::Color(20, 10, 25));

        // === BARRE REMPLIE ===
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

        // Afficher le coin droit SEULEMENT si la barre est vraiment pleine (>95%)
        if (healthPercent >= 0.95f) {
            healthBar.healthForegroundRight.setRadius(cornerRadius);
            healthBar.healthForegroundRight.setPosition(sf::Vector2f{barX + filledWidth - barHeight, barY});
            healthBar.healthForegroundRight.setFillColor(fillColor);
        } else {
            // Complètement masquer le coin droit
            healthBar.healthForegroundRight.setRadius(0.f);
            healthBar.healthForegroundRight.setFillColor(sf::Color::Transparent);
        }

        // === TEXTE HP ===
        healthBar.scoreText.setFont(debugFont);
        healthBar.scoreText.setCharacterSize(12U);
        healthBar.scoreText.setString("HP: " + std::to_string(lives) + "/3");
        healthBar.scoreText.setPosition(sf::Vector2f{xPos + 15.f, barY + barHeight + 3.f});
        healthBar.scoreText.setFillColor(sf::Color(140, 120, 160));

        playerHealthBars.push_back(healthBar);
        index++;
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

void GuiApp::sendDisconnect()
{
    if (hubPlayerId >= 0 && hubPort != 0) {
        sf::Packet packet;
        packet << static_cast<sf::Uint8>(0x06); // HubMessageType::Disconnect
        packet << static_cast<sf::Int32>(hubPlayerId);
        auto status = socket.send(packet, serverIp, hubPort);
        if (status != sf::Socket::Done) {
            std::cerr << "[GuiApp] Failed to send DISCONNECT to hub for hubPlayerId=" << hubPlayerId << std::endl;
        } else {
            std::cout << "[GuiApp] Sent DISCONNECT to hub for hubPlayerId=" << hubPlayerId << std::endl;
        }
    }

    if (playerId >= 0) {
        const uint8_t msg = static_cast<uint8_t>(MessageType::DISCONNECT);
        auto status = socket.send(&msg, sizeof(msg), serverIp, serverPort);
        if (status != sf::Socket::Done) {
            std::cerr << "[GuiApp] Failed to send DISCONNECT to game server for playerId=" << playerId << std::endl;
        } else {
            std::cout << "[GuiApp] Sent DISCONNECT to game server for playerId=" << playerId << std::endl;
        }
    }
}

void GuiApp::startMatchmaking(const std::string& playerName)
{
    // Called after the client-side menu reports the player is ready.
    // Preserve the chosen name so restart uses the same name
    savedPlayerName = playerName;
    sendHello(playerName);
}