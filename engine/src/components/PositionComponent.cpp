/*
** EPITECH PROJECT, 2025
** PositionComponent.cpp
*/

#include "../../include/components/PositionComponent.hpp"

PositionComponent::PositionComponent(float x, float y)
    : _x(x), _y(y)
{
}

float PositionComponent::getX() const { return _x; }
float PositionComponent::getY() const { return _y; }

void PositionComponent::setX(float x) { _x = x; }
void PositionComponent::setY(float y) { _y = y; }
void PositionComponent::setPosition(float x, float y) { _x = x; _y = y; }
