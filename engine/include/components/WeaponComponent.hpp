/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** WeaponComponent.hpp
*/

#pragma once
#include "../engine/Component.hpp"

struct WeaponComponent : public Component {
    float fireRate;
    float cooldown;

    WeaponComponent(float fireRate, float cooldown) : fireRate(fireRate), cooldown(cooldown) {}
};
