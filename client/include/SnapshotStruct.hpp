/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** SnapshotStruct.hpp
*/

#ifndef SNAPSHOT_HPP
    #define SNAPSHOT_HPP
    #include <iostream>
    #include <vector>
    #include <cstdint>
    #include <cstring>
    #include <stdexcept>
    #include <iostream>
    #include <unordered_map>
    #include <string>

// Structures des entités (ce que tu vas recevoir)
struct PlayerSnapshot {
    uint32_t id;
    float x, y;
    float health;
    uint32_t score;
    int lives;
    std::string name;
};

struct EnemySnapshot {
    uint32_t id;
    uint8_t type;
    float x, y;
    float health;
};

struct ProjectileSnapshot {
    uint32_t id;
    float x, y;
    float vx, vy;
    uint32_t owner_id;
    uint8_t spriteId;  // Pour différencier missiles joueurs (3) et ennemis (4)
};

struct PowerUpSnapshot {
    uint32_t id;
    uint8_t type;
    float x, y;
};

struct GameSnapshot {
    uint32_t tick;
    uint64_t timestamp;
    float scroll_position;
    uint32_t current_wave;
    int gameState;  // 0=running, 1=game over, 2=victory
    std::vector<PlayerSnapshot> players;
    std::vector<EnemySnapshot> enemies;
    std::vector<ProjectileSnapshot> projectiles;
    std::vector<PowerUpSnapshot> powerups;
    std::unordered_map<int, int> playerScores;  // clientId -> score
    std::unordered_map<int, int> playerLives;   // clientId -> lives
    std::unordered_map<int, std::string> playerNames; // clientId -> display name
};

#endif

