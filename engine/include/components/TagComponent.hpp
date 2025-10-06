/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** TagComponent.hpp
*/

#pragma once
#include "../engine/Component.hpp"
#include <string>

struct TagComponent : public Component {
    std::string tag;

    TagComponent(std::string tag) : tag(tag) {}
};
