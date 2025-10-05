/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** Entity.hpp
*/

#pragma once
#include <unordered_map>
#include <typeindex>
#include <memory>

class Component;

class Entity {
    public:
        Entity();
        
        template<typename T>
        void addComponent(std::shared_ptr<T> component) {
            static_assert(std::is_base_of_v<Component, T>, "T must derive from Component");
            _components[std::type_index(typeid(T))] = component;
        }

        template<typename T>
        T* getComponent() {
            static_assert(std::is_base_of_v<Component, T>, "T must derive from Component");
            auto it = _components.find(std::type_index(typeid(T)));
            if (it != _components.end()) {
                return static_cast<T*>(it->second.get());
            }
            return nullptr;
        }

    private:
        std::unordered_map<std::type_index, std::shared_ptr<Component>> _components;
};
