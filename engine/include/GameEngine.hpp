/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** GameEngine.hpp - Main game engine with ECS entity factory methods
*/
#pragma once
#include "engine/Registry.hpp"
#include "engine/Entity.hpp"
#include <memory>

// Forward declarations des composants
class PositionComponent;
class VelocityComponent;
struct TagComponent;
struct HealthComponent;
struct WeaponComponent;
struct SpriteComponent;
struct CollisionComponent;
struct DamageComponent;
struct AIComponent;

class GameEngine {
public:
    GameEngine();
    ~GameEngine() = default;
    
    // === Factory d'entités (logique métier R-TYPE) ===
    Entity createPlayer(float x, float y);
    Entity createEnemy(float x, float y);
    Entity createMissile(float x, float y, float vx, float vy);
    Entity createEnemyMissile(float x, float y, float vx, float vy);
    Entity createPowerUp(float x, float y);
    
    // === Gestion des systèmes ===
    void addSystem(std::shared_ptr<System> system);
    
    // === Game Loop ===
    void update(float deltaTime);
    void render();
    void cleanup();
    
    // === Accès au Registry ===
    Registry& getRegistry();
    const Registry& getRegistry() const;
    
    // === Utilitaires ===
    void clear();
    size_t getEntityCount() const;

private:
    Registry _registry;
    
    void registerAllComponents();
};