/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** SpriteAnimation.hpp
*/

#ifndef SPRITEANIMATION_HPP
    #define SPRITEANIMATION_HPP
    #pragma once
    #include <SFML/Graphics.hpp>
    #include <string>

class SpriteAnimation {
public:
    SpriteAnimation();

    bool load(const std::string& filepath,
              int frameW, int frameH,
              int count, float duration,
              int sx = 0, int sy = 0);

    void update(float dt);
    void draw(sf::RenderWindow& window);

    void setPosition(float x, float y);
    void setScale(float sx, float sy);
    void setLoop(bool loop);
    void restart();
    void stop();
    void play();

private:
    sf::Texture texture;
    sf::Sprite sprite;
    int frameWidth;
    int frameHeight;
    int frameCount;
    int currentFrame;
    float frameDuration;
    float elapsedTime;
    bool looping;
    bool playing;
    int startX;
    int startY;
    int nbCols;
};

#endif
