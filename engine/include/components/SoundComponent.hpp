/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** SoundComponent.hpp
*/

#pragma once
#include "../engine/Component.hpp"
#include <string>

struct SoundComponent : public Component {
    std::string soundName;
    bool playOnce;

    SoundComponent(const std::string& name, bool once = true)
        : soundName(name), playOnce(once) {}
};