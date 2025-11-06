/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** AISystem.cpp
*/

#include "../../include/systems/AISystem.hpp"
#include "../../include/components/AIComponent.hpp"
#include "../../include/components/VelocityComponent.hpp"
#include "../../include/components/PositionComponent.hpp"
#include "../../include/components/TagComponent.hpp"
#include <iostream>

void AISystem::update(float deltaTime, Registry& registry)
{
    auto enemyMissileFactory = registry.getEnemyMissileFactory();
    
    static bool loggedOnce = false;
    int enemyCount = 0;
    
    for (Entity entity : registry.getAliveEntities()) {
        auto ai = registry.getComponent<AIComponent>(entity);
        auto vel = registry.getComponent<VelocityComponent>(entity);
        auto pos = registry.getComponent<PositionComponent>(entity);
        auto tag = registry.getComponent<TagComponent>(entity);
        
        if (!ai || !vel || !pos || !tag)
            continue;
            
        if (tag->tag != "Enemy")
            continue;
        
        enemyCount++;
        
        if (!loggedOnce) {
            std::cout << "[AISystem] Processing enemy AI. Factory available: " 
                      << (enemyMissileFactory ? "YES" : "NO")
                      << ", canShoot: " << ai->canShoot
                      << ", cooldown: " << ai->shootCooldown
                      << ", interval: " << ai->shootInterval << std::endl;
            loggedOnce = true;
        }
        
        if (ai->shootCooldown > 0.0f) {
            ai->shootCooldown -= deltaTime;
        }
        
        if (ai->canShoot && ai->shootCooldown <= 0.0f && enemyMissileFactory) {
            float missileX = pos->getX() - 20.0f;
            float missileY = pos->getY();
            float missileSpeed = -200.0f;
            int missileDamage = 10;
            
            enemyMissileFactory(entity, missileX, missileY, missileSpeed, 0.0f, missileDamage);
            
            ai->shootCooldown = ai->shootInterval;
            
            std::cout << "[AISystem] Enemy " << static_cast<int>(entity) 
                      << " fired missile at (" << missileX << ", " << missileY << ")" << std::endl;
        }
    }

    if (enemyCount == 0 && loggedOnce) {
        loggedOnce = false;
    }
}
