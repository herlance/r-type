/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** ScoreComponent.hpp
*/

#pragma once
#include "../engine/Component.hpp"

struct ScoreComponent : public Component {
    int score;

    ScoreComponent(int score) : score(score) {}
};
