/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** PositionComponent.hpp
*/

#pragma once
#include "../engine/Component.hpp"

class PositionComponent : public Component {
public:
    PositionComponent(float x, float y);
    ~PositionComponent() override = default;
    
    // Getters
    float getX() const;
    float getY() const;
    
    // Setters
    void setX(float x);
    void setY(float y);
    void setPosition(float x, float y);

private:
    float _x;
    float _y;
};