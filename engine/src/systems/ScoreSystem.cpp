/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** ScoreSystem.cpp
*/

#include "../../include/systems/ScoreSystem.hpp"
#include "../../include/components/ScoreComponent.hpp"

void ScoreSystem::update(float /*deltaTime*/, Registry& registry) {
    for (Entity entity : registry.getAliveEntities()) {
        auto score = registry.getComponent<ScoreComponent>(entity);
        if (score) {
            // Update score
        }
    }
}
