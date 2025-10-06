/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** NetworkSystem.hpp
*/

#pragma once
#include "../engine/System.hpp"
#include "../components/NetworkComponent.hpp"
#include "../components/PositionComponent.hpp"
#include "../components/VelocityComponent.hpp"


class NetworkSystem : public System {
public:
    void update(float deltaTime, std::vector<Entity*>& entities) override;
};
