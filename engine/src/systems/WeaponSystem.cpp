/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** WeaponSystem.cpp
*/

#include "../../include/systems/WeaponSystem.hpp"
#include "../../include/components/WeaponComponent.hpp"
#include "../../include/components/PositionComponent.hpp"
#include "../../include/components/TagComponent.hpp"
#include <iostream>

// Weapon System Constants
namespace {
    constexpr int PROJECTILE_ID_PLAYER = 0;
    constexpr int PROJECTILE_ID_ENEMY = 1;
    constexpr float MIN_FIRE_RATE = 0.1f;  // Minimum time between shots
}

void WeaponSystem::update(float deltaTime, Registry& registry) {
    Registry::MissileFactory factory = registry.getMissileFactory();
    Registry::EnemyMissileFactory enemyFactory = registry.getEnemyMissileFactory();
    auto entities = registry.getAliveEntities();

    // Debug: Check if factories are configured
    static bool factoriesChecked = false;
    if (!factoriesChecked) {
        std::cout << "[WeaponSystem] Player factory: " << (factory ? "configured" : "NULL") << std::endl;
        std::cout << "[WeaponSystem] Enemy factory: " << (enemyFactory ? "configured" : "NULL") << std::endl;
        factoriesChecked = true;
    }

    for (Entity entity : entities) {
        auto weapon = registry.getComponent<WeaponComponent>(entity);
        if (!weapon)
            continue;

        weapon->cooldown -= deltaTime;
        if (weapon->cooldown < 0.0f)
            weapon->cooldown = 0.0f;

        if (weapon->trigger) {
            std::cout << "[WeaponSystem] Entity " << static_cast<int>(entity) << " trigger=true, cooldown=" << weapon->cooldown << std::endl;
        }

        if (!weapon->trigger || weapon->cooldown > 0.0f)
            continue;

        auto position = registry.getComponent<PositionComponent>(entity);
        if (!position)
            continue;

        // Check if this is an enemy or player to use the correct missile factory
        auto tag = registry.getComponent<TagComponent>(entity);
        bool isEnemy = (tag && tag->tag == "Enemy");

        if (isEnemy && enemyFactory) {
            std::cout << "[WeaponSystem] Enemy firing missile for entity " << static_cast<int>(entity) << std::endl;
            enemyFactory(position->getX() + weapon->spawnOffsetX,
                        position->getY() + weapon->spawnOffsetY,
                        weapon->projectileSpeed,
                        0.0f,
                        PROJECTILE_ID_ENEMY);
        } else if (!isEnemy && factory) {
            std::cout << "[WeaponSystem] Player firing missile for entity " << static_cast<int>(entity) << std::endl;
            factory(position->getX() + weapon->spawnOffsetX,
                    position->getY() + weapon->spawnOffsetY,
                    weapon->projectileSpeed,
                    0.0f,
                    PROJECTILE_ID_PLAYER);
        } else {
            std::cout << "[WeaponSystem] Warning: No appropriate missile factory available! isEnemy=" << isEnemy 
                      << ", enemyFactory=" << (enemyFactory ? "OK" : "NULL") 
                      << ", factory=" << (factory ? "OK" : "NULL") << std::endl;
        }

        weapon->cooldown = weapon->fireRate > 0.0f ? 1.0f / weapon->fireRate : 0.0f;
        weapon->trigger = false;
        std::cout << "[WeaponSystem] Cooldown reset to " << weapon->cooldown << " (fireRate=" << weapon->fireRate << ")" << std::endl;
    }
}
