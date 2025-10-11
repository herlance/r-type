/*
** EPITECH PROJECT, 2025
** AnimationSystem.hpp
*/

#pragma once
#include "../engine/System.hpp"
#include "../components/AnimationComponent.hpp"
#include "../components/SpriteComponent.hpp"

class AnimationSystem : public System {
public:
    void update(float deltaTime, std::vector<Entity*>& entities) override;
};
