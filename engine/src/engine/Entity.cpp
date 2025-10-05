/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** Entity.cpp
*/

#include "../../include/engine/Entity.hpp"

Entity::Entity() {}

template<typename T>
void Entity::addComponent(std::shared_ptr<T> component)
{
    _components[typeid(T)] = component;
}

template<typename T>
T* Entity::getComponent()
{
    auto it = _components.find(typeid(T));
    if (it != _components.end())
        return dynamic_cast<T*>(it->second.get());
    return nullptr;
}
