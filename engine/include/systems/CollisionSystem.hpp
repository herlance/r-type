/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** CollisionSystem.hpp
*/

#pragma once
#include "../engine/System.hpp"
#include "../engine/Registry.hpp"
#include "../components/PositionComponent.hpp"
#include "../components/CollisionComponent.hpp"
#include "../components/TagComponent.hpp"
#include "../components/DamageComponent.hpp"
#include "../components/HealthComponent.hpp"


class CollisionSystem : public System {
public:
    void update(float deltaTime, Registry& registry) override;
};
