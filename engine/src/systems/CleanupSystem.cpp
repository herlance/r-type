/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** CleanupSystem.cpp
*/

#include "../../include/systems/CleanupSystem.hpp"
#include <algorithm>

void CleanupSystem::update(float, std::vector<Entity*>& entities)
{
    // Supprimer les entités marquées pour suppression (projectiles, ennemis morts, etc.).
    entities.erase(std::remove_if(entities.begin(), entities.end(), [](Entity* entity) {
        if (!entity)
            return false;

        if (entity->isMarkedForRemoval())
            return true;

        if (auto health = entity->getComponent<HealthComponent>(); health && health->health <= 0)
            return true;

        if (auto pos = entity->getComponent<PositionComponent>()) {
            if (pos->x < -200.f || pos->x > 3000.f || pos->y < -200.f || pos->y > 3000.f)
                return true;
        }

        if (auto flag = entity->getComponent<TagComponent>(); flag && flag->tag == "destroy_on_collision")
            return entity->getComponent<CollisionComponent>() && entity->getComponent<CollisionComponent>()->isColliding;

        return false;
    }), entities.end());
}
