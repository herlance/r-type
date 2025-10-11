/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** VelocityComponent.hpp
*/

#pragma once
#include "../engine/Component.hpp"

class VelocityComponent : public Component {
public:
    VelocityComponent(float vx = 0, float vy = 0);
    ~VelocityComponent() override = default;
    
    // Getters
    float getVx() const;
    float getVy() const;
    
    // Setters
    void setVx(float vx);
    void setVy(float vy);
    void setVelocity(float vx, float vy);

private:
    float _vx;
    float _vy;
};