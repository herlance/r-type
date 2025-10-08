/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** ScoreSystem.cpp
*/

#include "../../include/systems/ScoreSystem.hpp"

void ScoreSystem::update(float /*deltaTime*/, std::vector<Entity*>& entities) {
    for (auto& entity : entities) {
        auto score = entity->getComponent<ScoreComponent>();
        if (score) {
            // Update score
        }
    }
}
