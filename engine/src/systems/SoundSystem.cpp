/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** SoundSystem.cpp
*/

#include "../../include/systems/SoundSystem.hpp"

void SoundSystem::update(float /*deltaTime*/, std::vector<Entity*>& entities) {
    for (auto& entity : entities) {
        auto sound = entity->getComponent<SoundComponent>();
        if (sound) {
            // Play sound
        }
    }
}
