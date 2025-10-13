/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** WeaponSystem.cpp
*/

#include "../../include/systems/WeaponSystem.hpp"
#include "../../include/components/WeaponComponent.hpp"
#include "../../include/components/PositionComponent.hpp"

void WeaponSystem::update(float deltaTime, Registry& registry) {
    Registry::MissileFactory factory = registry.getMissileFactory();
    auto entities = registry.getAliveEntities();

    for (Entity entity : entities) {
        auto weapon = registry.getComponent<WeaponComponent>(entity);
        if (!weapon)
            continue;

        weapon->cooldown -= deltaTime;
        if (weapon->cooldown < 0.0f)
            weapon->cooldown = 0.0f;

        if (!weapon->trigger || weapon->cooldown > 0.0f)
            continue;

        auto position = registry.getComponent<PositionComponent>(entity);
        if (!position)
            continue;

        if (factory) {
            factory(position->getX() + weapon->spawnOffsetX,
                    position->getY() + weapon->spawnOffsetY,
                    weapon->projectileSpeed,
                    0.0f,
                    weapon->projectileDamage);
        }

        weapon->cooldown = weapon->fireRate > 0.0f ? 1.0f / weapon->fireRate : 0.0f;
        weapon->trigger = false;
    }
}
