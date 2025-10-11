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
#include <memory>
#include <functional>

// Dépendances sockets pour stocker les endpoints clients (cross-platform)
#ifdef _WIN32
    #ifndef _WIN32_WINNT
    #  define _WIN32_WINNT 0x0601
    #endif
    #ifndef WIN32_LEAN_AND_MEAN
    #  define WIN32_LEAN_AND_MEAN
    #endif
    #include <winsock2.h>
    #include <ws2tcpip.h>
    typedef int socklen_t;
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
#endif

class Engine;
class Entity;
class Server; // forward declaration du serveur UDP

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

// Reuse the network serialization snapshot structure to avoid duplicate definitions
#include "../../engine/include/network/serialisation.hpp"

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

    GameSnapshot buildSnapshot() const;

    // Game state queries
    bool isGameOver() const;

    // Checks if game is won (all enemies defeated)
    bool isVictory() const;

    void applyBonus(int playerId, int bonusType);    // Applies bonus effect to player

    // Réseau: configuration et enregistrement des clients
    void setNetworkServer(Server* server);           // Injecte le serveur réseau pour les envois
    void registerClient(const sockaddr_in& addr, socklen_t addrLen); // Mémorise un client pour diffusion
    void clearClients();
    // Retire un client spécifique (par endpoint) de la liste d'abonnés aux snapshots
    void removeClient(const sockaddr_in& addr, socklen_t addrLen);
    // Diffuse immédiatement un snapshot aux clients enregistrés
    void broadcastSnapshot();

    // Indique s'il y a des clients enregistrés pour recevoir des snapshots
    bool hasClients() const { return !_clients.empty(); }

    // Indique s'il y a au moins un joueur actif
    bool hasActivePlayers() const {
        for (const auto& p : players) {
            if (p.active) return true;
        }
        return false;
    }

private:
    // Network synchronization
    void sendSnapshotToClients();

    // ECS helpers
    void setupEngineSystems();
    void syncPlayersFromECS();
    void syncEnemiesFromECS();
    void syncProjectilesFromECS();
    void pruneEntityMaps();

    // ECS engine and mappings
    std::unique_ptr<Engine> _engine;
    bool _engineInitialized {false};
    std::unordered_map<int, std::shared_ptr<Entity>> _playerEntities;
    std::unordered_map<int, std::shared_ptr<Entity>> _enemyEntities;
    std::unordered_map<int, std::shared_ptr<Entity>> _projectileEntities;
    std::unordered_map<int, std::shared_ptr<Entity>> _bonusEntities;

    // Legacy data structures (maintained during ECS migration)
    std::vector<Player> players;
    std::vector<Enemy> enemies;
    std::vector<Bullet> bullets;
    std::vector<Bonus> bonuses;

    std::unordered_map<int, int> _scores;
    std::unordered_map<int, int> _lives;

    int nextPlayerId;
    int nextEnemyId;
    int nextBulletId;
    int nextBonusId;

    float gameTime;
    float _uptime;
    std::chrono::steady_clock::time_point lastTick;
    int gameState;

    // Réseau
    struct ClientEndpoint {
        sockaddr_in addr;
        socklen_t addrLen;
        std::chrono::steady_clock::time_point lastSeen;
    };
    std::vector<ClientEndpoint> _clients;
    Server* _netServer {nullptr}; // non-owning
    // Callback déclenché lorsqu'un client est retiré (prune ou disconnect)
    std::function<void(const sockaddr_in&)> _onClientRemoved;
    void pruneInactiveClients(float maxIdleSeconds = 5.0f);
public:
    // Marque un client comme actif récemment (mise à jour lastSeen)
    void touchClient(const sockaddr_in& addr);
    // Permet à l'appelant d'être notifié lorsqu'un client est retiré
    void setOnClientRemoved(std::function<void(const sockaddr_in&)> cb) { _onClientRemoved = std::move(cb); }
};
