/* ------------------------------------------------------------------------------------ *
 *                                                                                      *
 * EPITECH PROJECT - Wed, Oct, 2025                                                     *
 * Title           - G-CPP-500-COT-5-1-rtype-4                                          *
 * Description     -                                                                    *
 *     SpiteAnimation                                                                   *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ *
 *                                                                                      *
 *       _|_|_|_|  _|_|_|    _|_|_|  _|_|_|_|_|  _|_|_|_|    _|_|_|  _|    _|           *
 *       _|        _|    _|    _|        _|      _|        _|        _|    _|           *
 *       _|_|_|    _|_|_|      _|        _|      _|_|_|    _|        _|_|_|_|           *
 *       _|        _|          _|        _|      _|        _|        _|    _|           *
 *       _|_|_|_|  _|        _|_|_|      _|      _|_|_|_|    _|_|_|  _|    _|           *
 *                                                                                      *
 * ------------------------------------------------------------------------------------ */


#include "../include/SpriteAnimation.hpp"
#include <iostream>

SpriteAnimation::SpriteAnimation()
: frameWidth(0), frameHeight(0), frameCount(0),
  currentFrame(0), frameDuration(0.1f), elapsedTime(0.f),
  looping(true), playing(true), startX(0), startY(0), nbCols(1)
{}

bool SpriteAnimation::load(const std::string& filepath,
                           int frameW, int frameH,
                           int count, float duration,
                           int sx, int sy) 
{
    if (!texture.loadFromFile(filepath)) {
        std::cerr << "Erreur: impossible de charger " << filepath << std::endl;
        return false;
    }

    frameWidth = frameW;
    frameHeight = frameH;
    frameCount = count;
    frameDuration = duration;
    startX = sx;
    startY = sy;

    nbCols = texture.getSize().x / frameWidth;

    sprite.setTexture(texture);
    sprite.setTextureRect(sf::IntRect(startX, startY, frameWidth, frameHeight));

    return true;
}

void SpriteAnimation::update(float dt) 
{
    if (!playing) return;

    elapsedTime += dt;
    while (elapsedTime >= frameDuration) {
        elapsedTime -= frameDuration;
        currentFrame = (currentFrame + 1) % frameCount;

        int col = currentFrame % nbCols;
        int row = currentFrame / nbCols;

        int left = startX + col * frameWidth;
        int top  = startY + row * frameHeight;

        sprite.setTextureRect(sf::IntRect(left, top, frameWidth, frameHeight));
    }
}

void SpriteAnimation::draw(sf::RenderWindow& window) 
{
    window.draw(sprite);
}

void SpriteAnimation::setPosition(float x, float y) 
{
    sprite.setPosition(x, y);
}

void SpriteAnimation::setScale(float sx, float sy) 
{
    sprite.setScale(sx, sy);
}

void SpriteAnimation::setLoop(bool loop) 
{
    looping = loop;
}

void SpriteAnimation::restart() 
{
    currentFrame = 0;
    elapsedTime = 0.f;
    playing = true;
    sprite.setTextureRect(sf::IntRect(startX, startY, frameWidth, frameHeight));
}

void SpriteAnimation::stop() 
{
    playing = false;
}

void SpriteAnimation::play() 
{
    playing = true;
}

