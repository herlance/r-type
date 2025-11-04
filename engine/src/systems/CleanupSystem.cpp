/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** CleanupSystem.cpp
*/

#include "../../include/systems/CleanupSystem.hpp"
#include "../../include/components/TagComponent.hpp"
#include "../../include/components/HealthComponent.hpp"
#include "../../include/components/PositionComponent.hpp"
#include "../../include/components/CollisionComponent.hpp"
#include <iostream>

void CleanupSystem::update(float /*deltaTime*/, Registry& registry)
{
    // Itérer sur toutes les entités vivantes et demander au Registry de supprimer
    // celles qui doivent l'être (hors champ, pv <= 0, marquées, collisions, etc.).
    for (Entity entity : registry.getAliveEntities()) {
        // Vérifier les conditions de suppression
        // 1) Entité marquée explicitement
        if (registry.hasComponent<TagComponent>(entity)) {
            // noop: keep tag checks below
        }

        // If the entity was marked for removal elsewhere (legacy API allowed marking on pointer)
        // Some code still uses markForRemoval on server side; try to detect via Health/Tag/Collision.

        bool shouldRemove = false;

        // Health <= 0
        if (auto health = registry.getComponent<HealthComponent>(entity); health && health->health <= 0) {
            shouldRemove = true;
        }

        // Out of bounds (plus agressif pour projectiles)
        if (!shouldRemove) {
            if (auto pos = registry.getComponent<PositionComponent>(entity)) {
                if (auto tag = registry.getComponent<TagComponent>(entity)) {
                    if (tag->tag == "player_projectile" || tag->tag == "missile" || tag->tag == "enemy_projectile") {
                        // Projectiles: allow them to travel across the full screen width (2560) + margin
                        if (pos->getX() < -100.f || pos->getX() > 2700.f || pos->getY() < -100.f || pos->getY() > 1700.f)
                            shouldRemove = true;
                    }
                } else {
                    // Autres entités: fenêtre généreuse
                    if (pos->getX() < -200.f || pos->getX() > 3000.f || pos->getY() < -200.f || pos->getY() > 3000.f)
                        shouldRemove = true;
                }
            }
        }

        // Destroy on collision tag
        if (!shouldRemove) {
            if (auto tag = registry.getComponent<TagComponent>(entity); tag && tag->tag == "destroy_on_collision") {
                if (auto col = registry.getComponent<CollisionComponent>(entity); col && col->isColliding)
                    shouldRemove = true;
            }
        }

        // If decided, ask registry to kill the entity
        if (shouldRemove) {
            auto tag = registry.getComponent<TagComponent>(entity);
            std::cout << "[CleanupSystem] Killing entity " << static_cast<int>(entity) 
                      << " (tag=" << (tag ? tag->tag : "none") << ")" << std::endl;
            registry.killEntity(entity);
        }
    }
}
