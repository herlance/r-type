/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Renderer.hpp
*/

#ifndef RENDERER_HPP
    #define RENDERER_HPP
    #pragma once
    #include <cstdint>
    #include <SFML/Graphics.hpp>
    #include <string>
    #include <unordered_map>

struct RenderEntity {
    uint32_t id;
    sf::Vector2f pos;
    sf::Vector2f prevPos;   // pour interpolation
    std::string spriteKey;  // clé vers une texture
    float rotation;
};

class Renderer {
public:
    Renderer(sf::RenderWindow& window);

    void loadTexture(const std::string& key, const std::string& path);
    void addEntity(uint32_t id, const std::string& spriteKey);
    void removeEntity(uint32_t id);
    void updateEntity(uint32_t id, const sf::Vector2f& newPos);

    void drawBackground(float dt);            // Starfield
    void drawEntities(float alpha);           // interpolation & affichage entités
    void drawHUD(int score, int lives, int ping);

private:
    sf::RenderWindow& window;
    std::unordered_map<std::string, sf::Texture> textures;
    std::unordered_map<uint32_t, RenderEntity> entities;
};

#endif
