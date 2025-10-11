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
    // #include "../include/SpriteAnimation.hpp" // retiré (plus d'usage)
    #include <memory>
    #include <unordered_map>

// Forward declaration de la classe Engine (moteur ECS global)
class Engine;
   

class GuiApp {
public:
    GuiApp(unsigned int width, unsigned int height, const std::string& title, unsigned short port);
    ~GuiApp();
    void run();
    // API demandée: choisir l'animation par index (1=vaisseau, 2=...)
    void setEcsAnimation(int index);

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
    // SpriteAnimation tentacleAnim; // retiré

    // --- ECS de démonstration côté client ---
    std::unique_ptr<Engine> _engine; // moteur ECS
    bool _ecsInitialized {false};
    std::shared_ptr<class Entity> _demoEntity; // entité animée côté client

    // Ressources graphiques (cache de textures par chemin)
    std::unordered_map<std::string, sf::Texture> _textures;
    struct DrawItem { sf::Sprite sprite; std::string path; }; // sprite réutilisable
    std::vector<DrawItem> _drawList; // rempli à chaque frame depuis l'ECS

    // Initialisation et rendu ECS côté client
    void setupClientEcs();
    void buildDrawListFromEcs();
};

#endif
