/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** MovementSystem.hpp
*/

#pragma once
#include "../engine/System.hpp"

class MovementSystem : public System {
public:
    MovementSystem() = default;
    ~MovementSystem() override = default;
    
    void update(float deltaTime, Registry& registry) override;
};