/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** DamageSystem.hpp
*/

#pragma once
#include "../engine/System.hpp"
#include "../engine/Registry.hpp"
#include "../components/DamageComponent.hpp"
#include "../components/HealthComponent.hpp"
#include "../components/TagComponent.hpp"


class DamageSystem : public System {
public:
    void update(float deltaTime, Registry& registry) override;
};
