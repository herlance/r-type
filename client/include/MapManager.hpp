/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** MapManager.hpp
*/

#ifndef MAPMANAGER_HPP
#define MAPMANAGER_HPP
#pragma once

#include <SFML/Graphics.hpp>

namespace rtype {

    void manageViewMap(sf::Sprite &sprite_bg, sf::Vector2f &map_pos,
                   float speed, float dt, float minX = -14000.1f);

} // namespace rtype

#endif
