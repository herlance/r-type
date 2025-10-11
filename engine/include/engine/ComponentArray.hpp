/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** ComponentArray.hpp
*/

#pragma once
#include <vector>
#include <memory>

// Conteneur de composants avec des "trous" (sparse array)
template <typename T>
class ComponentArray {
public:
    ComponentArray() = default;
    
    void insert(size_t entityId, std::shared_ptr<T> component) {
        if (entityId >= _components.size()) {
            _components.resize(entityId + 1);
        }
        _components[entityId] = component;
    }
    
    std::shared_ptr<T> get(size_t entityId) const {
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
    
    const std::vector<std::shared_ptr<T>>& getAll() const {
        return _components;
    }

private:
    std::vector<std::shared_ptr<T>> _components;  // Peut contenir nullptr
};