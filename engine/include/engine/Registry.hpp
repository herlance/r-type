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
    using MissileFactory = std::function<void(float, float, float, float, int)>;
    using EnemyMissileFactory = std::function<void(float, float, float, float, int)>;

    /**
     * @brief Construct a new Registry object
     */
    Registry();
    
    /**
     * @brief Destroy the Registry object
     */
    ~Registry() = default;
    
    // === Gestion des entités ===
    
    /**
     * @brief Create a new entity
     * @return Entity The newly created entity identifier
     */
    Entity spawnEntity();
    
    /**
     * @brief Destroy an entity and remove all its components
     * @param entity The entity to destroy
     */
    void killEntity(Entity entity);
    
    /**
     * @brief Get all alive entities
     * @return const std::vector<Entity>& Reference to the vector of alive entities
     */
    const std::vector<Entity>& getAliveEntities() const;
    
    /**
     * @brief Get the total number of entities
     * @return size_t The entity count
     */
    size_t getEntityCount() const;
    
    // === Gestion des composants ===
    
    /**
     * @brief Register a component type with the registry
     * @tparam T The component type to register
     * @note Must be called before using components of type T
     */
    template <typename T>
    void registerComponent() {
        std::type_index typeIndex(typeid(T));
        
        // Créer le tableau de composants
        _componentArrays[typeIndex] = ComponentArray<T>();
        
        // Enregistrer la fonction d'effacement
        _eraseFunctions[typeIndex] = [](Registry& reg, Entity entity) {
            reg.removeComponent<T>(entity);
        };
    }
    
    // Ajouter un composant (template dans .hpp)
    template <typename T>
    void addComponent(Entity entity, std::shared_ptr<T> component) {
        std::type_index typeIndex(typeid(T));
        
        auto& componentArray = std::any_cast<ComponentArray<T>&>(
            _componentArrays[typeIndex]
        );
        
        componentArray.insert(static_cast<size_t>(entity), component);
    }
    
    // Récupérer un composant (template dans .hpp)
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
    
    // Supprimer un composant (template dans .hpp)
    template <typename T>
    void removeComponent(Entity entity) {
        std::type_index typeIndex(typeid(T));
        
        auto it = _componentArrays.find(typeIndex);
        if (it != _componentArrays.end()) {
            auto& componentArray = std::any_cast<ComponentArray<T>&>(it->second);
            componentArray.remove(static_cast<size_t>(entity));
        }
    }
    
    // Vérifier si une entité a un composant (template dans .hpp)
    template <typename T>
    bool hasComponent(Entity entity) {
        return getComponent<T>(entity) != nullptr;
    }
    
    // Récupérer tous les composants d'un type (template dans .hpp)
    template <typename T>
    const std::vector<std::shared_ptr<T>>& getAllComponents() {
        std::type_index typeIndex(typeid(T));
        auto& componentArray = std::any_cast<ComponentArray<T>&>(
            _componentArrays[typeIndex]
        );
        return componentArray.getAll();
    }
    
    // === Gestion des systèmes ===
    void addSystem(std::shared_ptr<System> system);
    void removeSystem(std::shared_ptr<System> system);
    void updateSystems(float deltaTime);

    // === Spawning helpers ===
    void setMissileFactory(MissileFactory factory);
    MissileFactory getMissileFactory() const;
    void setEnemyMissileFactory(EnemyMissileFactory factory);
    EnemyMissileFactory getEnemyMissileFactory() const;

    // === Utilitaires ===
    void clear();

private:
    size_t _nextEntityId;
    std::vector<Entity> _aliveEntities;
    
    // Stockage des composants par type
    std::unordered_map<std::type_index, std::any> _componentArrays;
    
    // Fonctions pour supprimer des composants
    std::unordered_map<std::type_index, 
                       std::function<void(Registry&, Entity)>> _eraseFunctions;

    // Liste des systèmes
    std::vector<std::shared_ptr<System>> _systems;

    MissileFactory _missileFactory;
    EnemyMissileFactory _enemyMissileFactory;
};  