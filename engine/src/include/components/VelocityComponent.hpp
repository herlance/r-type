/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** VelocityComponent.hpp
*/

#pragma once
#include "../engine/Component.hpp"

struct VelocityComponent : public Component {
    float vx;
    float vy;
    VelocityComponent(float vx = 0, float vy = 0) : vx(vx), vy(vy) {}
};