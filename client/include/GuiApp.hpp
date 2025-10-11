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
    #include <cmath>
    #include <unordered_map>
    #include <chrono>
    #include <string>
    #include <iostream>
    #include <cstring>
    #include "../include/Error.hpp"
    #include "../include/Window.hpp"
    #include "../include/AudioManager.hpp"
    #include "../include/InputManager.hpp"
    #include "../include/Network.hpp"
    #include "../include/SpriteAnimation.hpp"
    #include "../include/SnapshotStruct.hpp"
   

class GuiApp {
public:
    GuiApp(unsigned int width, unsigned int height, const std::string& title, unsigned short port);
    void run();

private:
    Window window;
    AudioManager audio;
    InputManager input;
    sf::Texture mapTexture;
    sf::Sprite mapSprite;
    sf::Vector2f mapPos;
    float mapSpeed = 25.f;
    bool running;
    sf::UdpSocket socket;
    sf::IpAddress serverIp;
    unsigned short serverPort;
    SpriteAnimation tentacleAnim;
    GameSnapshot currentSnapshot;
    void injectFakeSnapshot();
    bool simulateSnapshots = true;
    void updateFakeSimulation(float dt);
    bool prevKeySpace = false;
    bool showPlayers = true;
    bool showEnemies = true;
    bool showProjectiles = true;
    bool showPowerups = false;
    bool prevKey1 = false, prevKey2 = false, prevKey3 = false, prevKey4 = false;
};

#endif
