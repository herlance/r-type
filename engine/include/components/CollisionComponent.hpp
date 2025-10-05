/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** CollisionComponent.hpp
*/

#pragma once
#include "../engine/Component.hpp"

struct CollisionComponent : public Component {
    float width;
    float height;

    CollisionComponent(float width, float height) : width(width), height(height) {}
};
