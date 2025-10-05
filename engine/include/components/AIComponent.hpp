/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** AIComponent.hpp
*/

#pragma once
#include "../engine/Component.hpp"
#include <string>

struct AIComponent : public Component {
    std::string behavior;

    AIComponent(std::string behavior) : behavior(behavior) {}
};
