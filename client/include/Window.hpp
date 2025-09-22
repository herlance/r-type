/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** window.hpp
*/

#ifndef WINDOW_HPP
    #define WINDOW_HPP
    #pragma once
    #include <SFML/Graphics.hpp>
    #include <SFML/Window.hpp>
    #include <SFML/System.hpp>
    #include <SFML/Audio.hpp>
    #include <SFML/Network.hpp>
    #include <SFML/OpenGL.hpp>
    #include <SFML/Main.hpp>
    #include <arpa/inet.h>
    #include <cmath>
    #include <sys/socket.h>
    #include <netinet/in.h>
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
    void clear();               // Efface l’écran
    void display();             // Affiche ce qui a été dessiné
    sf::RenderWindow& Handle(); // Accès direct à la fenêtre SFML

private:
    sf::RenderWindow window;
};


#endif

