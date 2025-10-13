/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** AISystem.cpp
*/



#include "../../include/systems/AISystem.hpp"
#include "../../include/components/AIComponent.hpp"
#include "../../include/components/VelocityComponent.hpp"

void AISystem::update(float /*deltaTime*/, Registry& registry) {
    for (Entity entity : registry.getAliveEntities()) {
        auto ai = registry.getComponent<AIComponent>(entity);
        auto vel = registry.getComponent<VelocityComponent>(entity);
        if (!ai || !vel)
            continue;
        // Pas de comportement par défaut agressif; laisser Movement/Physics utiliser la vélocité courante.
        // Exemple optionnel:
        // if (ai->behavior == "patrol" && vel->getVx() == 0.f) {
        //     vel->setVx(-50.0f);
        // }
    }
}
