/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** HealthSystem.cpp
*/

#include "../../include/systems/HealthSystem.hpp"
#include "../../include/components/HealthComponent.hpp"

void HealthSystem::update(float /*deltaTime*/, Registry& registry) {
    for (Entity entity : registry.getAliveEntities()) {
        auto health = registry.getComponent<HealthComponent>(entity);
        if (health && health->health <= 0) {
            registry.killEntity(entity);
        }
    }
}
