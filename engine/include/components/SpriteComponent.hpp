/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** SpriteComponent.hpp
*/

#pragma once
#include "../engine/Component.hpp"
#include <string>

struct SpriteComponent : public Component {
    std::string texturePath;
    SpriteComponent(const std::string& path) : texturePath(path) {}
};