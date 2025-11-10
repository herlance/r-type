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
#include <iostream>
#include <cstdlib>  // For rand() and srand()
#include <memory>


#include "../../engine/include/engine/Entity.hpp"
#include "../../engine/include/components/VelocityComponent.hpp"
#include "../../engine/include/components/DamageComponent.hpp"
#include "../../engine/include/GameEngine.hpp"
#include "../../engine/include/engine/Registry.hpp"
#include "../../engine/include/components/PositionComponent.hpp"
#include "../../engine/include/components/VelocityComponent.hpp"
#include "../../engine/include/components/HealthComponent.hpp"
#include "../../engine/include/components/TagComponent.hpp"
#include "../../engine/include/components/DamageComponent.hpp"
#include "../../engine/include/components/WeaponComponent.hpp"
#include "../../engine/include/components/PositionComponent.hpp"
#include "../../engine/include/components/HealthComponent.hpp"

// Systèmes ECS
#include "../../engine/include/systems/InputSystem.hpp"
#include "../../engine/include/systems/PhysicsSystem.hpp"
#include "../../engine/include/systems/MovementSystem.hpp"
#include "../../engine/include/systems/CollisionSystem.hpp"
#include "../../engine/include/systems/HealthSystem.hpp"
#include "../../engine/include/systems/CleanupSystem.hpp"
#include "../../engine/include/systems/TimerSystem.hpp"
#include "../../engine/include/systems/WeaponSystem.hpp"
#include "../../engine/include/systems/ScoreSystem.hpp"
// Systèmes additionnels
#include "../../engine/include/systems/AISystem.hpp"
#include "../../engine/include/systems/DamageSystem.hpp"
#include "../../engine/include/systems/NetworkSystem.hpp"
#include "../../engine/include/systems/SoundSystem.hpp"

#define TICK_RATE 1.0f / 60.0f
#define MAX_ENTITIES 1000
#define MAX_PLAYERS 10
#define MAX_ENEMIES 100
#define MAX_BULLETS 200
#define MAX_BONUSES 20
#define PLAYER_SPEED 200.0f
#define SHOT_COOLDOWN 0.25f
#define BULLET_SPEED 500.0f
/**
 * @brief Construct a GameState and reserve storage for core collections.
 *
 * Initializes gameplay counters, ECS engine instance, timing state, and pre-reserves
 * container capacity to avoid reallocations during realtime updates.
 */
GameState::GameState()
    : _engine(std::make_unique<GameEngine>())
    , _engineInitialized(false)
    , nextPlayerId(1)
    , nextEnemyId(1)
    , nextBulletId(1)
    , nextBonusId(1)
    , gameTime(0.0f)
    , _uptime(0.0f)
    , _victoryTime(0.0f)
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

/**
 * @brief Register mandatory ECS systems used by the authoritative server.
 *
 * Executes once to attach movement, physics, collision, AI, weapon, score, network, and
 * audio systems required to simulate gameplay on the server side.
 */
void GameState::setupEngineSystems()
{
    if (!_engineInitialized) {
        // Enregistrer les systèmes principaux côté serveur
        _engine->addSystem(std::make_shared<MovementSystem>());
        _engine->addSystem(std::make_shared<PhysicsSystem>());
        
        // Configurer le CollisionSystem avec callback pour le score
        auto collisionSystem = std::make_shared<CollisionSystem>();
        // When an enemy is killed, provide both the enemy entity and the attacker entity
        // so we can attribute score to the correct player.
        collisionSystem->setEnemyKilledCallback([this](Entity enemyEntity, Entity attackerEntity) {
            (void)enemyEntity; // unused in this handler, keep parameter for future use
            // Determine if attackerEntity corresponds to a projectile we created
            int creditedClientId = -1;

            // 1) If attacker is a projectile, find bullet id -> owner mapping
            for (const auto& pair : _projectileEntities) {
                if (pair.second == attackerEntity) {
                    int bulletId = pair.first;
                    auto itOwner = _projectileOwners.find(bulletId);
                    if (itOwner != _projectileOwners.end()) {
                        creditedClientId = itOwner->second;
                    }
                    break;
                }
            }

            // 2) If not found, maybe attacker was directly a player entity (collision player->enemy)
            if (creditedClientId == -1) {
                for (const auto& pair : _playerEntities) {
                    if (pair.second == attackerEntity) {
                        creditedClientId = pair.first;
                        break;
                    }
                }
            }

            if (creditedClientId != -1) {
                std::cout << "[GameState] Enemy killed by client " << creditedClientId << " -> +10 points" << std::endl;
                this->addScore(creditedClientId, 10);
            } else {
                // Fallback: if we cannot determine the killer, do not award to everyone. Log.
                std::cout << "[GameState] Enemy killed but killer not identified (attacker entity=" << static_cast<int>(attackerEntity) << ")" << std::endl;
            }
        });
        // When a player collides with an enemy, reduce that specific player's lives by 1
        collisionSystem->setPlayerHitCallback([this](Entity playerEntity) {
            // Find the clientId that maps to this ECS entity
            int foundClientId = -1;
            for (const auto& pair : _playerEntities) {
                if (pair.second == playerEntity) {
                    foundClientId = pair.first;
                    break;
                }
            }
            if (foundClientId != -1) {
                std::cout << "[GameState] Player entity hit -> decreasing life for client " << foundClientId << std::endl;
                this->decreaseLife(foundClientId);
            } else {
                std::cout << "[GameState] Player entity hit but clientId not found for entity " << static_cast<int>(playerEntity) << std::endl;
            }
        });
        _engine->addSystem(collisionSystem);
        
        // Configurer le HealthSystem avec callback pour la mort du joueur
        auto healthSystem = std::make_shared<HealthSystem>();
        healthSystem->setPlayerDeathCallback([this](Entity /*player*/) {
            // Le joueur perd une vie quand il meurt
            this->decreaseLifeForActivePlayer();
        });
        _engine->addSystem(healthSystem);
        
        _engine->addSystem(std::make_shared<WeaponSystem>());
        _engine->addSystem(std::make_shared<TimerSystem>());
        _engine->addSystem(std::make_shared<ScoreSystem>());
        _engine->addSystem(std::make_shared<CleanupSystem>());
        // Enregistrer des systèmes supplémentaires
        _engine->addSystem(std::make_shared<AISystem>());
        _engine->addSystem(std::make_shared<DamageSystem>());
        _engine->addSystem(std::make_shared<NetworkSystem>());
        _engine->addSystem(std::make_shared<SoundSystem>());
        _engineInitialized = true;
    }
}

// ECS temporairement désactivé

/**
 * @brief Synchronize player ECS entities into the legacy `Player` cache.
 *
 * Pulls latest positions and activation flags from the ECS registry so networking and
 * snapshot generation can reuse the simplified structures while ECS migration continues.
 */
void GameState::syncPlayersFromECS()
{
    if (!_engine) return;
    auto& reg = _engine->getRegistry();
    // _playerEntities is indexed by clientId
    for (auto& pair : _playerEntities) {
        int clientId = pair.first;
        Entity e = pair.second;
        auto pos = reg.getComponent<PositionComponent>(e);
        if (!pos) continue;
        // Find player by clientId, not by player.id
        auto it = std::find_if(players.begin(), players.end(), 
            [clientId](const Player& p) { return p.clientId == clientId; });
        if (it != players.end()) {
            it->x = pos->getX();
            it->y = pos->getY();
            it->active = true;
        }
    }
    if (!players.empty()) {
        printf("Sync Player[0] (clientId=%d) position x = %f, y = %f\n", 
               players[0].clientId, players[0].x, players[0].y);
    }
}


// ECS temporairement désactivé

/**
 * @brief Synchronize enemy ECS entities into the legacy `Enemy` cache.
 *
 * Copies positional data (and health when available) to maintain backward-compatible
 * structures used by non-ECS systems.
 */
void GameState::syncEnemiesFromECS()
{
    if (!_engine) return;
    auto& reg = _engine->getRegistry();
    for (auto& pair : _enemyEntities) {
        int enemyId = pair.first;
        Entity e = pair.second;
        auto pos = reg.getComponent<PositionComponent>(e);
        auto hp = reg.getComponent<HealthComponent>(e);
        if (!pos) continue;
        auto it = std::find_if(enemies.begin(), enemies.end(), 
            [enemyId](const Enemy& en) { return en.id == enemyId; });
        if (it != enemies.end()) {
            it->x = pos->getX();
            it->y = pos->getY();
            // HealthComponent API does not expose getCurrentHealth(); avoid calling a non-existent method.
            // If HealthComponent provides a different accessor (e.g. getHealth()), replace the line below accordingly:
            //     if (hp) it->health = hp->getHealth();
            // For now skip synchronizing health to prevent compile errors.
            (void)hp;
            
            // Check if enemy has moved off-screen to the left and deactivate it
            if (it->x < -100.0f) { // Give some margin beyond screen left edge
                it->active = false;
                std::cout << "[GameState] Enemy " << enemyId << " moved off-screen (x=" << it->x << "), deactivating" << std::endl;
            } else {
                it->active = true;
            }
        }
    }
}


// ECS temporairement désactivé

/**
 * @brief Synchronize projectile ECS entities into the legacy `Bullet` cache.
 */
void GameState::syncProjectilesFromECS()
{
    if (!_engine) return;
    auto& reg = _engine->getRegistry();
    for (auto& pair : _projectileEntities) {
        int bulletId = pair.first;
        Entity e = pair.second;
        auto pos = reg.getComponent<PositionComponent>(e);
        if (!pos) continue;
        auto it = std::find_if(bullets.begin(), bullets.end(), 
            [bulletId](const Bullet& b) { return b.id == bulletId; });
        if (it != bullets.end()) {
            it->x = pos->getX();
            it->y = pos->getY();
            it->active = true;
        }
    }
    // Marquer inactifs les projectiles legacy qui n'ont plus d'entité ECS mappée
    for (auto& b : bullets) {
        if (_projectileEntities.find(b.id) == _projectileEntities.end()) {
            b.active = false;
        }
    }
}


// ECS temporairement désactivé

/**
 * @brief Prune ECS entity mappings when entries are invalidated.
 */
void GameState::pruneEntityMaps()
{
    // Avec Entity par valeur, on garde les IDs tant qu’on ne décide pas de les tuer dans le Registry
}
    

/**
 * @brief Destroy the GameState instance.
 *
 * Relies entirely on RAII; no explicit cleanup required.
 */
GameState::~GameState() {
    // No manual cleanup needed - vectors and maps clean up automatically
    // All resources are managed by the standard library containers
}

/**
 * @brief Reset the game state for a fresh session.
 *
 * Clears entity caches, resets counters, and prepares ECS systems. No entities are spawned
 * automatically; gameplay starts after clients connect.
 */
void GameState::init() {
    // Log de debug réduit; la logique complète ne démarre que quand un joueur est présent
    std::cout << "[GameState] Initializing game (idle until players connect)..." << std::endl;

    // ECS temporairement désactivé
    /*
    if (!_engine) {
        _engine = std::make_unique<Engine>();
        _engineInitialized = false;
    }
    */
    if (!_engineInitialized) {
        setupEngineSystems();
    }

    _playerEntities.clear();
    _enemyEntities.clear();
    _projectileEntities.clear();
    _bonusEntities.clear();

    // Reset all game state variables to initial values
    gameTime = 0.0f;                    // Reset elapsed time
    _victoryTime = 0.0f;                // Reset victory timer
    gameState = 0;                      // Set game state to running (0 = running)
    players.clear();                    // Remove all existing players
    enemies.clear();                    // Remove all existing enemies
    bullets.clear();                    // Remove all existing bullets
    bonuses.clear();                    // Remove all existing bonuses

    // Clear score and lives tracking
    _scores.clear();                    // Clear player scores
    _lives.clear();                     // Clear player lives
    _playerNames.clear();               // Clear player names

    // Reset ID counters for new game session
    nextPlayerId = 1;                   // Reset player ID counter
    nextEnemyId = 1;                    // Reset enemy ID counter
    nextBulletId = 1;                   // Reset bullet ID counter
    nextBonusId = 1;                    // Reset bonus ID counter
    _engine->getRegistry().setMissileFactory(
        [this](Entity ownerEntity, float x, float y, float vx, float vy, int dmg) {
            // Limite plus stricte pour éviter le blocage: max 20 bullets actives 
            if (bullets.size() >= 20) {
                // Supprimer les plus anciens bullets inactifs
                bullets.erase(std::remove_if(bullets.begin(), bullets.end(), 
                    [](const Bullet& b) { return !b.active; }), bullets.end());
                
                // Si encore trop, supprimer les plus anciens (même actifs)
                if (bullets.size() >= 20) {
                    // Nettoyer aussi les mappings ECS et tuer les entités
                    for (auto it = bullets.begin(); it != bullets.begin() + 10; ++it) {
                        if (auto entityIt = _projectileEntities.find(it->id); entityIt != _projectileEntities.end()) {
                            _engine->getRegistry().killEntity(entityIt->second);
                            _projectileEntities.erase(entityIt);
                        }
                    }
                    bullets.erase(bullets.begin(), bullets.begin() + 10);
                }
            }
            
            // Création ECS directe pour que Movement/Physics déplacent correctement le projectile
            if (_engine) {
                Entity ecsProjectile = _engine->createMissile(x, y, vx != 0.f ? vx : 500.f, vy);
                int id = nextBulletId++;
                _projectileEntities.insert_or_assign(id, ecsProjectile);
                // Record owner of this projectile (map bullet id -> clientId)
                int ownerClientId = -1;
                for (const auto& pair : _playerEntities) {
                    if (pair.second == ownerEntity) {
                        ownerClientId = pair.first;
                        break;
                    }
                }
                if (ownerClientId != -1) {
                    _projectileOwners.insert_or_assign(id, ownerClientId);
                }
                // Maintenir le cache legacy pour le snapshot actuel
                Bullet b{}; b.id = id; b.x = x; b.y = y; b.speed = vx != 0.f ? vx : 500.f; b.damage = dmg; b.lifetime = 5.0f; b.active = true;
                bullets.push_back(b);
                std::cout << "[GameState] Missile created via factory (ID: " << id << ", total bullets: " << bullets.size() << ", vx=" << vx << ") ownerClient=" << ownerClientId << std::endl;
            } else {
                // Fallback legacy si moteur indisponible
                spawnBullet(x, y, vx != 0.f ? vx : 500.f, dmg);
            }
        });
    
    // Factory pour les missiles ENNEMIS
    _engine->getRegistry().setEnemyMissileFactory(
        [this](Entity ownerEntity, float x, float y, float vx, float vy, int dmg) {
            // Limite pour les missiles ennemis aussi
            if (bullets.size() >= 50) {
                bullets.erase(std::remove_if(bullets.begin(), bullets.end(), 
                    [](const Bullet& b) { return !b.active; }), bullets.end());
            }
            
            // Création de missile ENNEMI avec la bonne texture
            if (_engine) {
                Entity ecsProjectile = _engine->createEnemyMissile(x, y, vx != 0.f ? vx : -200.f, vy);
                int id = nextBulletId++;
                _projectileEntities.insert_or_assign(id, ecsProjectile);
                // Record owner of this projectile (map bullet id -> clientId) if applicable
                int ownerClientId = -1;
                for (const auto& pair : _playerEntities) {
                    if (pair.second == ownerEntity) {
                        ownerClientId = pair.first;
                        break;
                    }
                }
                if (ownerClientId != -1) {
                    _projectileOwners.insert_or_assign(id, ownerClientId);
                }
                // Maintenir le cache legacy pour le snapshot
                Bullet b{}; b.id = id; b.x = x; b.y = y; b.speed = vx != 0.f ? vx : -300.f; b.damage = dmg; b.lifetime = 5.0f; b.active = true;
                bullets.push_back(b);
                std::cout << "[GameState] Enemy missile created (ID: " << id << ", vx=" << vx << ")" << std::endl;
            } else {
                spawnBullet(x, y, vx != 0.f ? vx : -300.f, dmg);
            }
        });
    
    // Ne plus spawner automatiquement des entités au démarrage.
    // La boucle de tick s'activera quand un joueur sera présent.
    std::cout << "[GameState] Game initialized (no auto-spawn)" << std::endl;

}

/**
 * @brief Reset game environment for next level while keeping connected players
 * 
 * Clears enemies, bullets, and bonuses but preserves players and their scores.
 * Used for level transitions without disconnecting players.
 */
void GameState::resetLevel() {
    std::cout << "[GameState] Resetting level (keeping players)..." << std::endl;

    // Clear only game entities, not players
    enemies.clear();                    // Remove all existing enemies
    bullets.clear();                    // Remove all existing bullets
    bonuses.clear();                    // Remove all existing bonuses

    // Clear ECS entities except players
    _enemyEntities.clear();
    _projectileEntities.clear();
    _bonusEntities.clear();
    // Note: _playerEntities are kept to preserve connected players

    // Reset all players to starting position for new level
    for (auto& player : players) {
        player.x = 100.0f;              // Reset to starting X position
        player.y = 400.0f;              // Reset to starting Y position
        player.active = true;           // Make sure player is active
    }

    // Synchronize ECS player positions with reset positions
    if (_engine) {
        auto& reg = _engine->getRegistry();
        for (auto& [playerId, entity] : _playerEntities) {
            if (auto pos = reg.getComponent<PositionComponent>(entity)) {
                pos->setX(100.0f);
                pos->setY(400.0f);
            }
        }
    }

    // Reset game timing but keep scores and lives
    gameTime = 0.0f;                    // Reset elapsed time for new level
    _victoryTime = 0.0f;                // Reset victory timer
    gameState = 0;                      // Set game state to running

    // Reset only enemy/bullet/bonus ID counters, keep player IDs
    nextEnemyId = 1;                    // Reset enemy ID counter
    nextBulletId = 1;                   // Reset bullet ID counter
    nextBonusId = 1;                    // Reset bonus ID counter
    // Note: nextPlayerId is NOT reset to preserve player connections

    std::cout << "[GameState] Level reset complete, game ready for next level" << std::endl;
}

/**
 * @brief Advance simulation by the provided delta time.
 *
 * Updates ECS systems, synchronizes legacy caches, and triggers fixed ticks when players are
 * connected. Early-exits if the server has no active clients.
 */
void GameState::update(float deltaTime) {
    if (!hasClients() || !hasActivePlayers()) {
        return;
    }
    // Accumulate total game time for time-based calculations
    gameTime += deltaTime;

        // Check for victory condition (survive for 30 seconds)
    if (gameTime >= 120.0f && gameState == 0) {
        std::cout << "[GameState] VICTORY! Players survived 30 seconds!" << std::endl;
        gameState = 2;              // Set game state to victory
    }

    // Mise à jour ECS uniquement (fallback legacy supprimé)
    _engine->update(deltaTime);
    syncPlayersFromECS();
    syncEnemiesFromECS();
    syncProjectilesFromECS();
    pruneEntityMaps();

    // Fixed tick system for consistent game logic timing
    // Ensures game logic runs at consistent intervals regardless of frame rate
    auto now = std::chrono::steady_clock::now();
    if (std::chrono::duration<float>(now - lastTick).count() >= TICK_RATE) {
        tick();                         // Execute periodic game logic
        lastTick = now;                 // Update last tick timestamp
    }
}

/**
 * @brief Execute fixed-rate gameplay hooks (enemy waves, bonuses, events).
 */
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

    // Spawn initial wave immediately on first few ticks
    if (tickCounter == 30) { // After 0.5 seconds
        int enemyCount = 2; // Reduced from 4 to 2
        for (int i = 0; i < enemyCount; i++) {
            // Rapprocher les ennemis du viewport initial (~x=1000..1400)
            float x = 1200.0f + (i * 80); // More structured spacing, visible sooner
            float y = 300.0f + (i * 200); // Better vertical spacing
            spawnEnemy(x, y);
        }
        std::cout << "[GameState] Initial enemy wave spawned: " << enemyCount << " enemies (near viewport)" << std::endl;
    }

    // Spawn a second early wave to ensure enemies appear quickly
    if (tickCounter == 90) { // After 1.5 seconds
        //int enemyCount = 1;
        float x = 1300.0f; // visible plus tôt
        float y = 500.0f;
        spawnEnemy(x, y);
        std::cout << "[GameState] Early enemy spawned (near viewport)" << std::endl;
    }

    // Every 2 seconds (120 ticks), spawn a wave of enemies
    if (tickCounter % 120 == 0) {
        // Spawn 2-4 enemies in different positions
        int enemyCount = 2 + (rand() % 3); // 2 to 4 enemies (reduced from 5-8)
        for (int i = 0; i < enemyCount; i++) {
            float x = 1350.0f + (i * 60); // Closer to viewport for immediate visibility
            float y = 200.0f + (rand() % 800); // Reduced height range (200-1000)
            spawnEnemy(x, y);
        }
        std::cout << "[GameState] Enemy wave spawned: " << enemyCount << " enemies (near viewport)" << std::endl;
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
            float x = 1500.0f + (i * 30); // Closer so boss wave is visible
            float y = 100.0f + (i * 40) % 400;
            spawnEnemy(x, y);
        }
        std::cout << "[GameState] BOSS EVENT TRIGGERED!" << std::endl;
        eventTimer = 0.0f;
    }
}

// Create a new player entity
// Called when a new client connects to the game server
int GameState::createPlayer(int clientId, const std::string& playerName) {
    // Create new player with default starting values
    Player player;                      // Create player instance
    player.id = nextPlayerId++;         // Assign unique ID and increment counter
    player.clientId = clientId;         // Link to network client
    std::string resolvedName = playerName;
    if (resolvedName.empty() || resolvedName == "Player") {
        resolvedName = "Player " + std::to_string(player.id);
    }
    player.name = resolvedName;
    player.x = 100;                     // Starting X position (left side of screen)
    player.y = 300;                     // Starting Y position (center of screen)
    player.lives = 3;                   // Start with 3 lives
    player.score = 0;                   // Start with 0 score
    player.active = true;               // Player is active and alive

    // Add player to active players collection
    players.push_back(player);

    // Créer l'entité ECS joueur et la mémoriser
    if (_engine) {
        Entity ecsPlayer = _engine->createPlayer(player.x, player.y);
        _playerEntities.insert_or_assign(clientId, ecsPlayer);  // Use clientId as key, not player.id
        std::cout << "[GameState] ECS Player entity " << static_cast<int>(ecsPlayer) << " mapped to clientId " << clientId << std::endl;
    }

    // Initialize score and lives tracking for this client
    _scores[clientId] = 0;              // Initialize score tracking
    _lives[clientId] = 3;               // Initialize lives tracking
    _playerNames[clientId] = player.name;

    // Log player creation for debugging
    std::cout << "[GameState] Player created for client " << clientId
              << " (Player ID: " << player.id << ", name=\"" << player.name << "\")" << std::endl;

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

        if (_engine) {
            if (auto entityIt = _playerEntities.find(clientId); entityIt != _playerEntities.end()) {
                _engine->getRegistry().killEntity(entityIt->second);
                _playerEntities.erase(entityIt);
            }
        }

        players.erase(it);              // Remove player from vector
    }
    _playerNames.erase(clientId);
    _scores.erase(clientId);
    _lives.erase(clientId);
    // clean projectile ownership entries
    for (auto ownerIt = _projectileOwners.begin(); ownerIt != _projectileOwners.end(); ) {
        if (ownerIt->second == clientId) {
            ownerIt = _projectileOwners.erase(ownerIt);
        } else {
            ++ownerIt;
        }
    }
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

    // Process input based on type
    switch (input) {
        case InputType::LEFT:
            // Move player left with fixed frame-rate independent speed
            player->x -= PLAYER_SPEED * 0.016f;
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
            // Laisse le WeaponSystem gérer le cooldown via WeaponComponent::trigger
            if (_engine) {
                // Trouver l'entité ECS du joueur directement avec clientId
                auto itMap = _playerEntities.find(clientId);
                if (itMap != _playerEntities.end()) {
                    auto weapon = _engine->getRegistry().getComponent<WeaponComponent>(itMap->second);
                    if (weapon) {
                        weapon->trigger = true;
                        std::cout << "[GameState] Player " << clientId << " trigger shoot (cooldown=" << weapon->cooldown << ", entity=" << static_cast<int>(itMap->second) << ")" << std::endl;
                    } else {
                        std::cout << "[GameState] Player " << clientId << " shoot failed: no WeaponComponent found for entity " << static_cast<int>(itMap->second) << std::endl;
                    }
                } else {
                    std::cout << "[GameState] Player " << clientId << " shoot failed: player entity not found in ECS mapping" << std::endl;
                }
            } else {
                std::cout << "[GameState] Player " << clientId << " shoot failed: no engine available" << std::endl;
            }
            break;
    }
    // Keep player within screen boundaries
    // Define screen dimensions (should match client viewport)
    const float SCREEN_WIDTH = 2560; // Match client resolution
    const float SCREEN_HEIGHT = 1080;

    // Horizontal boundary checking
    if (player->x < 0) player->x = 0;                           // Left boundary
    if (player->x > SCREEN_WIDTH - 32) player->x = SCREEN_WIDTH - 32; // Right boundary

    // Vertical boundary checking
    if (player->y < 0) player->y = 0;                           // Top boundary
    if (player->y > SCREEN_HEIGHT - 32) player->y = SCREEN_HEIGHT - 32; // Bottom boundary

    // Synchronize legacy player position back to ECS entity (indexed by clientId)
    if (_engine) {
        auto entityIt = _playerEntities.find(clientId);
        if (entityIt != _playerEntities.end()) {
            auto& reg = _engine->getRegistry();
            if (auto pos = reg.getComponent<PositionComponent>(entityIt->second)) {
                pos->setX(player->x);
                pos->setY(player->y);
            }
        }
    }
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
    enemy.speed = 35.0f;                // Set movement speed (leftward) - balanced speed
    enemy.health = 1;                   // Set initial health
    enemy.active = true;                // Mark as active

    // Add enemy to active enemies collection
    enemies.push_back(enemy);

    if (_engine) {
        Entity ecsEnemy = _engine->createEnemy(x, y);
        // Adapter la vitesse ECS à la vitesse gameplay actuelle
        if (auto vel = _engine->getRegistry().getComponent<VelocityComponent>(ecsEnemy)) {
            vel->setVx(-enemy.speed);
            vel->setVy(0.f);
        }
        _enemyEntities.insert_or_assign(enemy.id, ecsEnemy);
    }

    // Log enemy spawn for debugging
    std::cout << "[GameState] Enemy spawned (ID: " << enemy.id << ")" << std::endl;
}

// Spawn a new bullet with specified parameters
// Creates bullet with custom speed and damage values
void GameState::spawnBullet(float x, float y, float speed, int damage) {
    if (!hasActivePlayers()) return;
    
    // Limite pour éviter le blocage des tirs: max 150 bullets actives
    if (bullets.size() >= 150) {
        // Supprimer les plus anciens bullets inactifs
        bullets.erase(std::remove_if(bullets.begin(), bullets.end(), 
            [](const Bullet& b) { return !b.active; }), bullets.end());
        
        // Si encore trop, supprimer les plus anciens
        if (bullets.size() >= 150) {
            bullets.erase(bullets.begin(), bullets.begin() + 50);
        }
    }
    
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
        Entity ecsProjectile = _engine->createMissile(x, y, speed, 0.f);
        if (auto dmg = _engine->getRegistry().getComponent<DamageComponent>(ecsProjectile))
            (void)dmg; // valeur par défaut dans GameEngine
        _projectileEntities.insert_or_assign(bullet.id, ecsProjectile);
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

    // Créer l'entité ECS bonus
    if (_engine) {
        Entity ecsBonus = _engine->createPowerUp(x, y);
        _bonusEntities.insert_or_assign(bonus.id, ecsBonus);
    }
    // Log bonus spawn for debugging
    std::cout << "[GameState] Bonus spawned (ID: " << bonus.id
              << ", Type: " << type << ")" << std::endl;
}

// (Nettoyage) Les anciennes fonctions legacy de mise à jour et collisions ont été supprimées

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

// Add score to all active players
void GameState::addScoreToActivePlayer(int points) {
    // Ajouter les points à tous les joueurs actifs
    for (const auto& player : players) {
        if (player.active) {
            addScore(player.clientId, points);
            std::cout << "[GameState] Enemy killed! +10 points for player " << player.clientId << std::endl;
        }
    }
}

void GameState::decreaseLifeForActivePlayer() {
    // Diminuer une vie à tous les joueurs actifs
    for (const auto& player : players) {
        if (player.active) {
            decreaseLife(player.clientId);
            std::cout << "[GameState] Player " << player.clientId << " died! Life decreased" << std::endl;
        }
    }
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
            std::cout << "[GameState] Client " << clientId << " is DEAD (0 lives)!" << std::endl;
            // Note: Ne pas mettre gameState = 1, car c'est géré individuellement côté client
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

    // Use ECS directly instead of legacy collections to ensure sync
    if (_engine) {
        // Build snapshot from ECS entities (synchronized with CollisionSystem kills)
        for (Entity entity : _engine->getRegistry().getAliveEntities()) {
            auto pos = _engine->getRegistry().getComponent<PositionComponent>(entity);
            auto tag = _engine->getRegistry().getComponent<TagComponent>(entity);
            auto health = _engine->getRegistry().getComponent<HealthComponent>(entity);
            
            if (!pos || !tag) continue;

            EntitySnapshot entitySnap{};
            entitySnap.id = static_cast<int>(entity);
            entitySnap.x = pos->getX();
            entitySnap.y = pos->getY();
            entitySnap.health = health ? health->health : 1;
            entitySnap.visible = true;

            // Map ECS tags to legacy types and set visibility
            entitySnap.visible = true; // Par défaut, toutes les entités sont visibles
            
            if (tag->tag == "Player") {
                entitySnap.type = 0;
                entitySnap.spriteId = 1;
                int mappedClientId = -1;
                for (const auto& [clientId, mappedEntity] : _playerEntities) {
                    if (mappedEntity == entity) {
                        mappedClientId = clientId;
                        break;
                    }
                }
                if (mappedClientId != -1) {
                    entitySnap.id = mappedClientId;
                }
                printf("Player entity %d (clientId=%d) at (%.2f, %.2f)\n",
                       static_cast<int>(entity), mappedClientId, pos->getX(), pos->getY());
            } else if (tag->tag == "Enemy") {
                entitySnap.type = 1;
                entitySnap.spriteId = 2;
                printf("Enemy %d at (%.2f, %.2f)\n", static_cast<int>(entity), pos->getX(), pos->getY());
            } else if (tag->tag == "player_projectile" || tag->tag == "missile") {
                entitySnap.type = 2;
                entitySnap.spriteId = 3;
            } else if (tag->tag == "enemy_projectile") {
                entitySnap.type = 2;  // Même type que les projectiles joueurs
                entitySnap.spriteId = 4;  // ID différent pour utiliser une texture différente
            } else {
                continue; // Skip unknown entities
            }

            snapshot.entities.push_back(entitySnap);
        }
        
        // Always include all active player scores and lives in snapshot
        for (const auto& player : players) {
            if (player.active) {
                // Use _scores and _lives tracking instead of player struct values
                snapshot.playerScores[player.clientId] = getScore(player.clientId);
                snapshot.playerLives[player.clientId] = getLives(player.clientId);
                auto itName = _playerNames.find(player.clientId);
                const std::string& displayName = (itName != _playerNames.end()) ? itName->second : player.name;
                snapshot.playerNames[player.clientId] = displayName;
                printf("[Score] Player %d (clientId=%d) score: %d, lives: %d\n", 
                       player.id, player.clientId, getScore(player.clientId), getLives(player.clientId));
            }
        }
    } else {
        // Fallback legacy snapshot building (should not be used now)
        for (const auto& player : players) {
            if (!player.active)
                continue;
            EntitySnapshot entitySnap{};
            entitySnap.id = player.clientId;
            entitySnap.type = 0;
            entitySnap.x = player.x;
            entitySnap.y = player.y;
            entitySnap.health = player.lives;
            entitySnap.spriteId = 1;
            entitySnap.visible = player.active;
            snapshot.entities.push_back(entitySnap);
            snapshot.playerScores[player.clientId] = player.score;
            snapshot.playerLives[player.clientId] = player.lives;
            snapshot.playerNames[player.clientId] = player.name;
            printf("[Score] Player score: %d\n", player.score);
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
    if (_clients.empty()) {
        return; // aucune cible -> aucun snapshot envoyé
    }

    // Construire le snapshot logique, convertir en message réseau, et diffuser
    GameSnapshot snapshot = buildSnapshot();
    // Trim des anciennes entités si la liste devient trop grande (éviter blocage tirs)
    if (snapshot.entities.size() > 200) {
        // Prioriser les joueurs et ennemis, limiter les projectiles
        std::vector<EntitySnapshot> prioritized;
        std::vector<EntitySnapshot> projectiles;
        
        for (const auto& e : snapshot.entities) {
            if (e.type == 2) { // projectile
                projectiles.push_back(e);
            } else {
                prioritized.push_back(e);
            }
        }
        
        // Garder max 100 projectiles (les plus récents)
        if (projectiles.size() > 100) {
            projectiles.erase(projectiles.begin(), projectiles.begin() + (projectiles.size() - 100));
        }
        
        prioritized.insert(prioritized.end(), projectiles.begin(), projectiles.end());
        snapshot.entities = prioritized;
    }
    SnapshotMsg netSnap;
    netSnap.entities = snapshot.entities;
    netSnap.entityCount = static_cast<uint8_t>(std::min<std::size_t>(netSnap.entities.size(), 255));
    netSnap.gameState = snapshot.gameState;
    netSnap.playerScores = snapshot.playerScores;
    netSnap.playerLives = snapshot.playerLives;
    netSnap.playerNames = snapshot.playerNames;

    // Print snapshot info
    printf("[SNAPSHOT] Sending snapshot with %d entities, gameState=%d\n", 
           netSnap.entityCount, netSnap.gameState);
    printf("[SNAPSHOT] Player scores: ");
    // Iterate map entries to avoid creating entries via operator[] (which would mutate the map)
    int shown = 0;
    for (const auto& kv : netSnap.playerScores) {
        printf("P%d=%d ", kv.first, kv.second);
        if (++shown >= 4) break;
    }
    printf("\n[SNAPSHOT] Player lives: ");
    shown = 0;
    for (const auto& kv : netSnap.playerLives) {
        printf("P%d=%d ", kv.first, kv.second);
        if (++shown >= 4) break;
    }
    printf("\n");
    
    // Print first 5 entities for debugging
    #ifdef _WIN32
    int entitiesToShow = static_cast<int>(std::min<size_t>(5, netSnap.entities.size()));
    #else
    int entitiesToShow = std::min(5, static_cast<int>(netSnap.entities.size()));
    #endif
    for (int i = 0; i < entitiesToShow; i++) {
        const auto& e = netSnap.entities[i];
        printf("[SNAPSHOT] Entity %d: id=%d type=%d pos=(%.1f,%.1f) health=%d sprite=%d visible=%d\n",
               i, e.id, e.type, e.x, e.y, e.health, e.spriteId, e.visible);
    }
    if (netSnap.entities.size() > 5) {
        printf("[SNAPSHOT] ... and %zu more entities\n", netSnap.entities.size() - 5);
    }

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
        char ip_str[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &addr.sin_addr, ip_str, INET_ADDRSTRLEN);
        std::cout << "[GameState] Client enregistré pour snapshots: "
                  << ip_str << ":" << ntohs(addr.sin_port) << std::endl;
    }
}

void GameState::clearClients() {
    _clients.clear();
}

void GameState::broadcastSnapshot() {
    if (!hasActivePlayers() || !hasClients()) {
        return;
    }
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

// Remarque: resetGame() supprimée (init() est utilisée directement au besoin)

// Minimal stub for applyBonus to keep interface consistent
void GameState::applyBonus(int playerId, int bonusType) {
    (void)playerId;
    (void)bonusType;
    // TODO: implement bonus effects (extra life, weapon upgrade)
}