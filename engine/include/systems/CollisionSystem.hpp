/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** CollisionSystem.hpp
*/

#pragma once
#include "../engine/System.hpp"
#include "../engine/Registry.hpp"
#include <functional>

class CollisionSystem : public System {
public:
    using EnemyKilledCallback = std::function<void(Entity enemy)>;
    
    void update(float deltaTime, Registry& registry) override;
    void setEnemyKilledCallback(EnemyKilledCallback callback) { _onEnemyKilled = callback; }

private:
    EnemyKilledCallback _onEnemyKilled;
    void applyDamageWithCallback(Registry& registry, Entity attacker, Entity target);
};
