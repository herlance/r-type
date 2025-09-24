/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** PositionComponent.hpp
*/

#pragma once
#include "../engine/Component.hpp"

struct PositionComponent : public Component {
    float x;
    float y;
    PositionComponent(float x = 0, float y = 0) : x(x), y(y) {}
};