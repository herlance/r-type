/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** TimerComponent.hpp
*/

#pragma once
#include "../engine/Component.hpp"

struct TimerComponent : public Component {
    float duration;
    float elapsed;

    TimerComponent(float duration, float elapsed) : duration(duration), elapsed(elapsed) {}
};
