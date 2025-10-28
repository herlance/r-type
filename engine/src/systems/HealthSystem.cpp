/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** HealthSystem.cpp
*/

#include "../../include/systems/HealthSystem.hpp"
#include "../../include/components/HealthComponent.hpp"
#include "../../include/components/TagComponent.hpp"
#include <iostream>

// Forward declaration pour GameState
class GameState;

void HealthSystem::update(float /*deltaTime*/, Registry& registry) {
    for (Entity entity : registry.getAliveEntities()) {
        auto health = registry.getComponent<HealthComponent>(entity);
        if (health && health->health <= 0) {
            auto tag = registry.getComponent<TagComponent>(entity);
            std::string tagStr = tag ? tag->tag : "none";
            
            // Ne pas tuer les joueurs - les respawn avec pleine santé
            if (tagStr == "Player") {
                std::cout << "[HealthSystem] Player died, respawning with full health (entity=" << static_cast<int>(entity) << ")" << std::endl;
                health->health = health->maxHealth;  // Respawn avec pleine santé
                // TODO: Ajouter invincibilité temporaire ici si nécessaire
                
                // Notifier le GameState que le joueur a perdu une vie (via callback)
                if (_onPlayerDeath) {
                    _onPlayerDeath(entity);
                }
            } else {
                std::cout << "[HealthSystem] Killing entity " << static_cast<int>(entity) 
                          << " (tag=" << tagStr << ", health=" << health->health << ")" << std::endl;
                registry.killEntity(entity);
            }
        }
    }
}
