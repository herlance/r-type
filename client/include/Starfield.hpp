/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Starfield.hpp
*/

#ifndef STARFIELD_HPP
    #define STARFIELD_HPP
    #pragma once
    #include <SFML/Graphics.hpp>
    #include <vector>

struct Star {
    sf::Vector2f pos;
    float speed;
};

class Starfield {
    public:
        Starfield(unsigned int numStars, float width, float height);
        void update(float dt);
        void draw(sf::RenderWindow& window);

    private:
        std::vector<Star> stars;
        float screenWidth;
        float screenHeight;
};

#endif

