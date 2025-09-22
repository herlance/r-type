/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** HUD.hpp
*/

#ifndef HUD_HPP
    #define HUD_HPP
    #pragma once
    #include <SFML/Graphics.hpp>
    #include <string>

class HUD {
public:
    HUD();
    void loadFont(const std::string& path);

    void setScore(int score);
    void setLives(int lives);
    void setPing(int ms);

    void draw(sf::RenderWindow& window);

private:
    sf::Font font;
    sf::Text scoreText;
    sf::Text livesText;
    sf::Text pingText;
};
#endif
