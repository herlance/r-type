/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** AIComponent.hpp
*/

#pragma once
#include "../engine/Component.hpp"
#include <string>

struct AIComponent : public Component {
    std::string behavior;
    float shootCooldown;      // Cooldown actuel avant le prochain tir
    float shootInterval;      // Intervalle entre les tirs (en secondes)
    bool canShoot;            // Si l'ennemi peut tirer

    AIComponent(std::string behavior, float shootInterval = 2.0f) 
        : behavior(behavior)
        , shootCooldown(0.0f)
        , shootInterval(shootInterval)
        , canShoot(true) {}
};
