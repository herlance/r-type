/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** Registry.cpp
*/

#include "../../include/engine/Registry.hpp"
#include <algorithm>

/**
 * @brief Initialize Registry with default values
 * Sets up entity ID counter and missile factories to null
 */
Registry::Registry() : _nextEntityId(0), _missileFactory(nullptr), _enemyMissileFactory(nullptr) {
}

// === Gestion des entités ===

Entity Registry::spawnEntity() {
    Entity entity(_nextEntityId);
    _nextEntityId++;
    _aliveEntities.push_back(entity);
    return entity;
}

void Registry::killEntity(Entity entity) {
    //size_t id = static_cast<size_t>(entity);
    
    // Supprimer tous les composants de cette entité
    for (auto& [typeIndex, eraseFunc] : _eraseFunctions) {
        eraseFunc(*this, entity);
    }
    
    // Retirer de la liste des entités vivantes
    _aliveEntities.erase(
        std::remove(_aliveEntities.begin(), _aliveEntities.end(), entity),
        _aliveEntities.end()
    );
}

const std::vector<Entity>& Registry::getAliveEntities() const {
    return _aliveEntities;
}

size_t Registry::getEntityCount() const {
    return _aliveEntities.size();
}

// === Gestion des systèmes ===

void Registry::addSystem(std::shared_ptr<System> system) {
    if (system) {
        _systems.push_back(system);
    }
}

void Registry::removeSystem(std::shared_ptr<System> system) {
    _systems.erase(
        std::remove(_systems.begin(), _systems.end(), system),
        _systems.end()
    );
}

void Registry::updateSystems(float deltaTime) {
    for (auto& system : _systems) {
        if (system) {
            system->update(deltaTime, *this);
        }
    }
}

/**
 * @brief Set the factory function for creating player missiles
 * @param factory Function that creates player missiles with specified parameters
 */
void Registry::setMissileFactory(MissileFactory factory)
{
    _missileFactory = std::move(factory);
}

/**
 * @brief Get the current player missile factory function
 * @return The missile factory function, or nullptr if not set
 */
Registry::MissileFactory Registry::getMissileFactory() const
{
    return _missileFactory;
}

/**
 * @brief Set the factory function for creating enemy missiles
 * @param factory Function that creates enemy missiles with specified parameters
 */
void Registry::setEnemyMissileFactory(EnemyMissileFactory factory)
{
    _enemyMissileFactory = std::move(factory);
}

Registry::EnemyMissileFactory Registry::getEnemyMissileFactory() const
{
    return _enemyMissileFactory;
}

// === Utilitaires ===

void Registry::clear() {
    _aliveEntities.clear();
    _componentArrays.clear();
    _systems.clear();
    _eraseFunctions.clear();
    _nextEntityId = 0;
    _missileFactory = nullptr;
    _enemyMissileFactory = nullptr;
}