/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** ScoreSystem.hpp
*/

#pragma once
#include "../engine/System.hpp"
#include "../components/ScoreComponent.hpp"
#include "../components/TagComponent.hpp"


class ScoreSystem : public System {
public:
    void update(float deltaTime, std::vector<Entity*>& entities) override;
};
