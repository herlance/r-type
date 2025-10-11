/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** Entity.cpp
*/

#include "../../include/engine/Entity.hpp"

Entity::Entity(size_t id) : _id(id) {}

Entity::operator size_t() const
{
    return _id;
}

bool Entity::operator==(const Entity& other) const
{
    return _id == other._id;
}

bool Entity::operator!=(const Entity& other) const
{
    return _id != other._id;
}

size_t Entity::getId() const
{
    return _id;
}
