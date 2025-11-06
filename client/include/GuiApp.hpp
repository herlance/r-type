/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** GuiApp.hpp
*/

#ifndef GUIAPP_HPP
    #define GUIAPP_HPP
    #pragma once
    
    #ifdef _WIN32
        #ifndef WIN32_LEAN_AND_MEAN
            #define WIN32_LEAN_AND_MEAN
        #endif
        #ifndef NOMINMAX
            #define NOMINMAX
        #endif
        // Prevent legacy winsock.h inclusion before winsock2.h
        #ifndef _WINSOCKAPI_
            #define _WINSOCKAPI_
        #endif
    #endif
    #include <SFML/Graphics.hpp>
    #include <SFML/Window.hpp>
    #include <SFML/System.hpp>
    #include <SFML/Network.hpp>
    #include <SFML/Audio.hpp>
    #include <SFML/OpenGL.hpp>
    #include <SFML/Main.hpp>
    #include <optional>
    #include <cmath>
    #include <unordered_map>
    #include <vector>
    #include <chrono>
    #include <string>
    #include <iostream>
    #include <cstring>
    #include "../include/Error.hpp"
    #include "../include/Window.hpp"
        // #include "../include/AudioManager.hpp"
        #include "EndGameScreen.hpp"
    #include "../include/InputManager.hpp"
    #include "../include/Network.hpp"
    #include "../include/SnapshotStruct.hpp"
    #include "../include/ChatUI.hpp"
    #include "Menu.hpp"
    #include "VoiceChat.hpp"
    #include <memory>
   

class GuiApp {
public:
    GuiApp(unsigned int width, unsigned int height, const std::string& title, const std::string& serverIp, unsigned short gamePort, unsigned short hubPort);
    ~GuiApp();
    void run();
    // Start matchmaking / hub registration with the given player name (call after menu selection)
    void startMatchmaking(const std::string& playerName);

private:
    void updateScoreAndLivesDisplay();
    void renderVictoryScreen();
    void sendHello(const std::string& playerName);
    void sendDisconnect();
    Window window;
    // AudioManager audio;  // Audio disabled
    InputManager input;
    sf::Texture mapTexture;
    std::optional<sf::Sprite> mapSprite;
    // Textures pour les entités
    sf::Texture playerTexture;
    sf::Texture enemyTexture;
    sf::Texture missileTexture;
    sf::Texture enemyMissileTexture;  // Texture pour les missiles ennemis
    sf::Vector2f mapPos;
    float mapSpeed = 25.f;
    bool running;
    sf::UdpSocket socket;
    sf::IpAddress serverIp;
    unsigned short serverPort;
    unsigned short hubPort;
    GameSnapshot currentSnapshot;
    sf::Font debugFont;
    sf::Font playerNameFont;  // Police pour les noms de joueurs
    std::optional<sf::Text> debugText;
    std::optional<sf::Text> statsTitle;
    std::vector<sf::Text> playerStatTexts;
    
    // Health bars for players
    struct HealthBar {
        // Barre de vie
        sf::RectangleShape healthBackground;     // Fond de la barre de vie
        sf::RectangleShape healthForeground;     // Barre de vie colorée
        sf::CircleShape healthBackgroundLeft;    // Coin arrondi gauche (fond)
        sf::CircleShape healthBackgroundRight;   // Coin arrondi droit (fond)
        sf::CircleShape healthForegroundLeft;    // Coin arrondi gauche (rempli)
        sf::CircleShape healthForegroundRight;   // Coin arrondi droit (rempli)
        sf::CircleShape healthCircle;            // Cercle indicateur de vie (style DAYS/FELLER)
        sf::Text livesText;                      // Nombre de vies dans le cercle
        
        // Textes
        sf::Text nameText;                       // Nom du joueur
        sf::Text scoreText;                      // Score du joueur
        
        int playerId;                            // ID du joueur
    };
    std::vector<HealthBar> playerHealthBars;
    
    // Interface de fin de niveau
    bool showingVictoryScreen;
    float victoryAnimationTime;
    std::optional<sf::Text> victoryTitle;
    std::optional<sf::Text> victorySubtitle;
    std::optional<sf::Text> nextLevelText;
    sf::RectangleShape victoryOverlay;
    
    // Hub connection state
    int playerId = -1;
    bool heartbeatStarted = false;
    std::chrono::steady_clock::time_point lastHeartbeat;
    // Player name used for matchmaking / restart
    std::string savedPlayerName;

    // End game modal helper and current score
    EndGameScreen endGameScreen;
    int currentScore = 0;
    bool endGameActive = false;
    // In-client menu for Restart -> return to menu flow
    [[maybe_unused]] Menu menu;
    bool showingMenu = false;
    // Preserve the previous playerId when entering the menu so we can notify the hub on restart
    int lastPlayerIdBeforeMenu = -1;
    // When doing a local restart, optionally hide other players for a short time
    bool hideOtherPlayers = false;
    int hideOtherPlayersFrames = 0; // number of frames to keep others hidden
    // When hiding others we may still want to highlight a specific player id for display
    int displayPlayerId = -1;
    static constexpr int INITIAL_LIVES = 3;
    // (debug toggles removed - not used in current build)
    
    // Chat UI
    rtype::ChatUI chatUI;
    bool chatToggleKeyPressed = false;  // Pour éviter les toggles multiples
    // Voice chat (PTT)
    std::unique_ptr<VoiceChat> voiceChat;
    bool pttPressed = false;
};

#endif
