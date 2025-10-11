/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** NetworkSystem.cpp
*/

#include "../../include/systems/NetworkSystem.hpp"
#include "../../include/components/NetworkComponent.hpp"

void NetworkSystem::update(float /*deltaTime*/, Registry& registry) {
    for (Entity entity : registry.getAliveEntities()) {
        auto net = registry.getComponent<NetworkComponent>(entity);
        if (net) {
            // Sync entity state over network
        }
    }
}
