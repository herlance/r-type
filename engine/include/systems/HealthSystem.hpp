/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** HealthSystem.hpp
*/

#pragma once
#include "../engine/System.hpp"
#include "../engine/Registry.hpp"
#include <functional>

class HealthSystem : public System {
public:
    using PlayerDeathCallback = std::function<void(Entity player)>;
    
    void update(float deltaTime, Registry& registry) override;
    void setPlayerDeathCallback(PlayerDeathCallback callback) { _onPlayerDeath = callback; }

private:
    PlayerDeathCallback _onPlayerDeath;
};
