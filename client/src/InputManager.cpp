/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** InputManager.cpp
*/

#include "../include/InputManager.hpp"

std::vector<InputType> InputManager::poll()
{
    std::vector<InputType> inputs;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
        inputs.push_back(InputType::LEFT);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
        inputs.push_back(InputType::RIGHT);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
        inputs.push_back(InputType::UP);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
        inputs.push_back(InputType::DOWN);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) {
        inputs.push_back(InputType::SHOOT);
    }
    return inputs;
}

