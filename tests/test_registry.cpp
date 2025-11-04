/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** test_registry.cpp - Unit tests for ECS Registry
*/

#include <gtest/gtest.h>
#include <algorithm>
#include "engine/Registry.hpp"
#include "components/PositionComponent.hpp"
#include "components/VelocityComponent.hpp"
#include "components/HealthComponent.hpp"

// Test Registry entity creation and destruction
TEST(RegistryTest, EntityCreation) {
    Registry registry;
    
    Entity e1 = registry.spawnEntity();
    Entity e2 = registry.spawnEntity();
    
    EXPECT_NE(e1, e2);
    EXPECT_EQ(registry.getEntityCount(), 2);
    EXPECT_EQ(registry.getAliveEntities().size(), 2);
}

TEST(RegistryTest, EntityDestruction) {
    Registry registry;
    
    Entity e1 = registry.spawnEntity();
    Entity e2 = registry.spawnEntity();
    
    EXPECT_EQ(registry.getEntityCount(), 2);
    
    registry.killEntity(e1);
    
    // Entity is queued for deletion, but not yet removed
    // Process deletion queue by updating systems
    registry.updateSystems(0.0f);
    
    EXPECT_EQ(registry.getEntityCount(), 1);
    EXPECT_EQ(registry.getAliveEntities().size(), 1);
    
    // Verify e2 is still alive (should be the only entity remaining)
    const auto& alive = registry.getAliveEntities();
    EXPECT_EQ(alive.size(), 1);
    if (alive.size() == 1) {
        EXPECT_EQ(static_cast<size_t>(alive[0]), static_cast<size_t>(e2));
    }
}

// Test component registration and management
TEST(RegistryTest, ComponentRegistration) {
    Registry registry;
    
    registry.registerComponent<PositionComponent>();
    registry.registerComponent<VelocityComponent>();
    registry.registerComponent<HealthComponent>();
    
    // Should not throw
    EXPECT_NO_THROW({
        registry.registerComponent<PositionComponent>();
    });
}

TEST(RegistryTest, AddGetComponent) {
    Registry registry;
    registry.registerComponent<PositionComponent>();
    
    Entity entity = registry.spawnEntity();
    auto pos = std::make_shared<PositionComponent>(10.0f, 20.0f);
    
    registry.addComponent(entity, pos);
    
    auto retrieved = registry.getComponent<PositionComponent>(entity);
    ASSERT_NE(retrieved, nullptr);
    EXPECT_FLOAT_EQ(retrieved->getX(), 10.0f);
    EXPECT_FLOAT_EQ(retrieved->getY(), 20.0f);
}

TEST(RegistryTest, HasComponent) {
    Registry registry;
    registry.registerComponent<PositionComponent>();
    
    Entity entity = registry.spawnEntity();
    
    EXPECT_FALSE(registry.hasComponent<PositionComponent>(entity));
    
    auto pos = std::make_shared<PositionComponent>(5.0f, 5.0f);
    registry.addComponent(entity, pos);
    
    EXPECT_TRUE(registry.hasComponent<PositionComponent>(entity));
}

TEST(RegistryTest, RemoveComponent) {
    Registry registry;
    registry.registerComponent<PositionComponent>();
    
    Entity entity = registry.spawnEntity();
    auto pos = std::make_shared<PositionComponent>(10.0f, 20.0f);
    registry.addComponent(entity, pos);
    
    EXPECT_TRUE(registry.hasComponent<PositionComponent>(entity));
    
    registry.removeComponent<PositionComponent>(entity);
    
    EXPECT_FALSE(registry.hasComponent<PositionComponent>(entity));
    EXPECT_EQ(registry.getComponent<PositionComponent>(entity), nullptr);
}

TEST(RegistryTest, MultipleComponents) {
    Registry registry;
    registry.registerComponent<PositionComponent>();
    registry.registerComponent<VelocityComponent>();
    registry.registerComponent<HealthComponent>();
    
    Entity entity = registry.spawnEntity();
    
    auto pos = std::make_shared<PositionComponent>(10.0f, 20.0f);
    auto vel = std::make_shared<VelocityComponent>(5.0f, -5.0f);
    auto health = std::make_shared<HealthComponent>(100, 100);
    
    registry.addComponent(entity, pos);
    registry.addComponent(entity, vel);
    registry.addComponent(entity, health);
    
    EXPECT_TRUE(registry.hasComponent<PositionComponent>(entity));
    EXPECT_TRUE(registry.hasComponent<VelocityComponent>(entity));
    EXPECT_TRUE(registry.hasComponent<HealthComponent>(entity));
    
    auto rPos = registry.getComponent<PositionComponent>(entity);
    auto rVel = registry.getComponent<VelocityComponent>(entity);
    auto rHealth = registry.getComponent<HealthComponent>(entity);
    
    ASSERT_NE(rPos, nullptr);
    ASSERT_NE(rVel, nullptr);
    ASSERT_NE(rHealth, nullptr);
    
    EXPECT_FLOAT_EQ(rPos->getX(), 10.0f);
    EXPECT_FLOAT_EQ(rVel->getVx(), 5.0f);
    EXPECT_EQ(rHealth->health, 100);
}

TEST(RegistryTest, GetComponentNonExistent) {
    Registry registry;
    registry.registerComponent<PositionComponent>();
    
    Entity entity = registry.spawnEntity();
    
    // Entity exists but has no PositionComponent
    EXPECT_EQ(registry.getComponent<PositionComponent>(entity), nullptr);
    
    // Component not registered - should return nullptr or throw
    // The actual behavior depends on implementation
    // For now, we test that it doesn't crash
    EXPECT_NO_THROW({
        auto vel = registry.getComponent<VelocityComponent>(entity);
        (void)vel; // Suppress unused variable warning
    });
}

TEST(RegistryTest, ComponentModification) {
    Registry registry;
    registry.registerComponent<PositionComponent>();
    
    Entity entity = registry.spawnEntity();
    auto pos = std::make_shared<PositionComponent>(10.0f, 20.0f);
    registry.addComponent(entity, pos);
    
    auto retrieved = registry.getComponent<PositionComponent>(entity);
    retrieved->setX(50.0f);
    retrieved->setY(100.0f);
    
    auto check = registry.getComponent<PositionComponent>(entity);
    EXPECT_FLOAT_EQ(check->getX(), 50.0f);
    EXPECT_FLOAT_EQ(check->getY(), 100.0f);
}

TEST(RegistryTest, MultipleEntitiesWithComponents) {
    Registry registry;
    registry.registerComponent<PositionComponent>();
    
    Entity e1 = registry.spawnEntity();
    Entity e2 = registry.spawnEntity();
    
    auto pos1 = std::make_shared<PositionComponent>(10.0f, 10.0f);
    auto pos2 = std::make_shared<PositionComponent>(20.0f, 20.0f);
    
    registry.addComponent(e1, pos1);
    registry.addComponent(e2, pos2);
    
    auto r1 = registry.getComponent<PositionComponent>(e1);
    auto r2 = registry.getComponent<PositionComponent>(e2);
    
    EXPECT_FLOAT_EQ(r1->getX(), 10.0f);
    EXPECT_FLOAT_EQ(r2->getX(), 20.0f);
}

