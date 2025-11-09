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
    // Provide both the enemy entity and the attacker entity so listeners (server) can
    // correctly attribute kills to the shooter.
    using EnemyKilledCallback = std::function<void(Entity enemy, Entity attacker)>;
    using PlayerHitCallback = std::function<void(Entity player)>;
    
    void update(float deltaTime, Registry& registry) override;
    void setEnemyKilledCallback(EnemyKilledCallback callback) { _onEnemyKilled = callback; }
    void setPlayerHitCallback(PlayerHitCallback callback) { _onPlayerHit = callback; }

private:
    EnemyKilledCallback _onEnemyKilled;
    PlayerHitCallback _onPlayerHit;
    void applyDamageWithCallback(Registry& registry, Entity attacker, Entity target);
};
