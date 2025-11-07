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

// ECS engine
#include "../../engine/include/GameEngine.hpp"
#include "../../engine/include/engine/Entity.hpp"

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

// Forward déjà couverts par les includes ci-dessus
namespace rtype::network { class Server; }

/** 
 * @enum InputType
 * @brief Enumeration of all possible player input actions
 * 
 * Defines the complete set of player controls for the R-Type game.
 * Each input type corresponds to a specific player action and has
 * a unique hexadecimal value for network protocol compatibility.
 * 
 * The values are designed to match the network protocol specification
 * and ensure consistent input handling between client and server.
 */
enum class InputType {
    LEFT = 0x03,    ///< Move player ship left on the screen
    RIGHT = 0x04,   ///< Move player ship right on the screen  
    SHOOT = 0x05,   ///< Fire a projectile/bullet
    UP = 0x06,      ///< Move player ship up on the screen
    DOWN = 0x07     ///< Move player ship down on the screen
};

/**
 * @struct Player
 * @brief Represents a player entity in the R-Type game
 * 
 * Contains all essential player data including position, health, scoring,
 * and network synchronization information. Each player corresponds to
 * a connected network client.
 */
struct Player {
    int id;                                         ///< Unique player identifier (game-wide)
    int clientId;                                   ///< Network client identifier for communication
    std::string name;                               ///< Display name chosen by the player
    float x, y;                                     ///< Player position coordinates on screen
    int lives;                                      ///< Number of lives remaining (game over at 0)
    int score;                                      ///< Current accumulated score points
    std::chrono::steady_clock::time_point lastShot; ///< Timestamp of last shot (for cooldown)
    bool active;                                    ///< Whether player is active in current game
};

/**
 * @struct Enemy
 * @brief Represents an enemy entity controlled by the game logic
 * 
 * Holds all mutable attributes required to update and render enemies,
 * including position, movement speed, health, and active state flags.
 */
struct Enemy {
    int id;         ///< Unique enemy identifier (assigned sequentially)
    float x, y;     ///< Current enemy position in world coordinates
    float speed;    ///< Horizontal movement speed in pixels per second
    int health;     ///< Remaining health points before destruction
    bool active;    ///< Indicates whether the enemy is alive/active
};

/**
 * @struct Bullet
 * @brief Represents a projectile fired by players or enemies
 * 
 * Contains the minimal data required to update projectile movement,
 * lifetime, and damage resolution when colliding with other entities.
 */
struct Bullet {
    int id;         ///< Unique projectile identifier
    float x, y;     ///< Current projectile position
    float speed;    ///< Travel speed in pixels per second (positive to the right)
    int damage;     ///< Damage value applied on collision
    float lifetime; ///< Remaining lifetime (seconds) before auto-despawn
    bool active;    ///< Whether the projectile is currently active/visible
};

/**
 * @struct Bonus
 * @brief Represents a collectible power-up or bonus item
 * 
 * Tracks the bonus type and position so it can be rendered and
 * collected by players to trigger gameplay effects.
 */
struct Bonus {
    int id;         ///< Unique identifier for the bonus object
    float x, y;     ///< Spawn position of the bonus
    int type;       ///< Bonus type (0 = extra life, 1 = weapon upgrade)
    bool active;    ///< Indicates whether the bonus is currently available
};

/**
 * @struct CollisionPair
 * @brief Describes a collision event between two entities
 * 
 * Stores the identifiers of the colliding entities along with
 * overlap distances along each axis for collision resolution.
 */
struct CollisionPair {
    int entityA, entityB;    ///< Identifiers of the colliding entities
    float overlapX, overlapY; ///< Overlap distances along X/Y axes
};

// Reuse the network serialization snapshot structure to avoid duplicate definitions
#include "../../engine/include/network/serialisation.hpp"

/**
 * @struct GameSnapshot
 * @brief Complete snapshot of the current game state for networking
 * 
 * Aggregates all data sent to clients during synchronization frames,
 * including entities, score tracking, lives, and global game status.
 */
struct GameSnapshot {
    std::vector<EntitySnapshot> entities;           ///< Serialized ECS/entity data for rendering
    std::unordered_map<int, int> playerScores;      ///< Score per client ID for UI updates
    std::unordered_map<int, int> playerLives;       ///< Lives per client ID to display HUD info
    std::unordered_map<int, std::string> playerNames; ///< Display name per client ID
    int gameState;                                  ///< Global state (0=running,1=game over,2=victory)
    float gameTime;                                 ///< Accumulated simulation time in seconds
};

/**
 * @class GameState
 * @brief Central game logic manager for the R-Type server
 * 
 * Coordinates all gameplay systems including entity management, scoring,
 * collision handling, and network snapshot generation. Designed to run on
 * the authoritative server to ensure consistent multiplayer state.
 */
class GameState {
public:
    /**
     * @brief Construct a new GameState instance
     * 
     * Initializes internal containers and prepares the game state manager.
     */
    GameState();

    /**
     * @brief Destroy the GameState object
     * 
     * Performs automatic cleanup of owned resources.
     */
    ~GameState();

    /**
     * @brief Initialize game state to a clean default configuration
     * 
     * Clears existing entities, resets counters, and prepares ECS bindings.
     * Should be called before running the main server loop or after all players
     * disconnect to reset the game session.
     */
    void init();

    /**
     * @brief Reset game environment for next level while keeping connected players
     * 
     * Clears enemies, bullets, and bonuses but preserves players and their scores.
     * Used for level transitions without disconnecting players.
     */
    void resetLevel();

    /**
     * @brief Advance game simulation by a delta time step
     * 
     * Updates ECS, synchronizes entity representations, and runs periodic ticks
     * when active players are present.
     * 
     * @param deltaTime Time (seconds) elapsed since last update
     */
    void update(float deltaTime);

    /**
     * @brief Execute fixed timestep logic (e.g., spawning, difficulty scaling)
     *
     * Called internally at a fixed rate to perform deterministic game logic.
     */
    void tick();

    /**
     * @brief Create and register a new player for a network client
     * 
     * @param clientId Identifier associated with the network client
     * @param playerName Display name requested by the client (fallback applied if empty)
     * @return int Game-specific player ID
     */
    int createPlayer(int clientId, const std::string& playerName);

    /**
     * @brief Remove a player and associated entities from the game
     *
     * Cleans up the player's ECS entity, score, and lives tracking. Safe to call
     * multiple times; no-op if the player is already removed.
     *
     * @param clientId Network client identifier linked to the player
     */
    void removePlayer(int clientId);

    /**
     * @brief Retrieve player object by client identifier
     *
     * @param clientId Network client identifier to search for
     * @return Player* Pointer to player data, or nullptr if not found
     */
    Player* getPlayer(int clientId);

    /**
     * @brief Access the immutable list of players
     *
     * @return const std::vector<Player>& Reference to internal player list
     */
    const std::vector<Player>& getPlayers() const { return players; }

    /**
     * @brief Process input command from a specific player
     *
     * Applies movement or firing commands based on the input type while enforcing
     * cooldowns and screen bounds.
     *
     * @param clientId Network client identifier issuing the command
     * @param input Parsed input message
     */
    void processInput(int clientId, InputType input);

    /**
     * @brief Spawn a new enemy at the desired position
     *
     * @param x Horizontal spawn coordinate
     * @param y Vertical spawn coordinate
     */
    void spawnEnemy(float x, float y);

    /**
     * @brief Spawn a projectile with given parameters
     *
     * @param x Starting X coordinate
     * @param y Starting Y coordinate
     * @param speed Horizontal velocity (pixels/sec)
     * @param damage Damage applied on impact
     */
    void spawnBullet(float x, float y, float speed, int damage);

    /**
     * @brief Spawn a collectible bonus item
     *
     * @param x Spawn coordinate X
     * @param y Spawn coordinate Y
     * @param type Bonus type identifier
     */
    void spawnBonus(float x, float y, int type);

    // Collisions are handled by dedicated ECS systems (Collision/Health/etc.)

    /**
     * @brief Award score points to a player
     *
     * @param clientId Target player identifier
     * @param points Amount of points to add
     */
    void addScore(int clientId, int points);

    /**
     * @brief Retrieve current score for a player
     *
     * @param clientId Target player identifier
     * @return int Score value, 0 if player not tracked
     */
    int getScore(int clientId) const;

    /**
     * @brief Add score to all active players
     *
     * @param points Points to add to active players
     */
    void addScoreToActivePlayer(int points);

    /**
     * @brief Decrease life for all active players
     */
    void decreaseLifeForActivePlayer();

    /**
     * @brief Reduce player's remaining lives and handle game-over state
     *
     * @param clientId Target player identifier
     */
    void decreaseLife(int clientId);

    /**
     * @brief Query lives remaining for a player
     *
     * @param clientId Target player identifier
     * @return int Number of lives left (0 if player not tracked)
     */
    int getLives(int clientId) const;

    /**
     * @brief Build a full snapshot representing current game state
     *
     * @return GameSnapshot Serializable snapshot data for network transmission
     */
    GameSnapshot buildSnapshot() const;

    /**
     * @brief Check if the game has reached a game-over condition
     *
     * @return true if game state == 1 (game over)
     * @return false otherwise
     */
    bool isGameOver() const;

    /**
     * @brief Check if the victory condition has been met
     *
     * @return true if game state == 2 (victory)
     * @return false otherwise
     */
    bool isVictory() const;

    /**
     * @brief Apply a bonus effect to a player
     *
     * @param playerId Player to receive the bonus
     * @param bonusType Type of bonus collected
     */
    void applyBonus(int playerId, int bonusType);

    /**
     * @brief Inject the UDP server used for snapshot transmissions
     *
     * @param server Non-owning pointer to the network server instance
     */
    void setNetworkServer(rtype::network::Server* server);
    /**
     * @brief Register a client endpoint to receive periodic snapshots
     *
     * @param addr Client socket address
     * @param addrLen Length of socket address structure
     */
    void registerClient(const sockaddr_in& addr, socklen_t addrLen);

    /**
     * @brief Remove all registered snapshot recipients
     */
    void clearClients();

    /**
     * @brief Remove a specific client endpoint from the broadcast list
     *
     * @param addr Client socket address
     * @param addrLen Length of socket address structure
     */
    void removeClient(const sockaddr_in& addr, socklen_t addrLen);

    /**
     * @brief Broadcast a snapshot immediately to all registered clients
     */
    void broadcastSnapshot();

    /**
     * @brief Determine if at least one snapshot client is registered
     *
     * @return true When `_clients` vector is non-empty
     */
    bool hasClients() const { return !_clients.empty(); }

    /**
     * @brief Determine if there is at least one active player
     *
     * @return true If any player in `players` has `active == true`
     */
    bool hasActivePlayers() const {
        for (const auto& p : players) {
            if (p.active) return true;
        }
        return false;
    }

    /**
     * @brief Remove clients that have not sent any packet within the idle timeout
     */
    void pruneInactiveClients(float maxIdleSeconds = 5.0f);

private:
    /**
     * @brief Send serialized snapshots to all registered clients
     */
    void sendSnapshotToClients();

    /**
     * @brief Initialize ECS systems and ensure engine readiness
     */
    void setupEngineSystems();

    /**
     * @brief Synchronize player data from ECS back to legacy structures
     */
    void syncPlayersFromECS();

    /**
     * @brief Synchronize enemy data from ECS back to legacy structures
     */
    void syncEnemiesFromECS();

    /**
     * @brief Synchronize projectile data from ECS back to legacy structures
     */
    void syncProjectilesFromECS();

    /**
     * @brief Remove stale entity mappings when ECS entities are destroyed
     */
    void pruneEntityMaps();

    /** @name ECS engine and entity mappings */
    ///@{
    std::unique_ptr<GameEngine> _engine;                ///< Owning ECS game engine instance
    bool _engineInitialized {false};                    ///< Tracks ECS initialization state
    std::unordered_map<int, Entity> _playerEntities;    ///< Mapping from player IDs to ECS entities
    std::unordered_map<int, Entity> _enemyEntities;     ///< Mapping from enemy IDs to ECS entities
    std::unordered_map<int, Entity> _projectileEntities;///< Mapping from bullet IDs to ECS entities
    std::unordered_map<int, Entity> _bonusEntities;     ///< Mapping from bonus IDs to ECS entities
    // Mapping from bullet id -> owner clientId (set when missile factory creates a projectile)
    std::unordered_map<int, int> _projectileOwners;
    ///@}

    /** @name Legacy collections maintained during ECS migration */
    ///@{
    std::vector<Player> players;    ///< Legacy player storage (pending ECS migration)
    std::vector<Enemy> enemies;     ///< Legacy enemy storage
    std::vector<Bullet> bullets;    ///< Legacy projectile storage
    std::vector<Bonus> bonuses;     ///< Legacy bonus storage
    ///@}

    std::unordered_map<int, int> _scores; ///< Score per player ID
    std::unordered_map<int, int> _lives;  ///< Lives per player ID
    std::unordered_map<int, std::string> _playerNames; ///< Display name per player ID

    int nextPlayerId; ///< Next unique player identifier to assign
    int nextEnemyId;  ///< Next unique enemy identifier to assign
    int nextBulletId; ///< Next unique bullet identifier to assign
    int nextBonusId;  ///< Next unique bonus identifier to assign

    float gameTime;   ///< Accumulated game time in seconds
    float _uptime;    ///< Server uptime tracking (seconds)
    float _victoryTime; ///< Time since victory was achieved (for next level transition)
    std::chrono::steady_clock::time_point lastTick; ///< Timestamp of last fixed tick
    int gameState;    ///< Current global game state flag

    /** @name Networking state */
    ///@{
    struct ClientEndpoint {
        sockaddr_in addr;                               ///< Client socket address
        socklen_t addrLen;                              ///< Size of socket address
        std::chrono::steady_clock::time_point lastSeen; ///< Last activity timestamp
    };
    std::vector<ClientEndpoint> _clients; ///< Registered snapshot recipients
    rtype::network::Server* _netServer {nullptr};          ///< Non-owning pointer to UDP server
    std::function<void(const sockaddr_in&)> _onClientRemoved; ///< Callback on endpoint removal

    /**
     * @brief Remove endpoints that have been inactive beyond the timeout
     *
     * @param maxIdleSeconds Inactivity threshold before pruning
     */
    ///@}
public:
    /**
     * @brief Mark a client endpoint as recently active
     *
     * Updates the `lastSeen` timestamp used by the inactivity pruning logic.
     *
     * @param addr Client socket address to refresh
     */
    void touchClient(const sockaddr_in& addr);

    /**
     * @brief Register a callback invoked when a client endpoint is removed
     *
     * The callback receives the socket address of the removed client and can
     * be used to trigger cleanup (e.g., removing associated players).
     *
     * @param cb Callable executed upon client removal
     */
    void setOnClientRemoved(std::function<void(const sockaddr_in&)> cb) { _onClientRemoved = std::move(cb); }
};
