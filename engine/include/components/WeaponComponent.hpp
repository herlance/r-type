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
    float projectileSpeed;
    float spawnOffsetX;
    float spawnOffsetY;
    int projectileDamage;
    bool trigger;
    int pendingBulletId;

    WeaponComponent(float fireRate = 4.0f,
                    float cooldown = 0.0f,
                    float projectileSpeed = 500.0f,
                    float spawnOffsetX = 48.0f,
                    float spawnOffsetY = 16.0f,
                    int projectileDamage = 1)
        : fireRate(fireRate)
        , cooldown(cooldown)
        , projectileSpeed(projectileSpeed)
        , spawnOffsetX(spawnOffsetX)
        , spawnOffsetY(spawnOffsetY)
        , projectileDamage(projectileDamage)
        , trigger(false)
        , pendingBulletId(-1)
    {}
};
