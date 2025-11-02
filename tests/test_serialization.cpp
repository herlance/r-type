/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** test_serialization.cpp - Unit tests for Network Serialization
*/

#include <gtest/gtest.h>
#include "network/serialisation.hpp"
#include "network/NetMessage.hpp"
#include <cstring>

// HelloMsg serialization tests
TEST(SerializationTest, HelloSerializeBasic) {
    HelloMsg msg;
    msg.playerName = "TestPlayer";
    msg.version = 1;
    
    auto buffer = Serializer::serializeHello(msg);
    
    EXPECT_EQ(buffer[0], static_cast<uint8_t>(MessageType::HELLO));
    EXPECT_EQ(buffer[1], 1); // version
    
    // Check player name is null-terminated
    std::string name(buffer.begin() + 2, buffer.end() - 1);
    EXPECT_EQ(name, "TestPlayer");
    EXPECT_EQ(buffer.back(), '\0');
}

TEST(SerializationTest, HelloDeserializeBasic) {
    HelloMsg msg;
    msg.playerName = "Player1";
    msg.version = 2;
    
    auto buffer = Serializer::serializeHello(msg);
    auto deserialized = Serializer::deserializeHello(buffer);
    
    EXPECT_EQ(deserialized.version, 2);
    EXPECT_EQ(deserialized.playerName, "Player1");
}

TEST(SerializationTest, HelloEmptyName) {
    HelloMsg msg;
    msg.playerName = "";
    msg.version = 1;
    
    auto buffer = Serializer::serializeHello(msg);
    auto deserialized = Serializer::deserializeHello(buffer);
    
    EXPECT_EQ(deserialized.version, 1);
    EXPECT_EQ(deserialized.playerName, "");
}

TEST(SerializationTest, HelloLongName) {
    HelloMsg msg;
    msg.playerName = std::string(50, 'A'); // 50 characters
    msg.version = 1;
    
    auto buffer = Serializer::serializeHello(msg);
    auto deserialized = Serializer::deserializeHello(buffer);
    
    EXPECT_EQ(deserialized.version, 1);
    EXPECT_EQ(deserialized.playerName, std::string(50, 'A'));
}

TEST(SerializationTest, HelloDeserializeThrowsOnSmallBuffer) {
    std::vector<uint8_t> smallBuffer = {0x01}; // Only 1 byte
    
    EXPECT_THROW({
        Serializer::deserializeHello(smallBuffer);
    }, std::runtime_error);
}

// InputMsg serialization tests
TEST(SerializationTest, InputSerializeBasic) {
    InputMsg msg;
    msg.playerId = 1;
    msg.shoot = 1;
    msg.dx = 1;
    msg.dy = -1;
    
    auto buffer = Serializer::serializeInput(msg);
    
    EXPECT_EQ(buffer.size(), 5);
    EXPECT_EQ(buffer[0], static_cast<uint8_t>(MessageType::INPUT));
    EXPECT_EQ(buffer[1], 1); // playerId
    EXPECT_EQ(buffer[2], 1); // shoot
    EXPECT_EQ(buffer[3], static_cast<uint8_t>(1)); // dx
    EXPECT_EQ(buffer[4], static_cast<uint8_t>(-1)); // dy
}

TEST(SerializationTest, InputDeserializeBasic) {
    InputMsg original;
    original.playerId = 2;
    original.shoot = 0;
    original.dx = -1;
    original.dy = 1;
    
    auto buffer = Serializer::serializeInput(original);
    auto deserialized = Serializer::deserializeInput(buffer);
    
    EXPECT_EQ(deserialized.playerId, 2);
    EXPECT_EQ(deserialized.shoot, 0);
    EXPECT_EQ(deserialized.dx, -1);
    EXPECT_EQ(deserialized.dy, 1);
}

TEST(SerializationTest, InputNoMovement) {
    InputMsg msg;
    msg.playerId = 0;
    msg.shoot = 0;
    msg.dx = 0;
    msg.dy = 0;
    
    auto buffer = Serializer::serializeInput(msg);
    auto deserialized = Serializer::deserializeInput(buffer);
    
    EXPECT_EQ(deserialized.playerId, 0);
    EXPECT_EQ(deserialized.shoot, 0);
    EXPECT_EQ(deserialized.dx, 0);
    EXPECT_EQ(deserialized.dy, 0);
}

TEST(SerializationTest, InputDeserializeThrowsOnSmallBuffer) {
    std::vector<uint8_t> smallBuffer = {0x02, 1, 1}; // Only 3 bytes, need 5
    
    EXPECT_THROW({
        Serializer::deserializeInput(smallBuffer);
    }, std::runtime_error);
}

// SnapshotMsg serialization tests
TEST(SerializationTest, SnapshotSerializeEmpty) {
    SnapshotMsg msg;
    msg.entityCount = 0;
    msg.gameState = 0;
    
    auto buffer = Serializer::serializeSnapshot(msg);
    
    EXPECT_GE(buffer.size(), 5); // At least type + count + gameState
    EXPECT_EQ(buffer[0], msg.entityCount);
}

TEST(SerializationTest, SnapshotSerializeWithEntities) {
    SnapshotMsg msg;
    msg.entityCount = 2;
    msg.gameState = 0;
    
    EntitySnapshot e1;
    e1.id = 1;
    e1.type = 0; // player
    e1.x = 100.0f;
    e1.y = 200.0f;
    e1.health = 100;
    e1.spriteId = 1;
    e1.visible = true;
    
    EntitySnapshot e2;
    e2.id = 2;
    e2.type = 1; // enemy
    e2.x = 300.0f;
    e2.y = 400.0f;
    e2.health = 50;
    e2.spriteId = 2;
    e2.visible = true;
    
    msg.entities.push_back(e1);
    msg.entities.push_back(e2);
    
    auto buffer = Serializer::serializeSnapshot(msg);
    
    EXPECT_GT(buffer.size(), 5); // Should have more than just header
    
    // Deserialize and check
    auto deserialized = Serializer::deserializeSnapshot(buffer);
    
    EXPECT_EQ(deserialized.entityCount, 2);
    EXPECT_EQ(deserialized.gameState, 0);
    EXPECT_EQ(deserialized.entities.size(), 2);
    
    EXPECT_EQ(deserialized.entities[0].id, 1);
    EXPECT_FLOAT_EQ(deserialized.entities[0].x, 100.0f);
    EXPECT_FLOAT_EQ(deserialized.entities[0].y, 200.0f);
    EXPECT_EQ(deserialized.entities[0].health, 100);
    
    EXPECT_EQ(deserialized.entities[1].id, 2);
    EXPECT_FLOAT_EQ(deserialized.entities[1].x, 300.0f);
    EXPECT_FLOAT_EQ(deserialized.entities[1].y, 400.0f);
    EXPECT_EQ(deserialized.entities[1].health, 50);
}

TEST(SerializationTest, SnapshotSerializeWithPlayerScores) {
    SnapshotMsg msg;
    msg.entityCount = 0;
    msg.gameState = 0;
    msg.playerScores[1] = 1000;
    msg.playerScores[2] = 500;
    msg.playerLives[1] = 3;
    msg.playerLives[2] = 2;
    
    auto buffer = Serializer::serializeSnapshot(msg);
    auto deserialized = Serializer::deserializeSnapshot(buffer);
    
    EXPECT_EQ(deserialized.playerScores[1], 1000);
    EXPECT_EQ(deserialized.playerScores[2], 500);
    EXPECT_EQ(deserialized.playerLives[1], 3);
    EXPECT_EQ(deserialized.playerLives[2], 2);
}

TEST(SerializationTest, SnapshotRoundTrip) {
    SnapshotMsg original;
    original.entityCount = 3;
    original.gameState = 2; // victory
    
    for (int i = 0; i < 3; ++i) {
        EntitySnapshot e;
        e.id = i + 1;
        e.type = i % 3;
        e.x = static_cast<float>(i * 100);
        e.y = static_cast<float>(i * 200);
        e.health = 100 - i * 10;
        e.spriteId = i;
        e.visible = (i % 2 == 0);
        original.entities.push_back(e);
    }
    
    original.playerScores[1] = 5000;
    original.playerScores[2] = 3000;
    
    auto buffer = Serializer::serializeSnapshot(original);
    auto deserialized = Serializer::deserializeSnapshot(buffer);
    
    EXPECT_EQ(deserialized.entityCount, original.entityCount);
    EXPECT_EQ(deserialized.gameState, original.gameState);
    EXPECT_EQ(deserialized.entities.size(), original.entities.size());
    
    for (size_t i = 0; i < original.entities.size(); ++i) {
        EXPECT_EQ(deserialized.entities[i].id, original.entities[i].id);
        EXPECT_FLOAT_EQ(deserialized.entities[i].x, original.entities[i].x);
        EXPECT_FLOAT_EQ(deserialized.entities[i].y, original.entities[i].y);
        EXPECT_EQ(deserialized.entities[i].health, original.entities[i].health);
        EXPECT_EQ(deserialized.entities[i].visible, original.entities[i].visible);
    }
    
    EXPECT_EQ(deserialized.playerScores[1], 5000);
    EXPECT_EQ(deserialized.playerScores[2], 3000);
}

