/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** InputManager.hpp
*/

#ifndef INPUTMANAGER_HPP
    #define INPUTMANAGER_HPP
    #pragma once
    #include <SFML/Window.hpp>
    #include <cstdint>

struct PlayerInput {
    bool up, down, left, right, shoot;
    uint32_t tick; // pour synchronisation réseau
};

class InputManager {
public:
    PlayerInput poll();   // Lire les touches actuelles et retourner une struct
    void handleEvent(const sf::Event& event); // gestion événements (ex: menu, pause)
};

#endif
