/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** DamageSystem.cpp
*/

#include "../../include/systems/DamageSystem.hpp"

void DamageSystem::update(float /*deltaTime*/, std::vector<Entity*>& entities) {
    for (auto& entity : entities) {
        auto dmg = entity->getComponent<DamageComponent>();
        auto tag = entity->getComponent<TagComponent>();
        if (dmg && tag && tag->tag == "missile") {
            for (auto& target : entities) {
                auto health = target->getComponent<HealthComponent>();
                auto targetTag = target->getComponent<TagComponent>();
                if (health && targetTag && targetTag->tag == "enemy") {
                    // Apply damage
                    health->health -= dmg->damage;
                }
            }
        }
    }
}
