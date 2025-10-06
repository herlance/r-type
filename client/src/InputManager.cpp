/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** InputManager.cpp
*/

#include "../include/InputManager.hpp"

std::vector<InputType> InputManager::poll()
{
    std::vector<InputType> inputs;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Q)) {
        inputs.push_back(InputType::LEFT);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
        inputs.push_back(InputType::RIGHT);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Z)) {
        inputs.push_back(InputType::UP);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
        inputs.push_back(InputType::DOWN);
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) {
        inputs.push_back(InputType::SHOOT);
    }
    return inputs;
}
/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** InputManager.hpp
*/

#include "../include/InputManager.hpp"

std::vector<InputType> InputManager::poll() {
    std::vector<InputType> inputs;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Q))
        inputs.push_back(InputType::LEFT);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        inputs.push_back(InputType::RIGHT);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Z))
        inputs.push_back(InputType::UP);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
        inputs.push_back(InputType::DOWN);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
        inputs.push_back(InputType::SHOOT);

    return inputs;
}
