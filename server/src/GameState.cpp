/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** GameStateSimple.cpp - Pure game logic implementation
**
** This file contains the GameState class implementation with simple,
** direct game logic without Entity Component System (ECS) architecture.
** It manages all game entities (players, enemies, bullets, bonuses) using
** simple vectors and direct function calls for maximum clarity and performance.
**
** Key features implemented:
** - Player movement and input handling
** - Enemy spawning and AI movement
** - Bullet physics and collision detection
** - Bonus system with power-ups
** - Score and lives management
** - Network snapshot generation
** - Collision detection and response
** - Entity lifecycle management
*/

#include "../include/GameState.hpp"
#include "../../engine/include/network/Server.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <cstdlib>  // For rand() and srand()
#include <memory>

#include "../../engine/include/engine/Engine.hpp"
#include "../../engine/include/engine/EntityFactory.hpp"
#include "../../engine/include/components/VelocityComponent.hpp"
#include "../../engine/include/components/DamageComponent.hpp"
#include "../../engine/include/components/PositionComponent.hpp"
#include "../../engine/include/components/HealthComponent.hpp"
#include "../../engine/include/components/TagComponent.hpp"
#include "../../engine/include/components/SpriteComponent.hpp"
#include "../../engine/include/systems/InputSystem.hpp"
#include "../../engine/include/systems/PhysicsSystem.hpp"
#include "../../engine/include/systems/CollisionSystem.hpp"
#include "../../engine/include/systems/HealthSystem.hpp"
#include "../../engine/include/systems/CleanupSystem.hpp"
#include "../../engine/include/systems/AnimationSystem.hpp"
#define TICK_RATE 1.0f / 60.0f
#define MAX_ENTITIES 1000
#define MAX_PLAYERS 10
#define MAX_ENEMIES 100
#define MAX_BULLETS 200
#define MAX_BONUSES 20
#define PLAYER_SPEED 200.0f
#define SHOT_COOLDOWN 0.25f
#define BULLET_SPEED 500.0f
// GameState constructor
// Initializes all game state variables and reserves memory for optimal performance
GameState::GameState()
    : _engine(std::make_unique<Engine>())
    , _engineInitialized(false)
    , nextPlayerId(1)
    , nextEnemyId(1)
    , nextBulletId(1)
    , nextBonusId(1)
    , gameTime(0.0f)
    , _uptime(0.0f)
    , lastTick(std::chrono::steady_clock::now())
    , gameState(0)
{
    // Reserve memory for collections to avoid frequent reallocations during gameplay
    // These initial sizes are based on typical game session requirements
    players.reserve(10);    // Support for up to 10 players
    enemies.reserve(100);   // Support for up to 100 enemies
    bullets.reserve(200);   // Support for up to 200 bullets (high frequency shooting)
    bonuses.reserve(20);    // Support for up to 20 bonuses

    setupEngineSystems();
}

// Set up all required engine systems for the ECS engine.
// This function initializes the engine with the necessary systems for game logic.
void GameState::setupEngineSystems()
{
    if (!_engine)
        _engine = std::make_unique<Engine>();

    // Remove any existing systems to avoid duplicates.
    _engine->clearSystems();

    // Add core systems for input, physics, collision, health, and cleanup.
    _engine->addSystem(std::make_shared<InputSystem>());
    _engine->addSystem(std::make_shared<PhysicsSystem>());
    _engine->addSystem(std::make_shared<CollisionSystem>());
    _engine->addSystem(std::make_shared<HealthSystem>());
    _engine->addSystem(std::make_shared<CleanupSystem>());
    // Anime les sprites côté logique (utile si le client souhaite synchroniser l'état visuel)
    _engine->addSystem(std::make_shared<AnimationSystem>());

    // Mark engine as initialized.
    _engineInitialized = true;
}

// Synchronize player data from ECS entities to legacy Player structs.
// Updates position and active status for each player.
void GameState::syncPlayersFromECS()
{
    for (auto& [playerId, entity] : _playerEntities) {
        if (!entity)
            continue;
        auto pos = entity->getComponent<PositionComponent>();
        if (!pos)
            continue;

        // Find matching Player struct and update its data.
        if (auto it = std::find_if(players.begin(), players.end(), [playerId](const Player& p) { return p.id == playerId; }); it != players.end()) {
            it->x = pos->x;
            it->y = pos->y;
            it->active = !entity->isMarkedForRemoval();
        }
    }
}

// Synchronize enemy data from ECS entities to legacy Enemy structs.
// Updates position, health, and active status for each enemy.
void GameState::syncEnemiesFromECS()
{
    for (auto& [enemyId, entity] : _enemyEntities) {
        if (!entity)
            continue;

        auto pos = entity->getComponent<PositionComponent>();
        auto health = entity->getComponent<HealthComponent>();
        if (!pos)
            continue;

        // Find matching Enemy struct and update its data.
        auto it = std::find_if(enemies.begin(), enemies.end(), [enemyId](const Enemy& e) { return e.id == enemyId; });
        if (it != enemies.end()) {
            it->x = pos->x;
            it->y = pos->y;
            if (health)
                it->health = health->health;
            it->active = !entity->isMarkedForRemoval();
        }
    }
}

// Synchronize projectile data from ECS entities to legacy Bullet structs.
// Updates position and active status for each bullet.
void GameState::syncProjectilesFromECS()
{
    for (auto& [bulletId, entity] : _projectileEntities) {
        if (!entity)
            continue;
        auto pos = entity->getComponent<PositionComponent>();
        if (!pos)
            continue;

        // Find matching Bullet struct and update its data.
        auto it = std::find_if(bullets.begin(), bullets.end(), [bulletId](const Bullet& b) { return b.id == bulletId; });
        if (it != bullets.end()) {
            it->x = pos->x;
            it->y = pos->y;
            it->active = !entity->isMarkedForRemoval();
        }
    }
}

// Remove entities from internal maps if they are marked for removal or invalid.
// This keeps entity maps in sync with the ECS engine and prevents memory leaks.
void GameState::pruneEntityMaps()
{
    // Lambda to prune a map by erasing entities that are removed or null.
    auto prune = [](auto& map) {
        for (auto it = map.begin(); it != map.end(); ) {
            if (!it->second || it->second->isMarkedForRemoval())
                it = map.erase(it);
            else
                ++it;
        }
    };

    prune(_playerEntities);
    prune(_enemyEntities);
    prune(_projectileEntities);
    prune(_bonusEntities);
}

// GameState destructor
// Automatic cleanup is handled by RAII (Resource Acquisition Is Initialization)
GameState::~GameState() {
    // No manual cleanup needed - vectors and maps clean up automatically
    // All resources are managed by the standard library containers
}

// Initialize game state
// Sets up the initial game world with default values and spawns test entities
void GameState::init() {
    // Log de debug réduit; la logique complète ne démarre que quand un joueur est présent
    std::cout << "[GameState] Initializing game (idle until players connect)..." << std::endl;

    if (!_engine) {
        _engine = std::make_unique<Engine>();
        _engineInitialized = false;
    }
    if (!_engineInitialized) {
        setupEngineSystems();
    }

    _playerEntities.clear();
    _enemyEntities.clear();
    _projectileEntities.clear();
    _bonusEntities.clear();

    // Reset all game state variables to initial values
    gameTime = 0.0f;                    // Reset elapsed time
    gameState = 0;                      // Set game state to running (0 = running)
    players.clear();                    // Remove all existing players
    enemies.clear();                    // Remove all existing enemies
    bullets.clear();                    // Remove all existing bullets
    bonuses.clear();                    // Remove all existing bonuses

    // Clear score and lives tracking
    _scores.clear();                    // Clear player scores
    _lives.clear();                     // Clear player lives

    // Reset ID counters for new game session
    nextPlayerId = 1;                   // Reset player ID counter
    nextEnemyId = 1;                    // Reset enemy ID counter
    nextBulletId = 1;                   // Reset bullet ID counter
    nextBonusId = 1;                    // Reset bonus ID counter

    // Ne plus spawner automatiquement des entités au démarrage.
    // La boucle de tick s'activera quand un joueur sera présent.
    std::cout << "[GameState] Game initialized (no auto-spawn)" << std::endl;
}

// Main game update function
// Called every frame to update all game entities and handle game logic
void GameState::update(float deltaTime) {
    // Accumulate total game time for time-based calculations
    gameTime += deltaTime;

    if (_engine) {
        _engine->update(deltaTime);
        syncPlayersFromECS();
        syncEnemiesFromECS();
        syncProjectilesFromECS();
        pruneEntityMaps();
    } else {
        // Fallback legacy update if engine not ready
        // updatePlayers(deltaTime);
        // updateEnemies(deltaTime);
        // updateBullets(deltaTime);
        // updateBonuses(deltaTime);
        auto collisions = detectCollisions();
        handleCollisions(collisions);
        // cleanupEntities();
    }

    // Fixed tick system for consistent game logic timing
    // Ensures game logic runs at consistent intervals regardless of frame rate
    auto now = std::chrono::steady_clock::now();
    if (std::chrono::duration<float>(now - lastTick).count() >= TICK_RATE) {
        tick();                         // Execute periodic game logic
        lastTick = now;                 // Update last tick timestamp
    }
}

// Fixed tick function for periodic game logic
// Called at regular intervals (60 times per second) for consistent gameplay
void GameState::tick() {
    // Ne rien faire tant qu'aucun joueur actif n'est présent
    if (!hasActivePlayers()) {
        return;
    }
    // Periodic game logic goes here
    // Examples: spawning new enemies, updating difficulty, etc.
    // Currently empty but available for future game logic expansion

    // Example implementations:
    // spawnEnemyWave();           // Spawn enemies in waves
    // updateDifficulty();         // Increase game difficulty
    // generateRandomBonus();      // Spawn random power-ups
    // updateScoreMultipliers();   // Adjust scoring system
    // triggerSpecialEvents();     // Boss fights, etc.

    // 1. SPAWN ENEMIES IN WAVES
    static int tickCounter = 0;
    tickCounter++;

    // Every 3 seconds (180 ticks), spawn a wave of enemies
    if (tickCounter % 180 == 0) {
        // Spawn 3-5 enemies in different positions
        int enemyCount = 3 + (rand() % 3); // 3 to 5 enemies
        for (int i = 0; i < enemyCount; i++) {
            float x = 850.0f + (i * 100); // Right side of screen
            float y = 50.0f + (rand() % 500); // Random height
            spawnEnemy(x, y);
        }
        std::cout << "[GameState] Enemy wave spawned: " << enemyCount << " enemies" << std::endl;
    }

    // 2. INCREASE DIFFICULTY OVER TIME
    static float difficultyTimer = 0.0f;
    difficultyTimer += TICK_RATE;

    // Every 30 seconds, increase enemy speed
    if (difficultyTimer >= 30.0f) {
        // Find all enemies and increase their speed
        for (auto& enemy : enemies) {
            if (enemy.active) {
                enemy.speed += 10.0f; // Increase speed by 10 pixels/sec
            }
        }
        difficultyTimer = 0.0f;
        std::cout << "[GameState] Difficulty increased! Enemy speed up" << std::endl;
    }

    // 3. RANDOM BONUS SPAWNING
    // 5% chance per tick to spawn a bonus
    if (rand() % 100 < 5) {
        float x = 400.0f + (rand() % 200); // Random X position
        float y = 50;                   // Top of screen
        int bonusType = rand() % 2;     // 0 = life, 1 = weapon upgrade
        spawnBonus(x, y, bonusType);
        // log conservé
    }

    // 4. SCORE MULTIPLIER SYSTEM
    static int comboCounter = 0;
    static float comboTimer = 0.0f;

    // Update combo timer
    if (comboTimer > 0) {
        comboTimer -= TICK_RATE;
        if (comboTimer <= 0) {
            comboCounter = 0; // Reset combo
            std::cout << "[GameState] Combo lost!" << std::endl;
        }
    }

    // TODO: Implement combo system
    // - Increase combo when player kills enemies quickly
    // - Apply score multiplier based on combo
    // - Visual feedback for active combos
    (void)comboCounter; // Suppress unused variable warning for now

    // 5. SPECIAL EVENTS (every 2 minutes)
    static float eventTimer = 0.0f;
    eventTimer += TICK_RATE;

    if (eventTimer >= 120.0f) { // 2 minutes
        // Boss event: spawn multiple enemies at once
        for (int i = 0; i < 10; i++) {
            float x = 900.0f + (i * 50);
            float y = 100.0f + (i * 40) % 400;
            spawnEnemy(x, y);
        }
        std::cout << "[GameState] BOSS EVENT TRIGGERED!" << std::endl;
        eventTimer = 0.0f;
    }
}

// Create a new player entity
// Called when a new client connects to the game server
int GameState::createPlayer(int clientId) {
    // Create new player with default starting values
    Player player;                      // Create player instance
    player.id = nextPlayerId++;         // Assign unique ID and increment counter
    player.clientId = clientId;         // Link to network client
    player.x = 100;                     // Starting X position (left side of screen)
    player.y = 300;                     // Starting Y position (center of screen)
    player.lives = 3;                   // Start with 3 lives
    player.score = 0;                   // Start with 0 score
    player.active = true;               // Player is active and alive

    // Add player to active players collection
    players.push_back(player);

    // Create ECS player entity and register it with the engine
    if (_engine) {
        auto ecsPlayer = EntityFactory::createPlayer(player.x, player.y);
        _engine->addEntity(ecsPlayer);
        _playerEntities[player.id] = ecsPlayer;
    }

    // Initialize score and lives tracking for this client
    _scores[clientId] = 0;              // Initialize score tracking
    _lives[clientId] = 3;               // Initialize lives tracking

    // Log player creation for debugging
    std::cout << "[GameState] Player created for client " << clientId
              << " (Player ID: " << player.id << ")" << std::endl;

    return player.id;                   // Return the new player's ID
}

// Remove a player from the game
// Called when a client disconnects or player dies
void GameState::removePlayer(int clientId) {
    // Find player by client ID using lambda function
    auto it = std::find_if(players.begin(), players.end(),
        [clientId](const Player& p) { return p.clientId == clientId; });

    // If player found, remove them from the collection
    if (it != players.end()) {
        std::cout << "[GameState] Removing player " << clientId << std::endl;

        if (auto entityIt = _playerEntities.find(it->id); entityIt != _playerEntities.end()) {
            if (entityIt->second)
                entityIt->second->markForRemoval();
            _playerEntities.erase(entityIt);
        }

        players.erase(it);              // Remove player from vector
    }
    // Note: Score and lives tracking will be cleaned up by cleanupEntities()
}

// Get player by client ID
// Returns pointer to player or nullptr if not found
Player* GameState::getPlayer(int clientId) {
    // Search for player using lambda function
    auto it = std::find_if(players.begin(), players.end(),
        [clientId](const Player& p) { return p.clientId == clientId; });

    // Return pointer to player if found, nullptr otherwise
    return (it != players.end()) ? &(*it) : nullptr;
}

// Process player input from network client
// Handles movement and shooting inputs with proper validation
void GameState::processInput(int clientId, InputType input) {
    // Get player reference for input processing
    Player* player = getPlayer(clientId);

    // Validate player exists and is active
    if (!player || !player->active) return;

    // Calculate time since last shot for cooldown enforcement
    auto now = std::chrono::steady_clock::now();
    float timeSinceLastShot = std::chrono::duration<float>(now - player->lastShot).count();

    // Process input based on type
    switch (input) {
        case InputType::LEFT:
            // Move player left with fixed frame-rate independent speed
            player->x -= PLAYER_SPEED * 0.016f; // 0.016f ≈ 1/60 for 60 FPS
            break;

        case InputType::RIGHT:
            // Move player right with fixed frame-rate independent speed
            player->x += PLAYER_SPEED * 0.016f;
            break;

        case InputType::UP:
            // Move player up with fixed frame-rate independent speed
            player->y -= PLAYER_SPEED * 0.016f;
            break;

        case InputType::DOWN:
            // Move player down with fixed frame-rate independent speed
            player->y += PLAYER_SPEED * 0.016f;
            break;

        case InputType::SHOOT:
            // Check if enough time has passed since last shot (cooldown)
            if (timeSinceLastShot >= SHOT_COOLDOWN) {
                // Create new bullet at player's position
                spawnBullet(player->x + 50, player->y + 20, BULLET_SPEED, 1);

                // Update last shot timestamp
                player->lastShot = now;

                // Log shooting action for debugging
                std::cout << "[GameState] Player " << clientId << " fired!" << std::endl;
            }
            break;
    }

    // Keep player within screen boundaries
    // Define screen dimensions (should match client viewport)
    const float SCREEN_WIDTH = 1920;
    const float SCREEN_HEIGHT = 1080;

    // Horizontal boundary checking
    if (player->x < 0) player->x = 0;                           // Left boundary
    if (player->x > SCREEN_WIDTH - 32) player->x = SCREEN_WIDTH - 32; // Right boundary

    // Vertical boundary checking
    if (player->y < 0) player->y = 0;                           // Top boundary
    if (player->y > SCREEN_HEIGHT - 32) player->y = SCREEN_HEIGHT - 32; // Bottom boundary
}

// Spawn a new enemy at specified position
// Creates enemy with default movement and health values
void GameState::spawnEnemy(float x, float y) {
    if (!hasActivePlayers()) return; // pas de spawn tant qu'il n'y a pas de joueur
    // Create new enemy instance
    Enemy enemy;
    enemy.id = nextEnemyId++;           // Assign unique ID
    enemy.x = x;                        // Set spawn position X
    enemy.y = y;                        // Set spawn position Y
    enemy.speed = 50.0f;                // Set movement speed (leftward)
    enemy.health = 1;                   // Set initial health
    enemy.active = true;                // Mark as active

    // Add enemy to active enemies collection
    enemies.push_back(enemy);

    if (_engine) {
        auto ecsEnemy = EntityFactory::createEnemy(x, y);
        // Adapter la vitesse ECS à la vitesse gameplay actuelle
        if (auto vel = ecsEnemy->getComponent<VelocityComponent>()) {
            vel->vx = -enemy.speed;
            vel->vy = 0.f;
        }
        _engine->addEntity(ecsEnemy);
        _enemyEntities[enemy.id] = ecsEnemy;
    }

    // Log enemy spawn for debugging
    std::cout << "[GameState] Enemy spawned (ID: " << enemy.id << ")" << std::endl;
}

// Spawn a new bullet with specified parameters
// Creates bullet with custom speed and damage values
void GameState::spawnBullet(float x, float y, float speed, int damage) {
    if (!hasActivePlayers()) return;
    // Create new bullet instance
    Bullet bullet;
    bullet.id = nextBulletId++;         // Assign unique ID
    bullet.x = x;                       // Set spawn position X
    bullet.y = y;                       // Set spawn position Y
    bullet.speed = speed;               // Set movement speed
    bullet.damage = damage;             // Set damage value
    bullet.lifetime = 5.0f;             // Set lifetime (5 seconds)
    bullet.active = true;               // Mark as active

    // Add bullet to active bullets collection
    bullets.push_back(bullet);

    if (_engine) {
        auto ecsProjectile = EntityFactory::createMissile(x, y, speed, 0.f);
        if (auto dmg = ecsProjectile->getComponent<DamageComponent>())
            dmg->damage = damage;
        _engine->addEntity(ecsProjectile);
        _projectileEntities[bullet.id] = ecsProjectile;
    }

    // Log bullet spawn for debugging
    std::cout << "[GameState] Bullet spawned (ID: " << bullet.id << ")" << std::endl;
}

// Spawn a new bonus at specified position
// Creates bonus with specified type (0=extra life, 1=weapon upgrade)
void GameState::spawnBonus(float x, float y, int type) {
    if (!hasActivePlayers()) return;
    // Create new bonus instance
    Bonus bonus;
    bonus.id = nextBonusId++;           // Assign unique ID
    bonus.x = x;                        // Set spawn position X
    bonus.y = y;                        // Set spawn position Y
    bonus.type = type;                  // Set bonus type
    bonus.active = true;                // Mark as active

    // Add bonus to active bonuses collection
    bonuses.push_back(bonus);

    // Log bonus spawn for debugging
    std::cout << "[GameState] Bonus spawned (ID: " << bonus.id
              << ", Type: " << type << ")" << std::endl;
}

// Update all active players
// Currently players are updated only through input processing
// void GameState::updatePlayers(float deltaTime) {
    // Player updates are handled directly in processInput()
    // This function is reserved for future player-specific logic
    // such as passive effects, animations, or AI behaviors

    // TODO: Add player-specific update logic here
    // - Apply passive effects (healing, damage over time)
    // - Update animations and visual effects
    // - Handle AI for non-player entities
    // (void)deltaTime; // Suppress unused parameter warning for now
// }

// Update all active enemies
// Handles enemy movement and boundary checking
// void GameState::updateEnemies(float deltaTime) {
//     // Iterate through all enemies and update their state
//     for (auto& enemy : enemies) {
//         // Skip inactive enemies (optimization)
//         if (!enemy.active) continue;

//         // Simple AI movement: move left at constant speed
//         // This creates basic left-to-right scrolling shooter behavior
//         enemy.x -= enemy.speed * deltaTime;

//         // Remove enemies that have moved off-screen
//         // This prevents memory leaks and improves performance
//         if (enemy.x < -50) {            // -50 allows for off-screen cleanup buffer
//             enemy.active = false;       // Mark for cleanup
//         }
//     }
// }

// Update all active bullets
// Handles bullet movement, lifetime, and boundary checking
// void GameState::updateBullets(float deltaTime) {
//     // Iterate through all bullets and update their state
//     for (auto& bullet : bullets) {
//         // Skip inactive bullets (optimization)
//         if (!bullet.active) continue;

//         // Move bullet to the right at constant speed
//         // Bullets move faster than enemies for dynamic gameplay
//         bullet.x += bullet.speed * deltaTime;

//         // Decrease bullet lifetime
//         bullet.lifetime -= deltaTime;

//         // Remove bullets that are off-screen or expired
//         // This prevents memory leaks and improves performance
//         if (bullet.x > 850 || bullet.lifetime <= 0) { // 850 allows for off-screen buffer
//             bullet.active = false;      // Mark for cleanup
//         }
//     }
// }

// // Update all active bonuses
// // Handles bonus movement and boundary checking
// void GameState::updateBonuses(float deltaTime) {
//     // Iterate through all bonuses and update their state
//     for (auto& bonus : bonuses) {
//         // Skip inactive bonuses (optimization)
//         if (!bonus.active) continue;

//         // Move bonus downward at constant speed
//         // This creates collectible items that fall from the top
//         bonus.y += 30.0f * deltaTime;

//         // Remove bonuses that have moved off-screen
//         // This prevents memory leaks and improves performance
//         if (bonus.y > 650) {            // 650 allows for off-screen buffer
//             bonus.active = false;       // Mark for cleanup
//         }
//     }
// }

// // Clean up inactive entities
// // Removes all entities marked as inactive to free memory
// void GameState::cleanupEntities() {
//     // Remove inactive enemies using erase-remove idiom
//     // This is the most efficient way to remove elements from a vector
//     enemies.erase(
//         std::remove_if(enemies.begin(), enemies.end(),
//             [](const Enemy& e) { return !e.active; }),  // Lambda to identify inactive enemies
//         enemies.end()                                   // Erase up to end of valid range
//     );

//     // Remove inactive bullets using erase-remove idiom
//     bullets.erase(
//         std::remove_if(bullets.begin(), bullets.end(),
//             [](const Bullet& b) { return !b.active; }), // Lambda to identify inactive bullets
//         bullets.end()                                   // Erase up to end of valid range
//     );

//     // Remove inactive bonuses using erase-remove idiom
//     bonuses.erase(
//         std::remove_if(bonuses.begin(), bonuses.end(),
//             [](const Bonus& b) { return !b.active; }),  // Lambda to identify inactive bonuses
//         bonuses.end()                                   // Erase up to end of valid range
//     );
// }

std::vector<CollisionPair> GameState::detectCollisions() {
    // TODO (ECS migration): gérer les collisions via CollisionSystem & composants.
    return {};
}

// Handle all detected collisions
// Processes collision responses based on entity types involved
void GameState::handleCollisions(const std::vector<CollisionPair>& collisions) {
    (void)collisions;
}

// Check collision between two entities at given positions
// Uses simple bounding box collision detection with configurable size
// bool GameState::checkCollision(float x1, float y1, float x2, float y2, float size) const {
//     // Calculate absolute differences in position
//     float deltaX = std::abs(x1 - x2);
//     float deltaY = std::abs(y1 - y2);

//     // Check if entities overlap within collision size
//     // This implements Axis-Aligned Bounding Box (AABB) collision detection
//     return (deltaX < size) && (deltaY < size);
// }

// // Handle player-enemy collision
// // Results in player taking damage and enemy being destroyed
// void GameState::handlePlayerEnemyCollision(Player& player, Enemy& enemy) {
//     // Validate player has a valid client ID
//     if (!player.clientId) return;

//     // Player takes damage (loses a life)
//     decreaseLife(player.clientId);

//     // Enemy is destroyed on contact
//     enemy.active = false;

//     // Log collision for debugging
//     std::cout << "[GameState] Player-Enemy collision detected!" << std::endl;
// }

// Handle bullet-enemy collision
// Results in enemy taking damage and bullet being destroyed
// void GameState::handleBulletEnemyCollision(Bullet& bullet, Enemy& enemy) {
//     // Enemy takes damage from bullet
//     enemy.health -= bullet.damage;

//     // Bullet is destroyed on impact
//     bullet.active = false;

//     // Check if enemy is destroyed
//     if (enemy.health <= 0) {
//         enemy.active = false;           // Mark enemy for cleanup

//         // TODO: Track which player fired this bullet for score attribution
//         // Currently score attribution is not implemented
//         std::cout << "[GameState] Enemy destroyed by bullet!" << std::endl;
//     }
// }

// Handle player-bonus collision
// Results in player collecting bonus and bonus being destroyed
// void GameState::handlePlayerBonusCollision(Player& player, Bonus& bonus) {
//     // Validate player has a valid client ID
//     if (!player.clientId) return;

//     // Apply bonus effect to player
//     applyBonus(player.clientId, bonus.type);

//     // Bonus is collected and destroyed
//     bonus.active = false;

//     // Log bonus collection for debugging
//     std::cout << "[GameState] Bonus collected by player!" << std::endl;
// }

// Add points to a player's score
// Updates both internal tracking and player object
void GameState::addScore(int clientId, int points) {
    // Add points to score tracking
    _scores[clientId] += points;

    // Log score update for debugging
    std::cout << "[GameState] Client " << clientId
              << " score: " << _scores[clientId] << std::endl;
}

// Get current score for a player
// Returns 0 if player not found
int GameState::getScore(int clientId) const {
    // Find player score in tracking map
    auto it = _scores.find(clientId);

    // Return score if found, 0 otherwise
    return (it != _scores.end()) ? it->second : 0;
}

// Decrease a player's life count
// Handles game over condition when lives reach zero
void GameState::decreaseLife(int clientId) {
    // Check if player has lives remaining
    if (_lives[clientId] > 0) {
        // Decrement life count
        _lives[clientId]--;

        // Log remaining lives for debugging
        std::cout << "[GameState] Client " << clientId
                  << " lives remaining: " << _lives[clientId] << std::endl;

        // Check for game over condition
        if (_lives[clientId] <= 0) {
            std::cout << "[GameState] Client " << clientId << " GAME OVER!" << std::endl;
            gameState = 1;              // Set game state to game over
        }
    }
}

// Get current number of lives for a player
// Returns 0 if player not found
int GameState::getLives(int clientId) const {
    // Find player lives in tracking map
    auto it = _lives.find(clientId);

    // Return lives if found, 0 otherwise
    return (it != _lives.end()) ? it->second : 0;
}

// Apply bonus effect to player
// Handles different bonus types with specific effects
// void GameState::applyBonus(int playerId, int bonusType) {
//     switch (bonusType) {
//         case 0: // Extra life bonus
//             _lives[playerId]++;         // Grant extra life
//             std::cout << "[GameState] Player " << playerId
//                       << " gained an extra life!" << std::endl;
//             break;

//         case 1: // Weapon upgrade bonus
//             // TODO: Implement weapon upgrade logic
//             // This could include faster shooting, more damage, etc.
//             std::cout << "[GameState] Player " << playerId
//                       << " weapon upgraded!" << std::endl;
//             break;

//         default: // Unknown bonus type
//             std::cout << "[GameState] Unknown bonus type applied: " << bonusType << std::endl;
//             break;
//     }
// }

// Build complete game snapshot for network transmission
// Serializes all game state data for client synchronization
GameSnapshot GameState::buildSnapshot() const {
    GameSnapshot snapshot;
    snapshot.gameTime = _uptime;
    snapshot.gameState = gameState;

    if (false) {
        // TODO: Réactiver la sérialisation ECS lorsque Entity exposera un identifiant stable.
    } else {
        // Fallback legacy snapshot building
        for (const auto& player : players) {
            if (!player.active)
                continue;
            EntitySnapshot entitySnap{};
            entitySnap.id = player.id;
            entitySnap.type = 0;
            entitySnap.x = player.x;
            entitySnap.y = player.y;
            entitySnap.health = player.lives;
            entitySnap.spriteId = 1;
            entitySnap.visible = player.active;
            snapshot.entities.push_back(entitySnap);
            snapshot.playerScores[player.clientId] = player.score;
            snapshot.playerLives[player.clientId] = player.lives;
        }

        for (const auto& enemy : enemies) {
            if (!enemy.active)
                continue;
            EntitySnapshot entitySnap{};
            entitySnap.id = enemy.id;
            entitySnap.type = 1;
            entitySnap.x = enemy.x;
            entitySnap.y = enemy.y;
            entitySnap.health = enemy.health;
            entitySnap.spriteId = 2;
            entitySnap.visible = enemy.active;
            snapshot.entities.push_back(entitySnap);
        }

        for (const auto& bullet : bullets) {
            if (!bullet.active)
                continue;
            EntitySnapshot entitySnap{};
            entitySnap.id = bullet.id;
            entitySnap.type = 2;
            entitySnap.x = bullet.x;
            entitySnap.y = bullet.y;
            entitySnap.health = 1;
            entitySnap.spriteId = 3;
            entitySnap.visible = bullet.active;
            snapshot.entities.push_back(entitySnap);
        }

        for (const auto& bonus : bonuses) {
            if (!bonus.active)
                continue;
            EntitySnapshot entitySnap{};
            entitySnap.id = bonus.id;
            entitySnap.type = 3;
            entitySnap.x = bonus.x;
            entitySnap.y = bonus.y;
            entitySnap.health = 1;
            entitySnap.spriteId = 4 + bonus.type;
            entitySnap.visible = bonus.active;
            snapshot.entities.push_back(entitySnap);
        }
    }

    return snapshot;
}

// Send game snapshot to all connected clients
// Currently logs snapshot info (network implementation TODO)
void GameState::sendSnapshotToClients() {
    // Ne rien envoyer si aucun serveur ou aucun client n'est prêt
    if (_netServer == nullptr) {
        return; // mode hors-ligne: pas d'envoi, pas de log bruyant
    }
    // Purge des endpoints inactifs
    pruneInactiveClients(5.0f);
    if (_clients.empty()) {
        return; // aucune cible -> aucun snapshot envoyé
    }

    // Construire le snapshot logique, convertir en message réseau, et diffuser
    GameSnapshot snapshot = buildSnapshot();
    SnapshotMsg netSnap;
    netSnap.entities = snapshot.entities;
    netSnap.entityCount = static_cast<uint8_t>(std::min<std::size_t>(netSnap.entities.size(), 255));

    for (const auto& c : _clients) {
        // Envoi unicast à chaque client enregistré
        _netServer->sendSnapshot(const_cast<sockaddr_in&>(c.addr), c.addrLen, netSnap);
    }
}

void GameState::setNetworkServer(Server* server) {
    _netServer = server; // non-owning, durée de vie gérée ailleurs
}

void GameState::registerClient(const sockaddr_in& addr, socklen_t addrLen) {
    // Évite les doublons naïvement; on pourrait affiner avec comparaison complète
    auto it = std::find_if(_clients.begin(), _clients.end(), [&](const ClientEndpoint& c) {
        return c.addr.sin_addr.s_addr == addr.sin_addr.s_addr && c.addr.sin_port == addr.sin_port;
    });
    if (it == _clients.end()) {
        _clients.push_back(ClientEndpoint{addr, addrLen, std::chrono::steady_clock::now()});
        std::cout << "[GameState] Client enregistré pour snapshots: "
                  << inet_ntoa(addr.sin_addr) << ":" << ntohs(addr.sin_port) << std::endl;
    }
}

void GameState::clearClients() {
    _clients.clear();
}

void GameState::broadcastSnapshot() {
    sendSnapshotToClients();
}

void GameState::removeClient(const sockaddr_in& addr, socklen_t addrLen) {
    (void)addrLen;
    auto oldSize = _clients.size();
    _clients.erase(std::remove_if(_clients.begin(), _clients.end(), [&](const ClientEndpoint& c) {
        return c.addr.sin_addr.s_addr == addr.sin_addr.s_addr && c.addr.sin_port == addr.sin_port;
    }), _clients.end());
    if (_onClientRemoved && _clients.size() != oldSize) {
        _onClientRemoved(addr);
    }
}

void GameState::touchClient(const sockaddr_in& addr) {
    for (auto& c : _clients) {
        if (c.addr.sin_addr.s_addr == addr.sin_addr.s_addr && c.addr.sin_port == addr.sin_port) {
            c.lastSeen = std::chrono::steady_clock::now();
            break;
        }
    }
}

void GameState::pruneInactiveClients(float maxIdleSeconds) {
    const auto now = std::chrono::steady_clock::now();
    for (auto it = _clients.begin(); it != _clients.end(); ) {
        if (std::chrono::duration<float>(now - it->lastSeen).count() > maxIdleSeconds) {
            if (_onClientRemoved) {
                _onClientRemoved(it->addr);
            }
            it = _clients.erase(it);
        } else {
            ++it;
        }
    }
}

// Check if game is over
// Returns true if game state indicates game over
bool GameState::isGameOver() const {
    return gameState == 1;  // Game state 1 = game over
}

// Check if game is won
// Returns true if game state indicates victory
bool GameState::isVictory() const {
    return gameState == 2;  // Game state 2 = victory
}

// Reset game to initial state
// Reinitializes all game state for a new game session
// void GameState::resetGame() {
//     std::cout << "[GameState] Resetting game..." << std::endl;
//     init();  // Call init() to reset all game state
// }

// Minimal stub for applyBonus to keep interface consistent
void GameState::applyBonus(int playerId, int bonusType) {
    (void)playerId;
    (void)bonusType;
    // TODO: implement bonus effects (extra life, weapon upgrade)
}