/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** SpriteComponent.hpp
*/

#pragma once
#include "../engine/Component.hpp"
#include <string>

struct SpriteRect { int left{0}, top{0}, width{0}, height{0}; };

struct SpriteComponent : public Component {
    std::string texturePath;
    // Région de texture courante (mise à jour par AnimationSystem)
    SpriteRect rect;
    // Mise à l'échelle d'affichage (1.0 par défaut)
    float scaleX {1.0f};
    float scaleY {1.0f};
    SpriteComponent(const std::string& path) : texturePath(path) {}
};