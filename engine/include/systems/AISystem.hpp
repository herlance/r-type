/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** AISystem.hpp
*/

#pragma once
#include "../engine/System.hpp"
#include "../engine/Registry.hpp"
#include "../components/AIComponent.hpp"
#include "../components/VelocityComponent.hpp"
#include "../components/PositionComponent.hpp"


class AISystem : public System {
public:
    void update(float deltaTime, Registry& registry) override;
};
