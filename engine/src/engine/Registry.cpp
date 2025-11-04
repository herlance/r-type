#include "../../include/engine/Registry.hpp"
#include <algorithm>
#include <iostream>

Registry::Registry() : _nextEntityId(0) {}

Entity Registry::spawnEntity() {
    Entity entity = static_cast<Entity>(_nextEntityId++);
    _aliveEntities.push_back(entity);
    return entity;
}

void Registry::killEntity(Entity entity) {
    // Au lieu de supprimer immédiatement, on met en file d'attente
    if (std::find(_entitiesToDelete.begin(), _entitiesToDelete.end(), entity) == _entitiesToDelete.end()) {
        _entitiesToDelete.push_back(entity);
    }
}

void Registry::processEntityDeletionQueue() {
    for (Entity entity : _entitiesToDelete) {
        // Supprimer tous les composants de l'entité
        for (auto& [type, eraseFunc] : _eraseFunctions) {
            eraseFunc(*this, entity);
        }
        
        // Retirer l'entité de la liste des entités vivantes
        auto it = std::find(_aliveEntities.begin(), _aliveEntities.end(), entity);
        if (it != _aliveEntities.end()) {
            _aliveEntities.erase(it);
        }
    }
    _entitiesToDelete.clear();
}

void Registry::updateSystems(float deltaTime) {
    // Mise à jour des systèmes
    for (auto& system : _systems) {
        system->update(deltaTime, *this);
    }
    
    // Traiter les suppressions d'entités en attente
    processEntityDeletionQueue();
}

const std::vector<Entity>& Registry::getAliveEntities() const {
    return _aliveEntities;
}

size_t Registry::getEntityCount() const {
    return _aliveEntities.size();
}

void Registry::addSystem(std::shared_ptr<System> system) {
    _systems.push_back(system);
}

void Registry::removeSystem(std::shared_ptr<System> system) {
    auto it = std::find(_systems.begin(), _systems.end(), system);
    if (it != _systems.end()) {
        _systems.erase(it);
    }
}

void Registry::setMissileFactory(MissileFactory factory) {
    _missileFactory = factory;
}

Registry::MissileFactory Registry::getMissileFactory() const {
    return _missileFactory;
}

void Registry::setEnemyMissileFactory(MissileFactory factory) {
    _enemyMissileFactory = factory;
}

Registry::MissileFactory Registry::getEnemyMissileFactory() const {
    return _enemyMissileFactory;
}

void Registry::clear() {
    // Vider toutes les files d'attente et collections
    _aliveEntities.clear();
    _entitiesToDelete.clear();
    _nextEntityId = 0;
    
    // Vider tous les composants
    _componentArrays.clear();
    
    // Les composants seront recréés au besoin
    _componentArrays.clear();
    _eraseFunctions.clear();
    _systems.clear();
}