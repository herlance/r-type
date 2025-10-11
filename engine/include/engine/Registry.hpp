#pragma once
#include "Entity.hpp"
class Registry; 
#include "System.hpp"
#include "Component.hpp"
#include <algorithm>
#include <vector>
#include <unordered_map>
#include <typeindex>
#include <memory>
#include <any>
#include <functional>

// Conteneur de composants avec des "trous"
template <typename T>
class ComponentArray {
    private:
        std::vector<std::shared_ptr<T>> _components;  // Peut contenir nullptr
    public:
        void insert(size_t entityId, std::shared_ptr<T> component) {
            if (entityId >= _components.size()) {
                _components.resize(entityId + 1);
            }
            _components[entityId] = component;
        }
        
        std::shared_ptr<T> get(size_t entityId) {
            if (entityId < _components.size()) {
                return _components[entityId];
            }
            return nullptr;
        }
        
        void remove(size_t entityId) {
            if (entityId < _components.size()) {
                _components[entityId] = nullptr;
            }
        }
        
        size_t size() const {
            return _components.size();
        }
        
        // Itération sur tous les composants (avec trous)
        const std::vector<std::shared_ptr<T>>& getAll() const {
            return _components;
        }

};

class Registry {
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
    public:
    Registry() : _nextEntityId(0) {}
    
    // === Gestion des entités ===
    
    Entity spawnEntity() {
        Entity entity(_nextEntityId);
        _nextEntityId++;
        _aliveEntities.push_back(entity);
        return entity;
    }    
    
    void killEntity(Entity entity) {
        size_t id = static_cast<size_t>(entity);
        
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
    
    const std::vector<Entity>& getAliveEntities() const {
        return _aliveEntities;
    }    
    
    // === Gestion des composants ===
    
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
    
    template <typename T>
    void addComponent(Entity entity, std::shared_ptr<T> component) {
        std::type_index typeIndex(typeid(T));
        
        // Récupérer le tableau de composants pour ce type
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
    
    // Récupérer tous les composants d'un type
    template <typename T>
    const std::vector<std::shared_ptr<T>>& getAllComponents() {
        std::type_index typeIndex(typeid(T));
        auto& componentArray = std::any_cast<ComponentArray<T>&>(
            _componentArrays[typeIndex]
        );    
        return componentArray.getAll();
    }    
    
    // === Gestion des systèmes ===
    
    void addSystem(std::shared_ptr<System> system) {
        _systems.push_back(system);
    }    
    
    void removeSystem(std::shared_ptr<System> system) {
        _systems.erase(
            std::remove(_systems.begin(), _systems.end(), system),
            _systems.end()
        );    
    }    
    
    void updateSystems(float deltaTime) {
        for (auto& system : _systems) {
            system->update(deltaTime, *this);
        }    
    }    
    
    // === Utilitaires ===
    
    void clear() {
        _aliveEntities.clear();
        _componentArrays.clear();
        _systems.clear();
        _eraseFunctions.clear();
        _nextEntityId = 0;
    }    
    
    size_t getEntityCount() const {
        return _aliveEntities.size();
    }    

};    


