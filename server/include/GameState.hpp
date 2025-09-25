/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** GameState.hpp - Pure game logic implementation
**
** This file contains the GameState class definition with simple game logic
** implementation without Entity Component System (ECS) architecture.
** It manages players, enemies, bullets, bonuses, collisions, scoring, and
** network synchronization through snapshots.
*/

#pragma once

#include <unordered_map>
#include <vector>
#include <string>
#include <chrono>

// Input types enumeration
// Defines all possible player inputs for game controls
enum class InputType {
    LEFT = 0x03,    // Move player left
    RIGHT = 0x04,   // Move player right
    SHOOT = 0x05,   // Fire bullet
    UP = 0x06,      // Move player up
    DOWN = 0x07     // Move player down
};

// Simple structure for a player entity
// Contains all player-related data: position, health, score, and network info
struct Player {
    int id;                                         // Unique player identifier
    int clientId;                                   // Network client identifier
    float x, y;                                     // Player position on screen
    int lives;                                      // Number of lives remaining
    int score;                                      // Current player score
    std::chrono::steady_clock::time_point lastShot; // Timestamp of last shot fired
    bool active;                                    // Whether player is active in game
};

// Simple structure for an enemy entity
// Contains enemy movement, health, and state information
struct Enemy {
    int id;         // Unique enemy identifier
    float x, y;     // Enemy position on screen
    float speed;    // Movement speed (pixels per second)
    int health;     // Current health points
    bool active;    // Whether enemy is active in game
};

// Simple structure for a bullet/projectile
// Contains bullet physics, damage, and lifetime information
struct Bullet {
    int id;         // Unique bullet identifier
    float x, y;     // Bullet position on screen
    float speed;    // Movement speed (pixels per second)
    int damage;     // Damage dealt to enemies
    float lifetime; // Time remaining before bullet expires
    bool active;    // Whether bullet is active in game
};

// Simple structure for a bonus/power-up
// Contains bonus type and position information
struct Bonus {
    int id;         // Unique bonus identifier
    float x, y;     // Bonus position on screen
    int type;       // Bonus type: 0 = extra life, 1 = weapon upgrade
    bool active;    // Whether bonus is active in game
};

// Structure for collision detection
// Represents a collision between two entities with overlap information
struct CollisionPair {
    int entityA, entityB;    // IDs of the two colliding entities
    float overlapX, overlapY; // Overlap distance between entities
};

// Structure for entity snapshots
// Contains all data needed to synchronize entity state with clients
struct EntitySnapshot {
    int id;         // Unique entity identifier
    int type;       // Entity type: 0=player, 1=enemy, 2=bullet, 3=bonus
    float x, y;     // Entity position
    int health;     // Current health/max health
    int spriteId;   // Sprite/asset identifier for rendering
    bool visible;   // Whether entity should be rendered
};

// Structure for complete game state snapshot
// Contains all game data to be sent to clients for synchronization
struct GameSnapshot {
    std::vector<EntitySnapshot> entities;           // All active entities in game
    std::unordered_map<int, int> playerScores;      // Player scores by client ID
    std::unordered_map<int, int> playerLives;       // Player lives by client ID
    int gameState;                                  // Game state: 0=running, 1=game_over, 2=victory
    float gameTime;                                 // Total elapsed game time
};

// Main GameState class - manages all game logic
// This class implements a simple, direct approach to game state management
// without complex ECS architecture, focusing on core game mechanics
class GameState {
public:
    // Constructor - initializes game state with default values
    GameState();

    // Destructor - cleans up resources (automatic cleanup)
    ~GameState();

    // Initialization and main game loop
    // Sets up initial game state and spawns test entities
    void init();

    // Main update function called every frame
    // Updates all entities, handles collisions, and manages game state
    void update(float deltaTime);

    // Fixed tick function called at regular intervals (60 times per second)
    // Used for periodic game logic like spawning entities
    void tick();

    // Player management functions
    // Creates a new player entity for a network client
    int createPlayer(int clientId);

    // Removes a player from the game
    void removePlayer(int clientId);

    // Gets a player by client ID (returns nullptr if not found)
    Player* getPlayer(int clientId);

    // Getters for accessing player collections
    const std::vector<Player>& getPlayers() const { return players; }

    // Input processing
    // Handles player input from network clients
    void processInput(int clientId, InputType input);

    // Game logic functions
    // Spawns new enemies at specified position
    void spawnEnemy(float x, float y);

    // Spawns new bullets with specified parameters
    void spawnBullet(float x, float y, float speed, int damage);

    // Spawns new bonuses at specified position
    void spawnBonus(float x, float y, int type);

    // Collision detection and handling
    // Detects all collisions between entities
    std::vector<CollisionPair> detectCollisions();

    // Processes all detected collisions
    void handleCollisions(const std::vector<CollisionPair>& collisions);

    // Score and lives management
    // Adds points to a player's score
    void addScore(int clientId, int points);

    // Gets current score for a player
    int getScore(int clientId) const;

    // Decreases a player's life count
    void decreaseLife(int clientId);

    // Gets current number of lives for a player
    int getLives(int clientId) const;

    // Network synchronization
    // Builds complete game snapshot for network transmission
    GameSnapshot buildSnapshot() const;

    // Sends game snapshot to all connected clients
    void sendSnapshotToClients();

    // Game state queries
    // Checks if game is over (all players dead)
    bool isGameOver() const;

    // Checks if game is won (all enemies defeated) 
    bool isVictory() const;

    // Resets game to initial state
    void resetGame();

private:
    // Simple collections for game entities
    // Direct vectors for fast iteration and simple memory management
    std::vector<Player> players;    // All active players
    std::vector<Enemy> enemies;     // All active enemies
    std::vector<Bullet> bullets;    // All active bullets
    std::vector<Bonus> bonuses;     // All active bonuses

    // ID management for unique entity identification
    int nextPlayerId;   // Next available player ID
    int nextEnemyId;    // Next available enemy ID
    int nextBulletId;   // Next available bullet ID
    int nextBonusId;    // Next available bonus ID

    // Score and lives tracking by client ID
    std::unordered_map<int, int> _scores;   // Player scores
    std::unordered_map<int, int> _lives;    // Player lives

    // Game state variables
    float gameTime;     // Total elapsed game time
    std::chrono::steady_clock::time_point lastTick; // Timestamp of last tick
    int gameState;      // Current game state (0=running, 1=game_over, 2=victory)

    // Game constants
    static constexpr float TICK_RATE = 1.0f / 60.0f;    // 60 ticks per second
    static constexpr float PLAYER_SPEED = 200.0f;       // Player movement speed
    static constexpr float BULLET_SPEED = 400.0f;       // Bullet movement speed
    static constexpr float SHOT_COOLDOWN = 0.2f;        // Minimum time between shots

    // Private update functions for each entity type
    // Called during main update loop to handle entity-specific logic
    void updatePlayers(float deltaTime);    // Update player positions and states
    void updateEnemies(float deltaTime);    // Update enemy movement and AI
    void updateBullets(float deltaTime);    // Update bullet physics and lifetime
    void updateBonuses(float deltaTime);    // Update bonus movement and collection
    void cleanupEntities();                 // Remove inactive entities

    // Utility functions
    // Checks collision between two entities at given positions
    bool checkCollision(float x1, float y1, float x2, float y2, float size = 32.0f) const;

    // Collision handlers for different entity type combinations
    void handlePlayerEnemyCollision(Player& player, Enemy& enemy);    // Player hits enemy
    void handleBulletEnemyCollision(Bullet& bullet, Enemy& enemy);    // Bullet hits enemy
    void handlePlayerBonusCollision(Player& player, Bonus& bonus);    // Player collects bonus

    // Bonus system
    void applyBonus(int playerId, int bonusType);    // Applies bonus effect to player
};
