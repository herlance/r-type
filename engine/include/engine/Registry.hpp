/**
 * @file Registry.hpp
 * @brief Core registry for the Entity Component System (ECS) architecture
 * @author R-Type Team
 * @version 1.0
 */

#pragma once
#include "Entity.hpp"
#include "System.hpp"
#include "ComponentArray.hpp"
#include <vector>
#include <unordered_map>
#include <typeindex>
#include <memory>
#include <any>
#include <functional>

/**
 * @class Registry
 * @brief Central registry managing entities, components and systems in the ECS architecture
 * 
 * The Registry is the heart of the ECS system. It manages:
 * - Entity creation and destruction
 * - Component registration and management
 * - System registration and updates
 * 
 * @par Example usage:
 * @code
 * Registry registry;
 * registry.registerComponent<PositionComponent>();
 * Entity entity = registry.spawnEntity();
 * registry.addComponent(entity, std::make_shared<PositionComponent>(10, 20));
 * @endcode
 */
class Registry {
public:
    // Now include the owner entity as first parameter so the server can attribute projectiles
    // to the player who fired them.
    using MissileFactory = std::function<void(Entity owner, float, float, float, float, int)>;

    Registry();
    ~Registry() = default;
    
    // === Entity management ===
    Entity spawnEntity();
    void killEntity(Entity entity);
    const std::vector<Entity>& getAliveEntities() const;
    size_t getEntityCount() const;
    
    // === Component management ===
    template <typename T>
    void registerComponent() {
        std::type_index typeIndex(typeid(T));
        
        _componentArrays[typeIndex] = ComponentArray<T>();
        
        _eraseFunctions[typeIndex] = [](Registry& reg, Entity entity) {
            reg.removeComponent<T>(entity);
        };
    }
    
    template <typename T>
    void addComponent(Entity entity, std::shared_ptr<T> component) {
        std::type_index typeIndex(typeid(T));
        
        auto& componentArray = std::any_cast<ComponentArray<T>&>(
            _componentArrays[typeIndex]
        );
        
        componentArray.insert(static_cast<size_t>(entity), component);
    }
    
    template <typename T>
    std::shared_ptr<T> getComponent(Entity entity) {
        std::type_index typeIndex(typeid(T));
        
        auto it = _componentArrays.find(typeIndex);
        if (it == _componentArrays.end()) {
            return nullptr;
        }
        
        auto& componentArray = std::any_cast<ComponentArray<T>&>(it->second);
        return componentArray.get(static_cast<size_t>(entity));
    }
    
    template <typename T>
    void removeComponent(Entity entity) {
        std::type_index typeIndex(typeid(T));
        
        auto it = _componentArrays.find(typeIndex);
        if (it != _componentArrays.end()) {
            auto& componentArray = std::any_cast<ComponentArray<T>&>(it->second);
            componentArray.remove(static_cast<size_t>(entity));
        }
    }
    
    template <typename T>
    bool hasComponent(Entity entity) {
        return getComponent<T>(entity) != nullptr;
    }
    
    template <typename T>
    const std::vector<std::shared_ptr<T>>& getAllComponents() {
        std::type_index typeIndex(typeid(T));
        auto& componentArray = std::any_cast<ComponentArray<T>&>(
            _componentArrays[typeIndex]
        );
        return componentArray.getAll();
    }
    
    void addSystem(std::shared_ptr<System> system);
    void removeSystem(std::shared_ptr<System> system);
    void updateSystems(float deltaTime);
    
    void setMissileFactory(MissileFactory factory);
    MissileFactory getMissileFactory() const;
    
    void setEnemyMissileFactory(MissileFactory factory);
    MissileFactory getEnemyMissileFactory() const;
    
    void clear();

private:
    void processEntityDeletionQueue();

    size_t _nextEntityId;
    std::vector<Entity> _aliveEntities;
    std::vector<Entity> _entitiesToDelete;
    
    std::unordered_map<std::type_index, std::any> _componentArrays;
    std::unordered_map<std::type_index, std::function<void(Registry&, Entity)>> _eraseFunctions;

    std::vector<std::shared_ptr<System>> _systems;
    MissileFactory _missileFactory;
    MissileFactory _enemyMissileFactory;
};