/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** test_components.cpp - Unit tests for ECS Components
*/

#include <gtest/gtest.h>
#include "components/PositionComponent.hpp"
#include "components/VelocityComponent.hpp"
#include "components/HealthComponent.hpp"
#include "components/WeaponComponent.hpp"
#include "components/TagComponent.hpp"

// PositionComponent tests
TEST(PositionComponentTest, Initialization) {
    PositionComponent pos(10.0f, 20.0f);
    
    EXPECT_FLOAT_EQ(pos.getX(), 10.0f);
    EXPECT_FLOAT_EQ(pos.getY(), 20.0f);
}

TEST(PositionComponentTest, DefaultInitialization) {
    PositionComponent pos(0.0f, 0.0f);
    
    EXPECT_FLOAT_EQ(pos.getX(), 0.0f);
    EXPECT_FLOAT_EQ(pos.getY(), 0.0f);
}

TEST(PositionComponentTest, SetX) {
    PositionComponent pos(10.0f, 20.0f);
    
    pos.setX(50.0f);
    EXPECT_FLOAT_EQ(pos.getX(), 50.0f);
    EXPECT_FLOAT_EQ(pos.getY(), 20.0f);
}

TEST(PositionComponentTest, SetY) {
    PositionComponent pos(10.0f, 20.0f);
    
    pos.setY(50.0f);
    EXPECT_FLOAT_EQ(pos.getX(), 10.0f);
    EXPECT_FLOAT_EQ(pos.getY(), 50.0f);
}

TEST(PositionComponentTest, SetPosition) {
    PositionComponent pos(10.0f, 20.0f);
    
    pos.setPosition(100.0f, 200.0f);
    EXPECT_FLOAT_EQ(pos.getX(), 100.0f);
    EXPECT_FLOAT_EQ(pos.getY(), 200.0f);
}

TEST(PositionComponentTest, NegativeValues) {
    PositionComponent pos(-10.0f, -20.0f);
    
    EXPECT_FLOAT_EQ(pos.getX(), -10.0f);
    EXPECT_FLOAT_EQ(pos.getY(), -20.0f);
    
    pos.setPosition(-100.0f, -200.0f);
    EXPECT_FLOAT_EQ(pos.getX(), -100.0f);
    EXPECT_FLOAT_EQ(pos.getY(), -200.0f);
}

// VelocityComponent tests
TEST(VelocityComponentTest, Initialization) {
    VelocityComponent vel(5.0f, -5.0f);
    
    EXPECT_FLOAT_EQ(vel.getVx(), 5.0f);
    EXPECT_FLOAT_EQ(vel.getVy(), -5.0f);
}

TEST(VelocityComponentTest, DefaultInitialization) {
    VelocityComponent vel;
    
    EXPECT_FLOAT_EQ(vel.getVx(), 0.0f);
    EXPECT_FLOAT_EQ(vel.getVy(), 0.0f);
}

TEST(VelocityComponentTest, SetVx) {
    VelocityComponent vel(5.0f, 5.0f);
    
    vel.setVx(10.0f);
    EXPECT_FLOAT_EQ(vel.getVx(), 10.0f);
    EXPECT_FLOAT_EQ(vel.getVy(), 5.0f);
}

TEST(VelocityComponentTest, SetVy) {
    VelocityComponent vel(5.0f, 5.0f);
    
    vel.setVy(10.0f);
    EXPECT_FLOAT_EQ(vel.getVx(), 5.0f);
    EXPECT_FLOAT_EQ(vel.getVy(), 10.0f);
}

TEST(VelocityComponentTest, SetVelocity) {
    VelocityComponent vel(5.0f, 5.0f);
    
    vel.setVelocity(100.0f, 200.0f);
    EXPECT_FLOAT_EQ(vel.getVx(), 100.0f);
    EXPECT_FLOAT_EQ(vel.getVy(), 200.0f);
}

TEST(VelocityComponentTest, NegativeValues) {
    VelocityComponent vel(-50.0f, -30.0f);
    
    EXPECT_FLOAT_EQ(vel.getVx(), -50.0f);
    EXPECT_FLOAT_EQ(vel.getVy(), -30.0f);
}

// HealthComponent tests
TEST(HealthComponentTest, Initialization) {
    HealthComponent health(100, 100);
    
    EXPECT_EQ(health.health, 100);
    EXPECT_EQ(health.maxHealth, 100);
}

TEST(HealthComponentTest, DifferentCurrentMax) {
    HealthComponent health(50, 100);
    
    EXPECT_EQ(health.health, 50);
    EXPECT_EQ(health.maxHealth, 100);
}

TEST(HealthComponentTest, ZeroHealth) {
    HealthComponent health(0, 100);
    
    EXPECT_EQ(health.health, 0);
    EXPECT_EQ(health.maxHealth, 100);
}

// TagComponent tests (if exists)
TEST(TagComponentTest, StringTag) {
    TagComponent tag("Player");
    
    EXPECT_EQ(tag.tag, "Player");
}

TEST(TagComponentTest, EmptyTag) {
    TagComponent tag("");
    
    EXPECT_EQ(tag.tag, "");
}

TEST(TagComponentTest, ChangeTag) {
    TagComponent tag("Player");
    
    tag.tag = "Enemy";
    EXPECT_EQ(tag.tag, "Enemy");
}

