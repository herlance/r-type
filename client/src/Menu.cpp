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
#include <algorithm>
#include <cstdint>
#include <string>

Menu::Menu()
: playerName(""), selectedIndex(0), action(MenuAction::NONE), caretVisible(true)
{
    if (!font.loadFromFile("ressources/Font/PressStart2P-Regular.ttf")) {
        std::cerr << "Warning: cannot load ressources/Font/PressStart2P-Regular.ttf" << std::endl;
    }

    if (bgTexture.loadFromFile("ressources/r-type.jpg")) {
        bgSprite.emplace(bgTexture);
    } else {
        std::cerr << "no menu background found" << std::endl;
    }

    if (buttonTexture.loadFromFile("ressources/button.png")) {
        hasButtonTexture = true;
    } else {
        hasButtonTexture = false;
    }

    title.setFont(font);
    title.setString("R-TYPE");
    title.setCharacterSize(80U);
    title.setFillColor(sf::Color::White);
    title.setOutlineThickness(0.f);

    startOption.setFont(font);
    startOption.setString("START");
    startOption.setCharacterSize(36U);
    startOption.setFillColor(sf::Color::White);

    quitOption.setFont(font);
    quitOption.setString("QUIT");
    quitOption.setCharacterSize(36U);
    quitOption.setFillColor(sf::Color::White);

    nameLabel.setFont(font);
    nameLabel.setString("ENTER YOUR USERNAME:");
    nameLabel.setCharacterSize(18U);
    nameLabel.setFillColor(sf::Color::White);

    nameInput.setFont(font);
    nameInput.setCharacterSize(28U);
    nameInput.setFillColor(sf::Color::Yellow);
}

void Menu::loadFont(const std::string& path)
{
    if (!font.loadFromFile(path)) {
        std::cerr << "Could not load font `" << path << "`" << std::endl;
        return;
    }
    title.setFont(font);
    startOption.setFont(font);
    quitOption.setFont(font);
    nameLabel.setFont(font);
    nameInput.setFont(font);
}

void Menu::handleEvent(const sf::Event& event, sf::RenderWindow& window)
{
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Up) {
            selectedIndex = std::max(0, selectedIndex - 1);
        } else if (event.key.code == sf::Keyboard::Down) {
            selectedIndex = std::min(1, selectedIndex + 1);
        } else if (event.key.code == sf::Keyboard::Return) {
            if (selectedIndex == 0) {
                if (!playerName.empty() && playerName.size() <= 32) {
                    action = MenuAction::START;
                } else {
                    std::cerr << "Menu Name invalid" << std::endl;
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
    } else if (event.type == sf::Event::MouseMoved) {
        sf::Vector2u winSize = window.getSize();
        float centerX = static_cast<float>(winSize.x) / 2.f;
        float centerY = static_cast<float>(winSize.y) / 2.f;
        const float btnW = 220.f;
        const float btnH = 48.f;
        const float buttonsBaseY = centerY + 40.f;
        for (int i = 0; i < 2; ++i) {
            sf::FloatRect btnRect(centerX - btnW/2.f, buttonsBaseY + i * (btnH + 50.f) - btnH/2.f, btnW, btnH);
            if (btnRect.contains(static_cast<float>(event.mouseMove.x), static_cast<float>(event.mouseMove.y))) {
                selectedIndex = i;
                break;
            }
        }
    } else if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2u winSize = window.getSize();
            float centerX = static_cast<float>(winSize.x) / 2.f;
            float centerY = static_cast<float>(winSize.y) / 2.f;
            const float btnW = 220.f;
            const float btnH = 48.f;
            const float buttonsBaseY = centerY + 40.f;
            for (int i = 0; i < 2; ++i) {
                sf::FloatRect btnRect(centerX - btnW/2.f, buttonsBaseY + i * (btnH + 50.f) - btnH/2.f, btnW, btnH);
                if (btnRect.contains(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y))) {
                    if (i == 0) {
                        // START
                        if (!playerName.empty() && playerName.size() <= 32) {
                            action = MenuAction::START;
                        }
                    } else if (i == 1) {
                        // QUIT
                        action = MenuAction::QUIT;
                    }
                }
            }
        }
    }

    nameInput.setString(playerName + (caretVisible ? "_" : ""));
}

void Menu::draw(sf::RenderWindow& window)
{
    static sf::Clock blinkClock;
    if (blinkClock.getElapsedTime().asMilliseconds() % 1000 < 500) {
        caretVisible = true;
    } else {
        caretVisible = false;
    }
    nameInput.setString(playerName + (caretVisible ? "_" : ""));

    sf::Vector2u winSize = window.getSize();
    float centerX = static_cast<float>(winSize.x) / 2.f;
    float centerY = static_cast<float>(winSize.y) / 2.f;

    if (bgSprite.has_value()) {
        auto s = *bgSprite;
        sf::Vector2u texSize = s.getTexture()->getSize();
        float scaleX = static_cast<float>(winSize.x) / static_cast<float>(texSize.x);
        float scaleY = static_cast<float>(winSize.y) / static_cast<float>(texSize.y);
        s.setScale(sf::Vector2f{scaleX, scaleY});
        s.setPosition(0.f, 0.f);
        window.draw(s);
    }

    if (rocketSprite.has_value()) {
        auto rs = *rocketSprite;
        rs.setScale(sf::Vector2f{0.65f, 0.65f});
        rs.setPosition(centerX - 380.f, centerY - 40.f);
        window.draw(rs);
    }

    {
        sf::FloatRect tb = title.getLocalBounds();
        title.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);
        title.setPosition(centerX, centerY - 240.f);
    }
    window.draw(title);

    {
        sf::FloatRect nb = nameLabel.getLocalBounds();
        nameLabel.setOrigin(nb.left, nb.top + nb.height / 2.f);
        nameLabel.setPosition(centerX - 180.f, centerY - 100.f);
    }
    window.draw(nameLabel);

    // Position le champ de saisie à droite du label "ENTER YOUR USERNAME"
    sf::FloatRect labelBounds = nameLabel.getLocalBounds();
    sf::FloatRect inputBounds = nameInput.getLocalBounds();
    nameInput.setOrigin(inputBounds.left, inputBounds.top + inputBounds.height / 2.f);
    nameInput.setPosition(centerX - 180.f + labelBounds.width + 15.f, centerY - 100.f);
    window.draw(nameInput);
    
    // Two buttons: START and QUIT
    const float btnW = 220.f;
    const float btnH = 48.f;
    std::vector<std::string> btnLabels = {"START", "QUIT"};

    const float buttonsBaseY = centerY + 40.f;
    for (int i = 0; i < 2; ++i) {
        float px = centerX;
        float py = buttonsBaseY + i * (btnH + 50.f);
        if (hasButtonTexture) {
            sf::Sprite bs(buttonTexture);
            sf::Vector2u tsize = buttonTexture.getSize();
            if (tsize.x > 0 && tsize.y > 0) {
                float sx = btnW / static_cast<float>(tsize.x);
                float sy = btnH / static_cast<float>(tsize.y);
                float s = std::max(sx, sy);
                bs.setScale(s, s);
            }
            bs.setOrigin(static_cast<float>(buttonTexture.getSize().x) / 2.f, static_cast<float>(buttonTexture.getSize().y) / 2.f);
            bs.setPosition(px, py);
            window.draw(bs);
        } else {
            sf::RectangleShape btn(sf::Vector2f(btnW, btnH));
            btn.setOrigin(btnW / 2.f, btnH / 2.f);
            btn.setPosition(px, py);
            btn.setFillColor(sf::Color(240, 140, 60));
            btn.setOutlineThickness(4.f);
            btn.setOutlineColor(sf::Color(160, 40, 120));
            window.draw(btn);
        }

    sf::Text btnText;
    btnText.setFont(font);
    btnText.setCharacterSize(26U);
        btnText.setString(btnLabels[i]);
        sf::FloatRect tb = btnText.getLocalBounds();
        btnText.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);
        btnText.setPosition(px, py);
        if (selectedIndex == i) btnText.setFillColor(sf::Color::Yellow);
        else btnText.setFillColor(sf::Color::White);
        window.draw(btnText);
    }
}

MenuAction Menu::getAction() const
{
    return action;
}

std::string Menu::getPlayerName() const
{
    return playerName;
}

void Menu::resetAction()
{
    action = MenuAction::NONE;
}
