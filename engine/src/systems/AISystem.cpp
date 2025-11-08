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

void AISystem::update(float deltaTime, Registry& registry) {
    // Obtenir la factory de missiles ENNEMIS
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
            
        // Vérifier que c'est un ennemi
        if (tag->tag != "Enemy")
            continue;
        
        enemyCount++;
        
        // Log de debug une fois pour confirmer que l'AISystem fonctionne
        if (!loggedOnce) {
            std::cout << "[AISystem] Processing enemy AI. Factory available: " 
                      << (enemyMissileFactory ? "YES" : "NO")
                      << ", canShoot: " << ai->canShoot
                      << ", cooldown: " << ai->shootCooldown
                      << ", interval: " << ai->shootInterval << std::endl;
            loggedOnce = true;
        }
        
        // Gérer le cooldown de tir
        if (ai->shootCooldown > 0.0f) {
            ai->shootCooldown -= deltaTime;
        }
        
        // Si le cooldown est écoulé et que l'ennemi peut tirer
        if (ai->canShoot && ai->shootCooldown <= 0.0f && enemyMissileFactory) {
            // Tirer un missile vers la gauche (direction du joueur)
            float missileX = pos->getX() - 20.0f;  // Décalage à gauche du sprite
            float missileY = pos->getY();
            float missileSpeed = -200.0f;  // Vitesse vers la gauche (réduite)
            int missileDamage = 10;
            
            // Créer le missile via la factory ENNEMIE
            // Registry::MissileFactory signature is: void(Entity owner, float, float, float, float, int)
            // Pass the owner entity as first parameter so the server can attribute projectiles
            enemyMissileFactory(entity, missileX, missileY, missileSpeed, 0.0f, missileDamage);
            
            // Réinitialiser le cooldown
            ai->shootCooldown = ai->shootInterval;
            
            std::cout << "[AISystem] Enemy " << static_cast<int>(entity) 
                      << " fired missile at (" << missileX << ", " << missileY << ")" << std::endl;
        }
    }
    
    // Reset le flag si plus d'ennemis
    if (enemyCount == 0 && loggedOnce) {
        loggedOnce = false;
    }
}
