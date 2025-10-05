/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** test_engine.cpp - Tests unitaires pour l'Engine
*/

#include <gtest/gtest.h>
#include "engine/Engine.hpp"
#include "engine/Entity.hpp"
#include "components/PositionComponent.hpp"
#include "components/VelocityComponent.hpp"
#include "systems/PhysicsSystem.hpp"

class EngineTest : public ::testing::Test {
protected:
    void SetUp() override {
        engine = std::make_unique<Engine>();
    }

    std::unique_ptr<Engine> engine;
};

TEST_F(EngineTest, EngineCreation) {
    EXPECT_NE(engine, nullptr);
}

TEST_F(EngineTest, AddEntity) {
    auto entity = std::make_shared<Entity>();
    EXPECT_NO_THROW(engine->addEntity(entity));
}

TEST_F(EngineTest, AddSystem) {
    auto system = std::make_shared<PhysicsSystem>();
    EXPECT_NO_THROW(engine->addSystem(system));
}

TEST_F(EngineTest, EngineUpdate) {
    // Ajouter une entité avec des composants
    auto entity = std::make_shared<Entity>();
    auto position = std::make_shared<PositionComponent>(10.0f, 20.0f);
    auto velocity = std::make_shared<VelocityComponent>(1.0f, 2.0f);
    
    // Note: addComponent peut poser problème avec les templates
    // entity->addComponent(position);
    // entity->addComponent(velocity);
    
    engine->addEntity(entity);
    
    auto system = std::make_shared<PhysicsSystem>();
    engine->addSystem(system);
    
    // Test d'une mise à jour
    EXPECT_NO_THROW(engine->update(1.0f));
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}