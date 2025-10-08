/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** CollisionComponent.hpp
*/

#pragma once

#include "../engine/Component.hpp"
#include <unordered_set>

class Entity;

struct CollisionComponent : public Component {
    float width;
    float height;
    bool isColliding {false};
    std::unordered_set<Entity*> collidingWith;

    CollisionComponent(float width, float height)
        : width(width), height(height) {}

    void reset()
    {
        isColliding = false;
        collidingWith.clear();
    }
};
