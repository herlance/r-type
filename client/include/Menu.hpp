/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Menu.hpp
*/

#ifndef MENU_HPP
    #define MENU_HPP
    #pragma once
    #include <SFML/Graphics.hpp>
    #include <string>
    #include <vector>
    #include <optional>

enum class MenuAction { NONE, START, QUIT };

class Menu {
public:
    Menu();
    void loadFont(const std::string& path);
    void handleEvent(const sf::Event& event, sf::RenderWindow& window);
    void draw(sf::RenderWindow& window);

    MenuAction getAction() const;
    std::string getPlayerName() const;
    void resetAction();

private:
    sf::Font font;
    sf::Text title;
    sf::Text startOption;
    sf::Text quitOption;
    sf::Text nameLabel;
    sf::Text nameInput;
    // Background and decorative sprite (rocket)
    sf::Texture bgTexture;
    std::optional<sf::Sprite> bgSprite;
    sf::Texture rocketTexture;
    std::optional<sf::Sprite> rocketSprite;
    sf::Texture buttonTexture;
    bool hasButtonTexture = false;
    std::string playerName;
    int selectedIndex;
    MenuAction action = MenuAction::NONE;
    bool caretVisible = true;
};
#endif
