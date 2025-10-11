/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** VelocityComponent.cpp
*/

#include "../../include/components/VelocityComponent.hpp"

VelocityComponent::VelocityComponent(float vx, float vy)
    : _vx(vx), _vy(vy)
{
}

float VelocityComponent::getVx() const
{
    return _vx;
}

float VelocityComponent::getVy() const
{
    return _vy;
}

void VelocityComponent::setVx(float vx)
{
    _vx = vx;
}

void VelocityComponent::setVy(float vy)
{
    _vy = vy;
}

void VelocityComponent::setVelocity(float vx, float vy)
{
    _vx = vx;
    _vy = vy;
}