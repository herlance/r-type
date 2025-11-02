/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** test_systems.cpp - Unit tests for ECS Systems
*/

#include <gtest/gtest.h>
#include "engine/Registry.hpp"
#include "systems/MovementSystem.hpp"
#include "components/PositionComponent.hpp"
#include "components/VelocityComponent.hpp"
#include "components/HealthComponent.hpp"
#include "components/DamageComponent.hpp"
#include "components/CollisionComponent.hpp"

// MovementSystem tests
TEST(MovementSystemTest, BasicMovement) {
    Registry registry;
    registry.registerComponent<PositionComponent>();
    registry.registerComponent<VelocityComponent>();
    
    MovementSystem system;
    
    Entity entity = registry.spawnEntity();
    auto pos = std::make_shared<PositionComponent>(0.0f, 0.0f);
    auto vel = std::make_shared<VelocityComponent>(100.0f, 50.0f);
    
    registry.addComponent(entity, pos);
    registry.addComponent(entity, vel);
    
    // Update with 1 second delta time
    system.update(1.0f, registry);
    
    auto newPos = registry.getComponent<PositionComponent>(entity);
    EXPECT_FLOAT_EQ(newPos->getX(), 100.0f);
    EXPECT_FLOAT_EQ(newPos->getY(), 50.0f);
}

TEST(MovementSystemTest, MovementWithDeltaTime) {
    Registry registry;
    registry.registerComponent<PositionComponent>();
    registry.registerComponent<VelocityComponent>();
    
    MovementSystem system;
    
    Entity entity = registry.spawnEntity();
    auto pos = std::make_shared<PositionComponent>(10.0f, 20.0f);
    auto vel = std::make_shared<VelocityComponent>(200.0f, 100.0f);
    
    registry.addComponent(entity, pos);
    registry.addComponent(entity, vel);
    
    // Update with 0.5 seconds delta time
    system.update(0.5f, registry);
    
    auto newPos = registry.getComponent<PositionComponent>(entity);
    EXPECT_FLOAT_EQ(newPos->getX(), 110.0f); // 10 + 200 * 0.5
    EXPECT_FLOAT_EQ(newPos->getY(), 70.0f);  // 20 + 100 * 0.5
}

TEST(MovementSystemTest, MultipleUpdates) {
    Registry registry;
    registry.registerComponent<PositionComponent>();
    registry.registerComponent<VelocityComponent>();
    
    MovementSystem system;
    
    Entity entity = registry.spawnEntity();
    auto pos = std::make_shared<PositionComponent>(0.0f, 0.0f);
    auto vel = std::make_shared<VelocityComponent>(60.0f, 0.0f);
    
    registry.addComponent(entity, pos);
    registry.addComponent(entity, vel);
    
    // Simulate 60 FPS (1/60 seconds per frame)
    float frameTime = 1.0f / 60.0f;
    
    // Update 60 times (1 second total)
    for (int i = 0; i < 60; ++i) {
        system.update(frameTime, registry);
    }
    
    auto finalPos = registry.getComponent<PositionComponent>(entity);
    EXPECT_NEAR(finalPos->getX(), 60.0f, 0.01f);
    EXPECT_FLOAT_EQ(finalPos->getY(), 0.0f);
}

TEST(MovementSystemTest, EntityWithoutVelocity) {
    Registry registry;
    registry.registerComponent<PositionComponent>();
    registry.registerComponent<VelocityComponent>();
    
    MovementSystem system;
    
    Entity entity = registry.spawnEntity();
    auto pos = std::make_shared<PositionComponent>(10.0f, 20.0f);
    
    registry.addComponent(entity, pos);
    // No velocity component
    
    system.update(1.0f, registry);
    
    auto newPos = registry.getComponent<PositionComponent>(entity);
    // Position should not change
    EXPECT_FLOAT_EQ(newPos->getX(), 10.0f);
    EXPECT_FLOAT_EQ(newPos->getY(), 20.0f);
}

TEST(MovementSystemTest, EntityWithoutPosition) {
    Registry registry;
    registry.registerComponent<PositionComponent>();
    registry.registerComponent<VelocityComponent>();
    
    MovementSystem system;
    
    Entity entity = registry.spawnEntity();
    auto vel = std::make_shared<VelocityComponent>(100.0f, 100.0f);
    
    registry.addComponent(entity, vel);
    // No position component
    
    // Should not crash
    EXPECT_NO_THROW({
        system.update(1.0f, registry);
    });
}

TEST(MovementSystemTest, MultipleEntities) {
    Registry registry;
    registry.registerComponent<PositionComponent>();
    registry.registerComponent<VelocityComponent>();
    
    MovementSystem system;
    
    Entity e1 = registry.spawnEntity();
    Entity e2 = registry.spawnEntity();
    
    auto pos1 = std::make_shared<PositionComponent>(0.0f, 0.0f);
    auto vel1 = std::make_shared<VelocityComponent>(100.0f, 0.0f);
    
    auto pos2 = std::make_shared<PositionComponent>(0.0f, 100.0f);
    auto vel2 = std::make_shared<VelocityComponent>(0.0f, -50.0f);
    
    registry.addComponent(e1, pos1);
    registry.addComponent(e1, vel1);
    registry.addComponent(e2, pos2);
    registry.addComponent(e2, vel2);
    
    system.update(1.0f, registry);
    
    auto p1 = registry.getComponent<PositionComponent>(e1);
    auto p2 = registry.getComponent<PositionComponent>(e2);
    
    EXPECT_FLOAT_EQ(p1->getX(), 100.0f);
    EXPECT_FLOAT_EQ(p1->getY(), 0.0f);
    EXPECT_FLOAT_EQ(p2->getX(), 0.0f);
    EXPECT_FLOAT_EQ(p2->getY(), 50.0f);
}

TEST(MovementSystemTest, NegativeVelocity) {
    Registry registry;
    registry.registerComponent<PositionComponent>();
    registry.registerComponent<VelocityComponent>();
    
    MovementSystem system;
    
    Entity entity = registry.spawnEntity();
    auto pos = std::make_shared<PositionComponent>(100.0f, 100.0f);
    auto vel = std::make_shared<VelocityComponent>(-50.0f, -25.0f);
    
    registry.addComponent(entity, pos);
    registry.addComponent(entity, vel);
    
    system.update(1.0f, registry);
    
    auto newPos = registry.getComponent<PositionComponent>(entity);
    EXPECT_FLOAT_EQ(newPos->getX(), 50.0f);  // 100 - 50
    EXPECT_FLOAT_EQ(newPos->getY(), 75.0f);  // 100 - 25
}

TEST(MovementSystemTest, ZeroVelocity) {
    Registry registry;
    registry.registerComponent<PositionComponent>();
    registry.registerComponent<VelocityComponent>();
    
    MovementSystem system;
    
    Entity entity = registry.spawnEntity();
    auto pos = std::make_shared<PositionComponent>(50.0f, 50.0f);
    auto vel = std::make_shared<VelocityComponent>(0.0f, 0.0f);
    
    registry.addComponent(entity, pos);
    registry.addComponent(entity, vel);
    
    system.update(1.0f, registry);
    
    auto newPos = registry.getComponent<PositionComponent>(entity);
    EXPECT_FLOAT_EQ(newPos->getX(), 50.0f);
    EXPECT_FLOAT_EQ(newPos->getY(), 50.0f);
}

TEST(MovementSystemTest, VerySmallDeltaTime) {
    Registry registry;
    registry.registerComponent<PositionComponent>();
    registry.registerComponent<VelocityComponent>();
    
    MovementSystem system;
    
    Entity entity = registry.spawnEntity();
    auto pos = std::make_shared<PositionComponent>(0.0f, 0.0f);
    auto vel = std::make_shared<VelocityComponent>(1000.0f, 1000.0f);
    
    registry.addComponent(entity, pos);
    registry.addComponent(entity, vel);
    
    // Very small delta time (1ms)
    system.update(0.001f, registry);
    
    auto newPos = registry.getComponent<PositionComponent>(entity);
    EXPECT_FLOAT_EQ(newPos->getX(), 1.0f);  // 0 + 1000 * 0.001
    EXPECT_FLOAT_EQ(newPos->getY(), 1.0f);
}

