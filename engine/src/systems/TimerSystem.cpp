/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** TimerSystem.cpp
*/

#include "../../include/systems/TimerSystem.hpp"
#include "../../include/components/TimerComponent.hpp"

void TimerSystem::update(float deltaTime, Registry& registry) {
    for (Entity entity : registry.getAliveEntities()) {
        auto timer = registry.getComponent<TimerComponent>(entity);
        if (timer) {
            timer->elapsed += deltaTime;
            if (timer->elapsed >= timer->duration) {
                // Timer expired
            }
        }
    }
}
