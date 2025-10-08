/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** EntityFactory.cpp
*/

#include "../../include/engine/EntityFactory.hpp"
#include "../../include/components/PositionComponent.hpp"
#include "../../include/components/VelocityComponent.hpp"
#include "../../include/components/SpriteComponent.hpp"
#include "../../include/components/HealthComponent.hpp"
#include "../../include/components/DamageComponent.hpp"
#include "../../include/components/CollisionComponent.hpp"
#include "../../include/components/TagComponent.hpp"

std::shared_ptr<Entity> EntityFactory::createPlayer(float x, float y) {
    auto player = std::make_shared<Entity>();
    player->addComponent(std::make_shared<PositionComponent>(x, y));
    player->addComponent(std::make_shared<VelocityComponent>(0, 0));
    player->addComponent(std::make_shared<SpriteComponent>("assets/player.png"));
    player->addComponent(std::make_shared<HealthComponent>(100, 100));
    player->addComponent(std::make_shared<CollisionComponent>(48.f, 32.f)); // Hitbox joueur
    player->addComponent(std::make_shared<TagComponent>("player"));
    return player;
}

std::shared_ptr<Entity> EntityFactory::createEnemy(float x, float y) {
    auto enemy = std::make_shared<Entity>();
    enemy->addComponent(std::make_shared<PositionComponent>(x, y));
    enemy->addComponent(std::make_shared<VelocityComponent>(-50, 0));
    enemy->addComponent(std::make_shared<SpriteComponent>("assets/enemy.png"));
    enemy->addComponent(std::make_shared<HealthComponent>(50, 50));
    enemy->addComponent(std::make_shared<DamageComponent>(10));
    enemy->addComponent(std::make_shared<CollisionComponent>(40.f, 28.f)); // Hitbox ennemi
    enemy->addComponent(std::make_shared<TagComponent>("enemy"));
    return enemy;
}

std::shared_ptr<Entity> EntityFactory::createMissile(float x, float y, float vx, float vy) {
    auto missile = std::make_shared<Entity>();
    missile->addComponent(std::make_shared<PositionComponent>(x, y));
    missile->addComponent(std::make_shared<VelocityComponent>(vx, vy));
    missile->addComponent(std::make_shared<SpriteComponent>("assets/missile.png"));
    missile->addComponent(std::make_shared<DamageComponent>(25));
    missile->addComponent(std::make_shared<CollisionComponent>(16.f, 8.f)); // Hitbox projectile
    missile->addComponent(std::make_shared<TagComponent>("missile"));
    return missile;
}

// std::shared_ptr<Entity> EntityFactory::createPowerUp(float x, float y) {
//     auto bonus = std::make_shared<Entity>();
//     bonus->addComponent(std::make_shared<PositionComponent>(x, y));
//     bonus->addComponent(std::make_shared<SpriteComponent>("assets/powerup.png"));
//     bonus->addComponent(std::make_shared<TagComponent>("powerup"));
//     return bonus;
// }