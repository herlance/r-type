/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** MapManager.cpp
*/

#include "../include/MapManager.hpp"

void rtype::manageViewMap(sf::Sprite &sprite_bg, sf::Vector2f &map_pos,
                   float speed, float dt, float minX)
{
    // Déplacement en pixels par seconde multiplié par dt
    if (map_pos.x > minX)
        map_pos.x -= speed * dt;

    if (map_pos.x > 0.f)
        map_pos.x = 0.f;
   // sprite_bg.setScale(1.f, 1.f);
    sprite_bg.setPosition(map_pos.x, -30.f);
}

