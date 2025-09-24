/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** PhysicsSystem.hpp
*/

#pragma once
#include "../engine/System.hpp"
#include "../components/PositionComponent.hpp"
#include "../components/VelocityComponent.hpp"

class PhysicsSystem : public System {
public:
    void update(float deltaTime, std::vector<Entity*>& entities) override;
};