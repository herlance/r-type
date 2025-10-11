/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** MovementSystem.cpp
*/

#include "../../include/systems/MovementSystem.hpp"
#include "../../include/engine/Registry.hpp"
#include "../../include/components/PositionComponent.hpp"
#include "../../include/components/VelocityComponent.hpp"

void MovementSystem::update(float deltaTime, Registry& registry) {
    // Itérer sur toutes les entités vivantes
    for (Entity entity : registry.getAliveEntities()) {
        // Récupérer les composants nécessaires
        auto pos = registry.getComponent<PositionComponent>(entity);
        auto vel = registry.getComponent<VelocityComponent>(entity);
        
        // Si l'entité a les deux composants
        if (pos && vel) {
            // Mettre à jour la position
            float newX = pos->getX() + vel->getVX() * deltaTime;
            float newY = pos->getY() + vel->getVY() * deltaTime;
            
            pos->setX(newX);
            pos->setY(newY);
        }
    }
}