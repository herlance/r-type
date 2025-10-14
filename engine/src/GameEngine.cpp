/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** GameEngine.cpp
*/

#include "../include/GameEngine.hpp"
#include "../include/components/PositionComponent.hpp"
#include "../include/components/VelocityComponent.hpp"
#include "../include/components/TagComponent.hpp"
#include "../include/components/HealthComponent.hpp"
#include "../include/components/WeaponComponent.hpp"
#include "../include/components/SpriteComponent.hpp"
#include "../include/components/CollisionComponent.hpp"
#include "../include/components/DamageComponent.hpp"
#include "../include/components/AIComponent.hpp"
#include <iostream>

// Game Entity Configuration Constants
namespace {
    constexpr int DEFAULT_PLAYER_HEALTH = 100;
    constexpr int DEFAULT_ENEMY_HEALTH = 50;
    constexpr int DEFAULT_ENEMY_DAMAGE = 20;
    constexpr int DEFAULT_MISSILE_DAMAGE = 15;
    constexpr int DEFAULT_PLAYER_MISSILE_DAMAGE = 25;
}

GameEngine::GameEngine() {
    std::cout << "GameEngine initialisé" << std::endl;
    registerAllComponents();
}

/**
 * @brief Register all game component types with the ECS registry
 * This method ensures all component types are properly registered
 * before any entities are created or components are assigned
 */
void GameEngine::registerAllComponents() {
    _registry.registerComponent<PositionComponent>();
    _registry.registerComponent<VelocityComponent>();
    _registry.registerComponent<TagComponent>();
    _registry.registerComponent<HealthComponent>();
    _registry.registerComponent<WeaponComponent>();
    _registry.registerComponent<SpriteComponent>();
    _registry.registerComponent<CollisionComponent>();
    _registry.registerComponent<DamageComponent>();
    _registry.registerComponent<AIComponent>();
    
    std::cout << "Tous les composants enregistrés" << std::endl;
}

// === Factory d'entités ===

Entity GameEngine::createPlayer(float x, float y) {
    Entity player = _registry.spawnEntity();
    
    _registry.addComponent(player, 
        std::make_shared<PositionComponent>(x, y));
    
    _registry.addComponent(player, 
        std::make_shared<VelocityComponent>(0.0f, 0.0f));
    
    _registry.addComponent(player, 
        std::make_shared<TagComponent>("Player"));
    
    _registry.addComponent(player, 
        std::make_shared<HealthComponent>(DEFAULT_PLAYER_HEALTH, DEFAULT_PLAYER_HEALTH));
    
    _registry.addComponent(player, 
        std::make_shared<WeaponComponent>(4.0f, 0.0f, 500.0f, 80.0f, 0.0f, 1));
    
    _registry.addComponent(player, 
        std::make_shared<SpriteComponent>("player.png"));
    
    _registry.addComponent(player, 
        std::make_shared<CollisionComponent>(32, 32));
    
    return player;
}

Entity GameEngine::createEnemy(float x, float y) {
    Entity enemy = _registry.spawnEntity();
    
    _registry.addComponent(enemy, 
        std::make_shared<PositionComponent>(x, y));
    
    _registry.addComponent(enemy, 
        std::make_shared<VelocityComponent>(-50.0f, 0.0f));
    
    _registry.addComponent(enemy, 
        std::make_shared<TagComponent>("Enemy"));
    
    _registry.addComponent(enemy, 
        std::make_shared<HealthComponent>(DEFAULT_ENEMY_HEALTH, DEFAULT_ENEMY_HEALTH));
    
    _registry.addComponent(enemy, 
        std::make_shared<AIComponent>("basic"));
    
    _registry.addComponent(enemy, 
        std::make_shared<SpriteComponent>("enemy.png"));
    
    _registry.addComponent(enemy, 
        std::make_shared<CollisionComponent>(32, 32));
    
    _registry.addComponent(enemy, 
        std::make_shared<DamageComponent>(DEFAULT_ENEMY_DAMAGE));
    
    // Add weapon so enemies can shoot at players
    _registry.addComponent(enemy, 
        std::make_shared<WeaponComponent>(1.5f, 0.0f, -300.0f, -40.0f, 0.0f, 1));

    return enemy;
}

Entity GameEngine::createMissile(float x, float y, float vx, float vy) {
    Entity missile = _registry.spawnEntity();
    
    _registry.addComponent(missile, 
        std::make_shared<PositionComponent>(x, y));
    
    _registry.addComponent(missile, 
        std::make_shared<VelocityComponent>(vx, vy));
    
    _registry.addComponent(missile, 
        std::make_shared<TagComponent>("player_projectile"));
    
    _registry.addComponent(missile, 
        std::make_shared<SpriteComponent>("missile.png"));
    
    _registry.addComponent(missile, 
        std::make_shared<CollisionComponent>(8, 8));
    
    _registry.addComponent(missile, 
        std::make_shared<DamageComponent>(DEFAULT_PLAYER_MISSILE_DAMAGE));

    // S'assurer que le missile part bien vers la droite par défaut si vx==0
    if (auto vel = _registry.getComponent<VelocityComponent>(missile)) {
        if (vel->getVx() == 0.f && vx == 0.f) {
            vel->setVx(500.0f);
        }
    }
    
    return missile;
}

Entity GameEngine::createEnemyMissile(float x, float y, float vx, float vy) {
    Entity missile = _registry.spawnEntity();
    
    _registry.addComponent(missile, 
        std::make_shared<PositionComponent>(x, y));
    
    _registry.addComponent(missile, 
        std::make_shared<VelocityComponent>(vx, vy));
    
    _registry.addComponent(missile, 
        std::make_shared<TagComponent>("enemy_projectile"));
    
    _registry.addComponent(missile, 
        std::make_shared<SpriteComponent>("e_missile.png"));
    
    _registry.addComponent(missile, 
        std::make_shared<CollisionComponent>(8, 8));
    
    _registry.addComponent(missile, 
        std::make_shared<DamageComponent>(DEFAULT_MISSILE_DAMAGE));

    return missile;
}

Entity GameEngine::createPowerUp(float x, float y) {
    Entity powerup = _registry.spawnEntity();
    
    _registry.addComponent(powerup, 
        std::make_shared<PositionComponent>(x, y));
    
    _registry.addComponent(powerup, 
        std::make_shared<VelocityComponent>(-30.0f, 0.0f));
    
    _registry.addComponent(powerup, 
        std::make_shared<TagComponent>("PowerUp"));
    
    _registry.addComponent(powerup, 
        std::make_shared<SpriteComponent>("powerup.png"));
    
    _registry.addComponent(powerup, 
        std::make_shared<CollisionComponent>(24, 24));
    
    return powerup;
}

// === Gestion des systèmes ===

void GameEngine::addSystem(std::shared_ptr<System> system) {
    _registry.addSystem(system);
}

// === Game Loop ===

void GameEngine::update(float deltaTime) {
    _registry.updateSystems(deltaTime);
    cleanup();
}

void GameEngine::render() {
    // Le système de rendu s'en occupe
}

void GameEngine::cleanup() {
//     std::vector<Entity> toRemove;
    
//     for (Entity entity : _registry.getAliveEntities()) {
//         auto health = _registry.getComponent<HealthComponent>(entity);
//         if (health && health->getCurrentHealth() <= 0) {
//             toRemove.push_back(entity);
//         }
//     }
    
//     for (Entity entity : toRemove) {
//         _registry.killEntity(entity);
//     }
}

// === Accès au Registry ===

Registry& GameEngine::getRegistry() {
    return _registry;
}

const Registry& GameEngine::getRegistry() const {
    return _registry;
}

// === Utilitaires ===

void GameEngine::clear() {
    _registry.clear();
}

size_t GameEngine::getEntityCount() const {
    return _registry.getEntityCount();
}