/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** PhysicsSystem.cpp
*/

#include "../../include/systems/PhysicsSystem.hpp"
#include "../../include/components/PositionComponent.hpp"
#include "../../include/components/VelocityComponent.hpp"

void PhysicsSystem::update(float dt, Registry& registry) {
    for (Entity entity : registry.getAliveEntities()) {
        auto pos = registry.getComponent<PositionComponent>(entity);
        auto vel = registry.getComponent<VelocityComponent>(entity);
        if (pos && vel) {
            float newX = pos->getX() + vel->getVx() * dt;
            float newY = pos->getY() + vel->getVy() * dt;
            pos->setX(newX);
            pos->setY(newY);
        }
    }
}