/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** window.hpp
*/

#ifndef WINDOW_HPP
    #define WINDOW_HPP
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
    #include <SFML/Audio.hpp>
    #include <SFML/OpenGL.hpp>
    #include <SFML/Main.hpp>
    #include <cmath>
    #include <unordered_map>
    #include <chrono>
    #include <string>
    #include <iostream>
    #include <cstring>

class Window {
public:
    Window(unsigned int width, unsigned int height, const std::string& title);
    ~Window();

    bool isOpen() const;
    void pollEvents();          // Récupère les événements clavier/souris
    void clear();               // Efface l'écran
    void display();             // Affiche ce qui a été dessiné
    sf::RenderWindow& Handle(); // Accès direct à la fenêtre SFML

private:
    sf::RenderWindow window;
};

#endif

