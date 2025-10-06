/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** WeaponSystem.cpp
*/

#include "../../include/systems/WeaponSystem.hpp"

void WeaponSystem::update(float deltaTime, std::vector<Entity*>& entities) {
    for (auto& entity : entities) {
        auto weapon = entity->getComponent<WeaponComponent>();
        if (weapon) {
            weapon->cooldown -= deltaTime;
            if (weapon->cooldown <= 0.0f) {
                // Fire missile
                weapon->cooldown = 1.0f / weapon->fireRate;
            }
        }
    }
}
