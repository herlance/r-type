/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** Engine.hpp
*/
#pragma once
#include <vector>
#include <memory>
#include "Entity.hpp"
#include "System.hpp"

class Engine {
    public:
        void addEntity(std::shared_ptr<Entity> entity);
        void addSystem(std::shared_ptr<System> system);
        void update(float deltaTime);
        void clearSystems();
        const std::vector<std::shared_ptr<Entity>>& getEntities() const;
        std::vector<std::shared_ptr<Entity>>& getEntities();
        const std::vector<std::shared_ptr<System>>& getSystems() const;

    private:
        std::vector<std::shared_ptr<Entity>> _entities;
        std::vector<std::shared_ptr<System>> _systems;
};
