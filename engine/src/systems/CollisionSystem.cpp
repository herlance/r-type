/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** CollisionSystem.cpp
*/

#include "../../include/systems/CollisionSystem.hpp"

void CollisionSystem::update(float deltaTime, std::vector<Entity*>& entities) {
    for (auto& entity : entities) {
        auto pos = entity->getComponent<PositionComponent>();
        auto col = entity->getComponent<CollisionComponent>();
        if (pos && col) {
            // Example: check collision with other entities
            for (auto& other : entities) {
                if (entity == other) continue;
                auto otherPos = other->getComponent<PositionComponent>();
                auto otherCol = other->getComponent<CollisionComponent>();
                if (otherPos && otherCol) {
                    bool overlapX = std::abs(pos->x - otherPos->x) < (col->width + otherCol->width) / 2;
                    bool overlapY = std::abs(pos->y - otherPos->y) < (col->height + otherCol->height) / 2;
                    if (overlapX && overlapY) {
                        // Collision detected
                    }
                }
            }
        }
    }
}
