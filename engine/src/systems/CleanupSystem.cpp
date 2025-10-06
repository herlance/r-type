/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** CleanupSystem.cpp
*/

#include "../../include/systems/CleanupSystem.hpp"

void CleanupSystem::update(float deltaTime, std::vector<Entity*>& entities) {
    for (auto& entity : entities) {
        auto pos = entity->getComponent<PositionComponent>();
        if (pos && (pos->x < -100 || pos->x > 2000)) {
            // Remove entity
        }
    }
}
