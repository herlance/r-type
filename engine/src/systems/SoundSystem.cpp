/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** SoundSystem.cpp
*/

#include "../../include/systems/SoundSystem.hpp"
#include "../../include/components/SoundComponent.hpp"

void SoundSystem::update(float /*deltaTime*/, Registry& registry) {
    for (Entity entity : registry.getAliveEntities()) {
        auto sound = registry.getComponent<SoundComponent>(entity);
        if (sound) {
            // Play sound
        }
    }
}
