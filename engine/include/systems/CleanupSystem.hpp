/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** CleanupSystem.hpp
*/

#pragma once
// Système chargé de purger les entités devenues invalides (hors champ, points de vie à zéro, projectiles). 
#include "../engine/System.hpp"
#include "../engine/Registry.hpp"
#include "../components/PositionComponent.hpp"
#include "../components/TagComponent.hpp"
#include "../components/HealthComponent.hpp"
#include "../components/CollisionComponent.hpp"


class CleanupSystem : public System {
public:
    void update(float deltaTime, Registry& registry) override;
};
