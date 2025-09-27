/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** HealthComponent.hpp
*/

#pragma once
#include "../engine/Component.hpp"

struct HealthComponent : public Component {
    int health;
    int maxHealth;
    HealthComponent(int h, int maxH) : health(h), maxHealth(maxH) {}
};