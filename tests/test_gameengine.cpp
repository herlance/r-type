/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** test_gameengine.cpp - Unit tests for GameEngine
*/

#include <gtest/gtest.h>
#include "GameEngine.hpp"
#include "systems/MovementSystem.hpp"
#include "components/PositionComponent.hpp"
#include "components/VelocityComponent.hpp"
#include "components/HealthComponent.hpp"
#include "components/TagComponent.hpp"
#include "components/WeaponComponent.hpp"
#include "components/SpriteComponent.hpp"
#include "components/CollisionComponent.hpp"

// GameEngine entity creation tests
TEST(GameEngineTest, CreatePlayer) {
    GameEngine engine;
    
    Entity player = engine.createPlayer(100.0f, 200.0f);
    
    // Entity should be valid (IDs start at 0)
    EXPECT_GE(static_cast<size_t>(player), 0);
    
    auto& registry = engine.getRegistry();
    EXPECT_TRUE(registry.hasComponent<PositionComponent>(player));
    EXPECT_TRUE(registry.hasComponent<VelocityComponent>(player));
    EXPECT_TRUE(registry.hasComponent<TagComponent>(player));
    EXPECT_TRUE(registry.hasComponent<HealthComponent>(player));
    EXPECT_TRUE(registry.hasComponent<WeaponComponent>(player));
    EXPECT_TRUE(registry.hasComponent<SpriteComponent>(player));
    EXPECT_TRUE(registry.hasComponent<CollisionComponent>(player));
    
    auto pos = registry.getComponent<PositionComponent>(player);
    EXPECT_FLOAT_EQ(pos->getX(), 100.0f);
    EXPECT_FLOAT_EQ(pos->getY(), 200.0f);
    
    auto health = registry.getComponent<HealthComponent>(player);
    EXPECT_EQ(health->health, 100);
    EXPECT_EQ(health->maxHealth, 100);
    
    auto tag = registry.getComponent<TagComponent>(player);
    EXPECT_EQ(tag->tag, "Player");
}

TEST(GameEngineTest, CreateEnemy) {
    GameEngine engine;
    
    Entity enemy = engine.createEnemy(300.0f, 400.0f);
    
    EXPECT_GE(static_cast<size_t>(enemy), 0);
    
    auto& registry = engine.getRegistry();
    EXPECT_TRUE(registry.hasComponent<PositionComponent>(enemy));
    EXPECT_TRUE(registry.hasComponent<VelocityComponent>(enemy));
    EXPECT_TRUE(registry.hasComponent<TagComponent>(enemy));
    EXPECT_TRUE(registry.hasComponent<HealthComponent>(enemy));
    
    auto pos = registry.getComponent<PositionComponent>(enemy);
    EXPECT_FLOAT_EQ(pos->getX(), 300.0f);
    EXPECT_FLOAT_EQ(pos->getY(), 400.0f);
    
    auto vel = registry.getComponent<VelocityComponent>(enemy);
    EXPECT_FLOAT_EQ(vel->getVx(), -50.0f); // Enemies move left
    EXPECT_FLOAT_EQ(vel->getVy(), 0.0f);
    
    auto health = registry.getComponent<HealthComponent>(enemy);
    EXPECT_EQ(health->health, 50);
    EXPECT_EQ(health->maxHealth, 50);
    
    auto tag = registry.getComponent<TagComponent>(enemy);
    EXPECT_EQ(tag->tag, "Enemy");
}

TEST(GameEngineTest, CreateMissile) {
    GameEngine engine;
    
    Entity missile = engine.createMissile(500.0f, 600.0f, 500.0f, 0.0f);
    
    EXPECT_GE(static_cast<size_t>(missile), 0);
    
    auto& registry = engine.getRegistry();
    EXPECT_TRUE(registry.hasComponent<PositionComponent>(missile));
    EXPECT_TRUE(registry.hasComponent<VelocityComponent>(missile));
    EXPECT_TRUE(registry.hasComponent<TagComponent>(missile));
    EXPECT_TRUE(registry.hasComponent<SpriteComponent>(missile));
    EXPECT_TRUE(registry.hasComponent<CollisionComponent>(missile));
    
    auto pos = registry.getComponent<PositionComponent>(missile);
    EXPECT_FLOAT_EQ(pos->getX(), 500.0f);
    EXPECT_FLOAT_EQ(pos->getY(), 600.0f);
    
    auto vel = registry.getComponent<VelocityComponent>(missile);
    EXPECT_FLOAT_EQ(vel->getVx(), 500.0f);
    EXPECT_FLOAT_EQ(vel->getVy(), 0.0f);
    
    auto tag = registry.getComponent<TagComponent>(missile);
    EXPECT_EQ(tag->tag, "player_projectile");
}

TEST(GameEngineTest, CreateMissileDefaultVelocity) {
    GameEngine engine;
    
    // Create missile with zero velocity - should default to moving right
    Entity missile = engine.createMissile(100.0f, 200.0f, 0.0f, 0.0f);
    
    auto& registry = engine.getRegistry();
    auto vel = registry.getComponent<VelocityComponent>(missile);
    
    // Should default to 500.0f in X direction
    EXPECT_FLOAT_EQ(vel->getVx(), 500.0f);
    EXPECT_FLOAT_EQ(vel->getVy(), 0.0f);
}

TEST(GameEngineTest, CreatePowerUp) {
    GameEngine engine;
    
    Entity powerup = engine.createPowerUp(700.0f, 800.0f);
    
    EXPECT_GE(static_cast<size_t>(powerup), 0);
    
    auto& registry = engine.getRegistry();
    EXPECT_TRUE(registry.hasComponent<PositionComponent>(powerup));
    EXPECT_TRUE(registry.hasComponent<VelocityComponent>(powerup));
    EXPECT_TRUE(registry.hasComponent<TagComponent>(powerup));
    EXPECT_TRUE(registry.hasComponent<SpriteComponent>(powerup));
    EXPECT_TRUE(registry.hasComponent<CollisionComponent>(powerup));
    
    auto pos = registry.getComponent<PositionComponent>(powerup);
    EXPECT_FLOAT_EQ(pos->getX(), 700.0f);
    EXPECT_FLOAT_EQ(pos->getY(), 800.0f);
    
    auto vel = registry.getComponent<VelocityComponent>(powerup);
    EXPECT_FLOAT_EQ(vel->getVx(), -30.0f); // PowerUps move left
    EXPECT_FLOAT_EQ(vel->getVy(), 0.0f);
    
    auto tag = registry.getComponent<TagComponent>(powerup);
    EXPECT_EQ(tag->tag, "PowerUp");
}

TEST(GameEngineTest, MultipleEntities) {
    GameEngine engine;
    
    Entity player1 = engine.createPlayer(0.0f, 0.0f);
    Entity player2 = engine.createPlayer(100.0f, 0.0f);
    Entity enemy1 = engine.createEnemy(500.0f, 100.0f);
    
    EXPECT_NE(player1, player2);
    EXPECT_NE(player1, enemy1);
    EXPECT_NE(player2, enemy1);
    
    EXPECT_EQ(engine.getEntityCount(), 3);
}

TEST(GameEngineTest, RegistryAccess) {
    GameEngine engine;
    
    Entity player = engine.createPlayer(10.0f, 20.0f);
    
    auto& registry = engine.getRegistry();
    auto pos = registry.getComponent<PositionComponent>(player);
    
    pos->setX(50.0f);
    pos->setY(60.0f);
    
    auto check = registry.getComponent<PositionComponent>(player);
    EXPECT_FLOAT_EQ(check->getX(), 50.0f);
    EXPECT_FLOAT_EQ(check->getY(), 60.0f);
}

TEST(GameEngineTest, Clear) {
    GameEngine engine;
    
    engine.createPlayer(0.0f, 0.0f);
    engine.createEnemy(100.0f, 100.0f);
    engine.createMissile(200.0f, 200.0f, 500.0f, 0.0f);
    
    EXPECT_EQ(engine.getEntityCount(), 3);
    
    engine.clear();
    
    EXPECT_EQ(engine.getEntityCount(), 0);
}

TEST(GameEngineTest, UpdateWithSystem) {
    GameEngine engine;
    
    Entity player = engine.createPlayer(0.0f, 0.0f);
    
    auto& registry = engine.getRegistry();
    auto vel = registry.getComponent<VelocityComponent>(player);
    vel->setVelocity(100.0f, 50.0f);
    
    // Add a movement system
    auto movementSystem = std::make_shared<MovementSystem>();
    engine.addSystem(movementSystem);
    
    // Update the engine
    engine.update(1.0f);
    
    auto pos = registry.getComponent<PositionComponent>(player);
    EXPECT_FLOAT_EQ(pos->getX(), 100.0f);
    EXPECT_FLOAT_EQ(pos->getY(), 50.0f);
}

TEST(GameEngineTest, CreateMultipleEnemies) {
    GameEngine engine;
    
    std::vector<Entity> enemies;
    for (int i = 0; i < 5; ++i) {
        Entity enemy = engine.createEnemy(static_cast<float>(i * 100), 0.0f);
        enemies.push_back(enemy);
    }
    
    EXPECT_EQ(enemies.size(), 5);
    EXPECT_EQ(engine.getEntityCount(), 5);
    
    auto& registry = engine.getRegistry();
    for (size_t i = 0; i < enemies.size(); ++i) {
        auto pos = registry.getComponent<PositionComponent>(enemies[i]);
        EXPECT_FLOAT_EQ(pos->getX(), static_cast<float>(i * 100));
    }
}

