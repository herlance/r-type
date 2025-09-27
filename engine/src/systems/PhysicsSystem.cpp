/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** PhysicsSystem.cpp
*/

#include "../../include/systems/PhysicsSystem.hpp"

void PhysicsSystem::update(float dt, std::vector<Entity*>& entities) {
    for (auto& entity : entities) {
        auto pos = entity->getComponent<PositionComponent>();
        auto vel = entity->getComponent<VelocityComponent>();
        if (pos && vel) {
            pos->x += vel->vx * dt;
            pos->y += vel->vy * dt;
        }
    }
}