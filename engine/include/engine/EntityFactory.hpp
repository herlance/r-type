/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** EntityFactory.hpp
*/

#pragma once
#include <memory>
#include "Entity.hpp"

class EntityFactory {
public:
    static std::shared_ptr<Entity> createPlayer(float x, float y);
    static std::shared_ptr<Entity> createEnemy(float x, float y);
    static std::shared_ptr<Entity> createMissile(float x, float y, float vx, float vy);
    static std::shared_ptr<Entity> createPowerUp(float x, float y);
};