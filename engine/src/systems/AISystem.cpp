/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** AISystem.cpp
*/



#include "../../include/systems/AISystem.hpp"

void AISystem::update(float /*deltaTime*/, std::vector<Entity*>& entities) {
    for (auto& entity : entities) {
        auto ai = entity->getComponent<AIComponent>();
        auto vel = entity->getComponent<VelocityComponent>();
        if (ai && vel) {
            if (ai->behavior == "patrol") {
                vel->vx = -50.0f;
            }
        }
    }
}
