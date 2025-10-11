#pragma once
#include "Entity.hpp"
#include "Component.hpp"
#include "System.hpp"
#include "ComponentArray.hpp"
#include <vector>
#include <unordered_map>
#include <typeindex>
#include <memory>
#include <any>
#include <functional>

class Registry {
public:
    Registry();
    ~Registry() = default;
    
    // === Gestion des entités ===
    Entity spawnEntity();
    void killEntity(Entity entity);
    const std::vector<Entity>& getAliveEntities() const;
    size_t getEntityCount() const;
    
    // === Gestion des composants ===
    
    // Enregistrer un type de composant (template dans .hpp)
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
};  