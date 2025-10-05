/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** InputManager.hpp
*/

#ifndef INPUTMANAGER_HPP
    #define INPUTMANAGER_HPP
    #include <SFML/Window.hpp>
    #include <SFML/Graphics.hpp>
    #include <vector>
    #include <cstdint>

enum class InputType  {
    LEFT  = 0x03,  // Move player left
    RIGHT = 0x04,  // Move player right
    SHOOT = 0x05,  // Fire bullet
    UP    = 0x06,  // Move player up
    DOWN  = 0x07   // Move player down
};

class InputManager {
public:
    std::vector<InputType> poll();
};

#endif

