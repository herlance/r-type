/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** Engine.cpp
*/

#include "../../include/engine/Engine.hpp"

void Engine::addEntity(std::shared_ptr<Entity> entity)
{
    _entities.push_back(entity);
}

void Engine::addSystem(std::shared_ptr<System> system)
{
    _systems.push_back(system);
}

void Engine::update(float deltaTime)
{
    for (auto& system : _systems) {
        std::vector<Entity*> rawEntities;
        for (auto& e : _entities)
            rawEntities.push_back(e.get());
        system->update(deltaTime, rawEntities);
    }
}

void Engine::clearSystems()
{
    _systems.clear();
}

const std::vector<std::shared_ptr<Entity>>& Engine::getEntities() const
{
    return _entities;
}

std::vector<std::shared_ptr<Entity>>& Engine::getEntities()
{
    return _entities;
}

const std::vector<std::shared_ptr<System>>& Engine::getSystems() const
{
    return _systems;
}
