/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** GameEngine.cpp
*/

#include "../include/engine/GameEngine.hpp"
#include "../include/components/PositionComponent.hpp"
#include "../include/components/VelocityComponent.hpp"
#include "../include/components/TagComponent.hpp"
#include "../include/components/HealthComponent.hpp"
#include "../include/components/WeaponComponent.hpp"
#include "../include/components/SpriteComponent.hpp"
#include "../include/components/CollisionComponent.hpp"
#include "../include/components/DamageComponent.hpp"
#include "../include/components/AIComponent.hpp"
#include <algorithm>
#include <iostream>

GameEngine::GameEngine() {
    std::cout << "GameEngine initialisé" << std::endl;
}

// === Gestion des entités ===

void GameEngine::addEntity(std::shared_ptr<Entity> entity) {
    if (entity) {
        _entities.push_back(entity);
    }
}

void GameEngine::removeEntity(std::shared_ptr<Entity> entity) {
    auto it = std::find(_entities.begin(), _entities.end(), entity);
    if (it != _entities.end()) {
        _entities.erase(it);
    }
}

const std::vector<std::shared_ptr<Entity>>& GameEngine::getEntities() const {
    return _entities;
}

// === Factory d'entités ===

std::shared_ptr<Entity> GameEngine::createPlayer(float x, float y) {
    auto player = std::make_shared<Entity>();
    
    // Position
    player->addComponent<PositionComponent>(std::make_shared<PositionComponent>(x, y));
    
    // Vitesse (le joueur peut bouger)
    player->addComponent<VelocityComponent>(std::make_shared<VelocityComponent>(0.0f, 0.0f));
    
    // Tag pour identifier l'entité
    player->addComponent<TagComponent>(std::make_shared<TagComponent>("Player"));
    
    // Points de vie
    player->addComponent<HealthComponent>(std::make_shared<HealthComponent>(100));
    
    // Arme
    player->addComponent<WeaponComponent>(std::make_shared<WeaponComponent>());
    
    // Sprite (pour l'affichage)
    player->addComponent<SpriteComponent>(std::make_shared<SpriteComponent>("player.png"));
    
    // Collision
    player->addComponent<CollisionComponent>(std::make_shared<CollisionComponent>(32, 32));
    
    addEntity(player);
    return player;
}

std::shared_ptr<Entity> GameEngine::createEnemy(float x, float y) {
    auto enemy = std::make_shared<Entity>();
    
    // Position
    enemy->addComponent<PositionComponent>(std::make_shared<PositionComponent>(x, y));
    
    // Vitesse (mouvement automatique vers la gauche)
    enemy->addComponent<VelocityComponent>(std::make_shared<VelocityComponent>(-50.0f, 0.0f));
    
    // Tag pour identifier l'entité
    enemy->addComponent<TagComponent>(std::make_shared<TagComponent>("Enemy"));
    
    // Points de vie
    enemy->addComponent<HealthComponent>(std::make_shared<HealthComponent>(50));
    
    // IA basique
    enemy->addComponent<AIComponent>(std::make_shared<AIComponent>("basic"));
    
    // Sprite
    enemy->addComponent<SpriteComponent>(std::make_shared<SpriteComponent>("enemy.png"));
    
    // Collision
    enemy->addComponent<CollisionComponent>(std::make_shared<CollisionComponent>(32, 32));
    
    // Dégâts (si collision avec le joueur)
    enemy->addComponent<DamageComponent>(std::make_shared<DamageComponent>(20));
    
    addEntity(enemy);
    return enemy;
}

std::shared_ptr<Entity> GameEngine::createMissile(float x, float y, float vx, float vy) {
    auto missile = std::make_shared<Entity>();
    
    // Position
    missile->addComponent<PositionComponent>(std::make_shared<PositionComponent>(x, y));
    
    // Vitesse
    missile->addComponent<VelocityComponent>(std::make_shared<VelocityComponent>(vx, vy));
    
    // Tag
    missile->addComponent<TagComponent>(std::make_shared<TagComponent>("Missile"));
    
    // Sprite
    missile->addComponent<SpriteComponent>(std::make_shared<SpriteComponent>("missile.png"));
    
    // Collision
    missile->addComponent<CollisionComponent>(std::make_shared<CollisionComponent>(8, 8));
    
    // Dégâts
    missile->addComponent<DamageComponent>(std::make_shared<DamageComponent>(25));
    
    addEntity(missile);
    return missile;
}

std::shared_ptr<Entity> GameEngine::createPowerUp(float x, float y) {
    auto powerup = std::make_shared<Entity>();
    
    // Position
    powerup->addComponent<PositionComponent>(std::make_shared<PositionComponent>(x, y));
    
    // Vitesse (mouvement lent vers la gauche)
    powerup->addComponent<VelocityComponent>(std::make_shared<VelocityComponent>(-30.0f, 0.0f));
    
    // Tag
    powerup->addComponent<TagComponent>(std::make_shared<TagComponent>("PowerUp"));
    
    // Sprite
    powerup->addComponent<SpriteComponent>(std::make_shared<SpriteComponent>("powerup.png"));
    
    // Collision
    powerup->addComponent<CollisionComponent>(std::make_shared<CollisionComponent>(24, 24));
    
    addEntity(powerup);
    return powerup;
}

// === Gestion des systèmes ===

void GameEngine::addSystem(std::shared_ptr<System> system) {
    if (system) {
        _systems.push_back(system);
    }
}

void GameEngine::removeSystem(std::shared_ptr<System> system) {
    auto it = std::find(_systems.begin(), _systems.end(), system);
    if (it != _systems.end()) {
        _systems.erase(it);
    }
    
    // Supprimer aussi de la map
    for (auto mapIt = _systemsMap.begin(); mapIt != _systemsMap.end(); ++mapIt) {
        if (mapIt->second == system) {
            _systemsMap.erase(mapIt);
            break;
        }
    }
}

// === Boucle principale ===

void GameEngine::update(float deltaTime) {
    auto entityPointers = getEntityPointers();
    
    // Mettre à jour tous les systèmes
    for (auto& system : _systems) {
        if (system) {
            system->update(deltaTime, entityPointers);
        }
    }
}

void GameEngine::render() {
    // Cette méthode pourrait être appelée par un système de rendu
    // Pour l'instant, on laisse les systèmes gérer le rendu individuellement
}

void GameEngine::cleanup() {
    // Supprimer les entités marquées pour suppression
    // Cette logique pourrait être étendue avec un système de marquage
    auto it = std::remove_if(_entities.begin(), _entities.end(),
        [](const std::shared_ptr<Entity>& entity) {
            // Exemple : supprimer les entités sans tag (considérées comme "mortes")
            return entity->getComponent<TagComponent>() == nullptr;
        });
    _entities.erase(it, _entities.end());
}

// === Utilitaires ===

void GameEngine::clear() {
    _entities.clear();
    _systems.clear();
    _systemsMap.clear();
}

size_t GameEngine::getEntityCount() const {
    return _entities.size();
}

size_t GameEngine::getSystemCount() const {
    return _systems.size();
}

std::vector<Entity*> GameEngine::getEntityPointers() {
    std::vector<Entity*> pointers;
    pointers.reserve(_entities.size());
    
    for (auto& entity : _entities) {
        if (entity) {
            pointers.push_back(entity.get());
        }
    }
    
    return pointers;
}