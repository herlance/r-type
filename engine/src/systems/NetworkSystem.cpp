/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** NetworkSystem.cpp
*/

#include "../../include/systems/NetworkSystem.hpp"

void NetworkSystem::update(float /*deltaTime*/, std::vector<Entity*>& entities) {
    for (auto& entity : entities) {
        auto net = entity->getComponent<NetworkComponent>();
        if (net) {
            // Sync entity state over network
        }
    }
}
