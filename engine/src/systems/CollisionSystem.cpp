/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** CollisionSystem.cpp
*/

#include "../../include/systems/CollisionSystem.hpp"
#include "../../include/components/DamageComponent.hpp"
#include "../../include/components/TagComponent.hpp"
#include "../../include/components/HealthComponent.hpp"
#include "../../include/components/PositionComponent.hpp"
#include "../../include/components/CollisionComponent.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>

namespace {

bool isProjectile(const std::string& tag)
{
    return tag == "missile" || tag == "player_projectile" || tag == "enemy_projectile";
}   

} // namespace

void CollisionSystem::update(float /*deltaTime*/, Registry& registry)
{
    // Reset collision state
    for (Entity e : registry.getAliveEntities()) {
        if (auto col = registry.getComponent<CollisionComponent>(e)) {
            col->reset();
        }
    }

    const auto& entities = registry.getAliveEntities();
    const std::size_t count = entities.size();
    for (std::size_t i = 0; i < count; ++i) {
        Entity entity = entities[i];
        // If entity was killed during processing, skip
        auto pos = registry.getComponent<PositionComponent>(entity);
        auto col = registry.getComponent<CollisionComponent>(entity);
        if (!pos || !col)
            continue;

        for (std::size_t j = i + 1; j < count; ++j) {
            Entity other = entities[j];
            auto otherPos = registry.getComponent<PositionComponent>(other);
            auto otherCol = registry.getComponent<CollisionComponent>(other);
            if (!otherPos || !otherCol)
                continue;

            const bool overlapX = std::abs(pos->getX() - otherPos->getX()) <= (col->width + otherCol->width) * 0.5f;
            const bool overlapY = std::abs(pos->getY() - otherPos->getY()) <= (col->height + otherCol->height) * 0.5f;
            if (!overlapX || !overlapY)
                continue;

            col->isColliding = true;
            col->collidingWith.insert(static_cast<size_t>(entity));
            otherCol->isColliding = true;
            otherCol->collidingWith.insert(static_cast<size_t>(other));

            applyDamageWithCallback(registry, entity, other);
            applyDamageWithCallback(registry, other, entity);
        }
    }
}

void CollisionSystem::applyDamageWithCallback(Registry& registry, Entity attacker, Entity target)
{
    auto damage = registry.getComponent<DamageComponent>(attacker);
    auto attackerTag = registry.getComponent<TagComponent>(attacker);
    auto attackerHealth = registry.getComponent<HealthComponent>(attacker);
    auto targetHealth = registry.getComponent<HealthComponent>(target);
    auto targetTag = registry.getComponent<TagComponent>(target);

    if (!damage || !targetHealth)
        return;

    const std::string attackerLabel = attackerTag ? attackerTag->tag : std::string();
    const std::string targetLabel = targetTag ? targetTag->tag : std::string();

    if (!attackerLabel.empty() && attackerLabel == targetLabel)
        return;

    targetHealth->health = std::max(0, targetHealth->health - damage->damage);
    std::cout << "[CollisionSystem] Damage: " << attackerLabel << " -> " << targetLabel 
              << " (damage=" << damage->damage << ", remaining health=" << targetHealth->health << ")" << std::endl;

    if (isProjectile(attackerLabel)) {
        std::cout << "[CollisionSystem] Killing projectile entity " << static_cast<int>(attacker) 
                  << " (tag=" << attackerLabel << ")" << std::endl;
        registry.killEntity(attacker);
        if (targetLabel == "Enemy") {
            // Donner des points SEULEMENT si c'est un missile JOUEUR qui tue l'ennemi
            bool isPlayerProjectile = (attackerLabel == "player_projectile" || attackerLabel == "missile");
            if (isPlayerProjectile && _onEnemyKilled) {
                // Provide both the enemy (target) and the attacker so listeners (server)
                // can correctly attribute kills to the shooter.
                _onEnemyKilled(target, attacker);
            }
            
            std::cout << "[CollisionSystem] Killing enemy entity " << static_cast<int>(target)
                      << " (tag=" << targetLabel << ") suite à collision avec projectile" << std::endl;
            registry.killEntity(target);
        } else if (targetLabel == "Player" && attackerLabel == "enemy_projectile") {
            // Missile ennemi touche le joueur : le joueur perd une vie
            if (_onPlayerHit) {
                _onPlayerHit(target); // target = player
            }
            std::cout << "[CollisionSystem] Enemy projectile hit player " << static_cast<int>(target)
                      << ", player health=" << targetHealth->health << std::endl;
        }
    } else if (attackerLabel == "Enemy" && targetLabel == "Player") {
        // Collision Enemy -> Player: l'ennemi disparaît, le joueur perd de la vie
        // Appeler le callback de mort du joueur AVANT de tuer l'ennemi
        if (_onPlayerHit) {
            _onPlayerHit(target); // target = player
        }
        
        std::cout << "[CollisionSystem] Player-Enemy collision: killing enemy " << static_cast<int>(attacker) 
                  << ", player health=" << targetHealth->health << std::endl;
        registry.killEntity(attacker);
    } else if (attackerLabel == "Player" && targetLabel == "Enemy") {
        // Collision Player -> Enemy: l'ennemi disparaît, le joueur perd de la vie
        // Appeler le callback de mort du joueur AVANT de tuer l'ennemi
        if (_onPlayerHit) {
            _onPlayerHit(attacker); // attacker = player
        }
        
        std::cout << "[CollisionSystem] Player-Enemy collision: killing enemy " << static_cast<int>(target) 
                  << ", player health=" << attackerHealth->health << std::endl;
        registry.killEntity(target);
    }
}
