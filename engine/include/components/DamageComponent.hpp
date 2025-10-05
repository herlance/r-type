/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** DamageComponent.hpp
*/

#pragma once
#include "../engine/Component.hpp"

struct DamageComponent : public Component {
    int damage;

    DamageComponent(int damage) : damage(damage) {}
};
