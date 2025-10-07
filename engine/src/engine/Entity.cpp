/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** Entity.cpp
*/

#include "../../include/engine/Entity.hpp"

Entity::Entity() = default;

// Marque l'entité pour suppression lors du prochain passage du CleanupSystem.
void Entity::markForRemoval()
{
    _pendingRemoval = true;
}

// Indique si l'entité doit être retirée du monde.
bool Entity::isMarkedForRemoval() const
{
    return _pendingRemoval;
}
