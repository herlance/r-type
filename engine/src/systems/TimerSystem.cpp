/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** TimerSystem.cpp
*/

#include "../../include/systems/TimerSystem.hpp"

void TimerSystem::update(float deltaTime, std::vector<Entity*>& entities) {
    for (auto& entity : entities) {
        auto timer = entity->getComponent<TimerComponent>();
        if (timer) {
            timer->elapsed += deltaTime;
            if (timer->elapsed >= timer->duration) {
                // Timer expired
            }
        }
    }
}
