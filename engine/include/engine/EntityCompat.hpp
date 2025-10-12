/*
** EPITECH PROJECT, 2025
** EntityCompat.hpp - Compatibilité entre les deux versions d'Entity
*/

#pragma once
#include <memory>
#include <unordered_map>
#include <typeindex>

class Component;

// Version client d'Entity avec getComponent<>()
class EntityClient {
public:
    EntityClient() = default;
    ~EntityClient() = default;
    
    template<typename T>
    void addComponent(std::shared_ptr<T> component) {
        _components[std::type_index(typeid(T))] = component;
    }
    
    template<typename T>
    std::shared_ptr<T> getComponent() {
        auto it = _components.find(std::type_index(typeid(T)));
        if (it != _components.end()) {
            return std::static_pointer_cast<T>(it->second);
        }
        return nullptr;
    }
    
    template<typename T>
    bool hasComponent() {
        return _components.find(std::type_index(typeid(T))) != _components.end();
    }
    
    void removeComponent(std::type_index type) {
        _components.erase(type);
    }
    
    bool isMarkedForRemoval() const { return _markedForRemoval; }
    void markForRemoval() { _markedForRemoval = true; }

private:
    std::unordered_map<std::type_index, std::shared_ptr<Component>> _components;
    bool _markedForRemoval = false;
};

// Alias pour compatibilité
using Entity = EntityClient;
