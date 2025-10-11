/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** DamageSystem.cpp
*/

#include "../../include/systems/DamageSystem.hpp"
#include "../../include/components/DamageComponent.hpp"
#include "../../include/components/TagComponent.hpp"
#include "../../include/components/HealthComponent.hpp"

void DamageSystem::update(float /*deltaTime*/, Registry& registry) {
    for (Entity entity : registry.getAliveEntities()) {
        auto dmg = registry.getComponent<DamageComponent>(entity);
        auto tag = registry.getComponent<TagComponent>(entity);
        if (dmg && tag && tag->tag == "missile") {
            for (Entity target : registry.getAliveEntities()) {
                auto health = registry.getComponent<HealthComponent>(target);
                auto targetTag = registry.getComponent<TagComponent>(target);
                if (health && targetTag && targetTag->tag == "enemy") {
                    // Apply damage
                    health->health -= dmg->damage;
                }
            }
        }
    }
}
