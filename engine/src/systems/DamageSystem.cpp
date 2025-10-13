/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** DamageSystem.cpp
*/

#include "../../include/systems/DamageSystem.hpp"
#include "../../include/components/DamageComponent.hpp"
#include "../../include/components/TagComponent.hpp"
#include "../../include/components/HealthComponent.hpp"

void DamageSystem::update(float /*deltaTime*/, Registry& registry) {
    // L'essentiel est géré par CollisionSystem. Ce système peut rester léger ou être supprimé.
    // Ici, on ne fait rien pour éviter des doubles applications de dégâts non ciblées.
    (void)registry;
}
