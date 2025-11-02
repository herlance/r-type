/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Menu.cpp
*/

#include "../include/Menu.hpp"
#include <iostream>
#include <cmath>
#include <ctime>

Menu::Menu()
: playerName(""), selectedIndex(0), action(MenuAction::NONE), caretVisible(true)
{
    // Default font will be loaded via loadFont; if not, use system default
    if (!font.loadFromFile("ressources/font.ttf")) {
        std::cerr << "[Menu] Warning: cannot load ressources/font.ttf" << std::endl;
    }

    title.setFont(font);
    title.setString("R-TYPE");
    title.setCharacterSize(72U);
    title.setFillColor(sf::Color::Cyan);
    title.setStyle(sf::Text::Bold);
    title.setPosition(200.f, 40.f);

    startOption.setFont(font);
    startOption.setString("Play");
    startOption.setCharacterSize(36U);
    startOption.setFillColor(sf::Color::White);
    startOption.setPosition(360.f, 220.f);

    quitOption.setFont(font);
    quitOption.setString("Quit");
    quitOption.setCharacterSize(36U);
    quitOption.setFillColor(sf::Color::White);
    quitOption.setPosition(360.f, 300.f);

    nameLabel.setFont(font);
    nameLabel.setString("Player name:");
    nameLabel.setCharacterSize(24U);
    nameLabel.setFillColor(sf::Color::White);
    nameLabel.setPosition(250.f, 140.f);

    nameInput.setFont(font);
    nameInput.setCharacterSize(24U);
    nameInput.setFillColor(sf::Color::Yellow);
    nameInput.setPosition(420.f, 140.f);
}

void Menu::loadFont(const std::string& path)
{
    if (!font.loadFromFile(path)) {
        std::cerr << "[Menu] Could not load font `" << path << "`" << std::endl;
        return;
    }
    // update texts to use new font
    title.setFont(font);
    startOption.setFont(font);
    quitOption.setFont(font);
    nameLabel.setFont(font);
    nameInput.setFont(font);
}

void Menu::handleEvent(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Up) {
            selectedIndex = std::max(0, selectedIndex - 1);
        } else if (event.key.code == sf::Keyboard::Down) {
            selectedIndex = std::min(1, selectedIndex + 1);
        } else if (event.key.code == sf::Keyboard::Return) {
            if (selectedIndex == 0) {
                // Play pressed: validate name and set action
                if (!playerName.empty() && playerName.size() <= 32) {
                    action = MenuAction::START;
                } else {
                    std::cerr << "[Menu] Name invalid (empty or too long)" << std::endl;
                }
            } else if (selectedIndex == 1) {
                action = MenuAction::QUIT;
            }
        } else if (event.key.code == sf::Keyboard::BackSpace) {
            if (!playerName.empty()) playerName.pop_back();
        }
    } else if (event.type == sf::Event::TextEntered) {
        uint32_t unicode = event.text.unicode;
        if (unicode >= 32 && unicode < 127) {
            if (playerName.size() < 32) {
                playerName.push_back(static_cast<char>(unicode));
            }
        }
    }

    // Update visuals depending on selected index
    if (selectedIndex == 0) {
        startOption.setFillColor(sf::Color::Yellow);
        quitOption.setFillColor(sf::Color::White);
    } else if (selectedIndex == 1) {
        startOption.setFillColor(sf::Color::White);
        quitOption.setFillColor(sf::Color::Yellow);
    }

    // Handle caret blinking (simple timer)
    // We'll update caretTimer in draw; keep placeholder for immediate update
    nameInput.setString(playerName + (caretVisible ? "_" : ""));
}

void Menu::draw(sf::RenderWindow& window)
{
    // Blink caret: toggle every 500ms
    static sf::Clock blinkClock;
    if (blinkClock.getElapsedTime().asMilliseconds() % 1000 < 500) {
        caretVisible = true;
    } else {
        caretVisible = false;
    }
    nameInput.setString(playerName + (caretVisible ? "_" : ""));

    window.draw(title);
    window.draw(nameLabel);
    window.draw(nameInput);
    window.draw(startOption);
    window.draw(quitOption);
}

MenuAction Menu::getAction() const
{
    return action;
}

std::string Menu::getPlayerName() const
{
    return playerName;
}
