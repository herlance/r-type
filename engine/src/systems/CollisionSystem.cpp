/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** CollisionSystem.cpp
*/

#include "../../include/systems/CollisionSystem.hpp"
#include <algorithm>
#include <cmath>
#include <string>

namespace {

bool isProjectile(const std::string& tag)
{
    return tag == "missile" || tag == "player_projectile" || tag == "enemy_projectile";
}

void applyDamage(Entity* attacker, Entity* target)
{
    if (!attacker || !target)
        return;

    auto damage = attacker->getComponent<DamageComponent>();
    auto attackerTag = attacker->getComponent<TagComponent>();
    auto targetHealth = target->getComponent<HealthComponent>();
    auto targetTag = target->getComponent<TagComponent>();

    if (!damage || !targetHealth)
        return;

    const std::string attackerLabel = attackerTag ? attackerTag->tag : std::string();
    const std::string targetLabel = targetTag ? targetTag->tag : std::string();

    if (!attackerLabel.empty() && attackerLabel == targetLabel)
        return;

    targetHealth->health = std::max(0, targetHealth->health - damage->damage);

    if (isProjectile(attackerLabel))
        attacker->markForRemoval();
}

} // namespace

void CollisionSystem::update(float, std::vector<Entity*>& entities)
{
    for (auto& entity : entities) {
        if (auto col = entity->getComponent<CollisionComponent>()) {
            col->reset();
        }
    }

    const std::size_t count = entities.size();
    for (std::size_t i = 0; i < count; ++i) {
        auto* entity = entities[i];
        if (entity->isMarkedForRemoval())
            continue;

        auto pos = entity->getComponent<PositionComponent>();
        auto col = entity->getComponent<CollisionComponent>();
        if (!pos || !col)
            continue;

        for (std::size_t j = i + 1; j < count; ++j) {
            auto* other = entities[j];
            if (other->isMarkedForRemoval())
                continue;

            auto otherPos = other->getComponent<PositionComponent>();
            auto otherCol = other->getComponent<CollisionComponent>();
            if (!otherPos || !otherCol)
                continue;

            const bool overlapX = std::abs(pos->x - otherPos->x) <= (col->width + otherCol->width) * 0.5f;
            const bool overlapY = std::abs(pos->y - otherPos->y) <= (col->height + otherCol->height) * 0.5f;
            if (!overlapX || !overlapY)
                continue;

            col->isColliding = true;
            col->collidingWith.insert(other);
            otherCol->isColliding = true;
            otherCol->collidingWith.insert(entity);

            applyDamage(entity, other);
            applyDamage(other, entity);
        }
    }
}
