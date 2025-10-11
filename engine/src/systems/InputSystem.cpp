/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** InputSystem.cpp
*/

#include "../../include/systems/InputSystem.hpp"
#include "../../include/components/VelocityComponent.hpp"
#include <iostream>

void InputSystem::update(float, Registry& registry) {
    for (Entity entity : registry.getAliveEntities()) {
        auto vel = registry.getComponent<VelocityComponent>(entity);
        if (vel) {
            vel->vx = 1.0f;
            vel->vy = 0.0f;
        }
    }
}