/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** System.hpp
*/

// include/engine/System.hpp
#pragma once
#include <vector>
#include "Entity.hpp"

class System {
    public:
        virtual ~System() = default;
        virtual void update(float deltaTime, std::vector<Entity*>& entities) = 0;
};
