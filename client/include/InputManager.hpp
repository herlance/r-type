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
    #include <vector>

enum class InputType {
    LEFT = 0x03,
    RIGHT = 0x04,
    SHOOT = 0x05,
    UP = 0x06,
    DOWN = 0x07,
};

class InputManager {
    public:
        std::vector <InputType> poll();
};

#endif

