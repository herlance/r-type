/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** HealthSystem.cpp
*/

#include "../../include/systems/HealthSystem.hpp"

void HealthSystem::update(float /*deltaTime*/, std::vector<Entity*>& entities) {
    for (auto& entity : entities) {
        auto health = entity->getComponent<HealthComponent>();
        if (health && health->health <= 0) {
            // Entity should be removed
        }
    }
}
