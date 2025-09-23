/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** GameState.hpp
*/

#pragma once

#include "EntityManager.hpp"
#include "ComponentManager.hpp"
#include "SystemManager.hpp"
#include "Snapshot.hpp"
#include <unordered_map>

class GameState {
public:
    GameState();
    ~GameState();

    void init();
    void update(float deltaTime);

    int createPlayerEntity();
    void removeEntity(int entityId);

    // Gestion du score et stats
    void addScore(int clientId, int points);
    int getScore(int clientId) const;

    void decreaseLife(int clientId);
    int getLives(int clientId) const;

    Snapshot buildSnapshot() const;

private:
    EntityManager _entities;
    ComponentManager _components;
    SystemManager _systems;

    // Données supplémentaires
    std::unordered_map<int, int> _scores; // clientId → score
    std::unordered_map<int, int> _lives;  // clientId → nombre de vies
};
