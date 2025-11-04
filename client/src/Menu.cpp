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
    // Load font (optional)
    if (!font.loadFromFile("ressources/font.ttf")) {
        std::cerr << "Warning: cannot load ressources/font.ttf" << std::endl;
    }

    // Background - try a dedicated menu bg, fallback to map
    if (bgTexture.loadFromFile("ressources/menu_bg.png")) {
        bgSprite.emplace(bgTexture);
    } else if (bgTexture.loadFromFile("ressources/r-type.jpg")) {
        bgSprite.emplace(bgTexture);
    } else {
        std::cerr << "Warning: no menu background found (menu_bg.png or r-type.jpg)" << std::endl;
    }

    // Rocket decorative sprite - try rocket, fallback to player
    if (!rocketTexture.loadFromFile("ressources/rocket.png")) {
        if (!rocketTexture.loadFromFile("ressources/player.png")) {
            std::cerr << "Warning: cannot load rocket/player sprite" << std::endl;
        }
    }
    rocketSprite.emplace(rocketTexture);

    // Title
    title.setFont(font);
    title.setString("R-TYPE");
    title.setCharacterSize(96U);
    title.setFillColor(sf::Color::White);
    title.setOutlineColor(sf::Color(100, 0, 255));
    title.setOutlineThickness(3.f);

    // Start/quit options (we'll render three decorative START buttons but keep logic simple)
    startOption.setFont(font);
    startOption.setString("START");
    startOption.setCharacterSize(40U);
    startOption.setFillColor(sf::Color::White);

    quitOption.setFont(font);
    quitOption.setString("QUIT");
    quitOption.setCharacterSize(40U);
    quitOption.setFillColor(sf::Color::White);

    // Prompt + input
    nameLabel.setFont(font);
    nameLabel.setString("ENTER YOUR USERNAME :");
    nameLabel.setCharacterSize(30U);
    nameLabel.setFillColor(sf::Color::White);

    nameInput.setFont(font);
    nameInput.setCharacterSize(28U);
    nameInput.setFillColor(sf::Color::Yellow);
}

void Menu::loadFont(const std::string& path)
{
    if (!font.loadFromFile(path)) {
        std::cerr << "Menu Could not load font `" << path << "`" << std::endl;
        return;
    }
    title.setFont(font);
    startOption.setFont(font);
    quitOption.setFont(font);
    nameLabel.setFont(font);
    nameInput.setFont(font);
}

void Menu::handleEvent(const sf::Event& event)
{
    // Debug: trace events received by the menu (helps diagnose focus / text input issues)
    if (event.type == sf::Event::KeyPressed) {
        std::cout << "[Menu] KeyPressed code=" << static_cast<int>(event.key.code) << " currentName='" << playerName << "'\n";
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
        std::cout << "[Menu] TextEntered unicode=" << unicode << " ('" << static_cast<char>(unicode) << "')" << std::endl;
        if (unicode >= 32 && unicode < 127) {
            if (playerName.size() < 32) {
                playerName.push_back(static_cast<char>(unicode));
            }
        }
    }
    // Update colours for two options
    if (selectedIndex == 0) {
        startOption.setFillColor(sf::Color::Yellow);
        quitOption.setFillColor(sf::Color::White);
    } else if (selectedIndex == 1) {
        startOption.setFillColor(sf::Color::White);
        quitOption.setFillColor(sf::Color::Yellow);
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

    // Debug: show current playerName when drawing the menu
    // (useful to verify that text events update the field)
    // Note: keep this fairly low-volume to avoid spamming logs -> print only once per draw cycle
    std::cout << "[Menu] draw currentName='" << playerName << "' selectedIndex=" << selectedIndex << "\n";
    sf::Vector2u winSize = window.getSize();
    float centerX = static_cast<float>(winSize.x) / 2.f;
    float centerY = static_cast<float>(winSize.y) / 2.f;

    // Draw background if available (scale to fit)
    if (bgSprite.has_value()) {
        auto s = *bgSprite;
        sf::Vector2u texSize = s.getTexture()->getSize();
        float scaleX = static_cast<float>(winSize.x) / static_cast<float>(texSize.x);
        float scaleY = static_cast<float>(winSize.y) / static_cast<float>(texSize.y);
        s.setScale(sf::Vector2f{scaleX, scaleY});
        s.setPosition(0.f, 0.f);
        window.draw(s);
    }

    // Draw rocket on the left
    if (rocketSprite.has_value()) {
        auto rs = *rocketSprite;
        rs.setScale(sf::Vector2f{0.75f, 0.75f});
        rs.setPosition(centerX - 420.f, centerY - 40.f);
        window.draw(rs);
    }

    // Title centered near top
    {
        sf::FloatRect tb = title.getLocalBounds();
        title.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);
        title.setPosition(centerX, centerY - 200.f);
    }
    window.draw(title);

    // Prompt
    {
        sf::FloatRect nb = nameLabel.getLocalBounds();
        nameLabel.setOrigin(nb.left + nb.width / 2.f, nb.top + nb.height / 2.f);
        nameLabel.setPosition(centerX, centerY - 80.f);
    }
    window.draw(nameLabel);

    // Input field (draw a rounded-ish rect then text)
    sf::RectangleShape inputBg(sf::Vector2f(480.f, 48.f));
    inputBg.setOrigin(inputBg.getSize().x / 2.f, inputBg.getSize().y / 2.f);
    // Push the input slightly higher so START sits lower
    inputBg.setPosition(centerX, centerY - 40.f);
    inputBg.setFillColor(sf::Color(20, 20, 30, 200));
    inputBg.setOutlineThickness(3.f);
    inputBg.setOutlineColor(sf::Color(200, 140, 40));
    window.draw(inputBg);

    nameInput.setPosition(centerX - 220.f, centerY - 58.f + 8.f);
    window.draw(nameInput);
    // Two stacked buttons: START and QUIT
    const float btnW = 320.f;
    const float btnH = 64.f;
    std::vector<std::string> btnLabels = {"START", "QUIT"};
    // Start lower so it's visually separated from the username input (matches mockup)
    const float buttonsBaseY = centerY + 90.f;
    for (int i = 0; i < 2; ++i) {
        sf::RectangleShape btn(sf::Vector2f(btnW, btnH));
        btn.setOrigin(btnW / 2.f, btnH / 2.f);
        btn.setPosition(centerX, buttonsBaseY + i * (btnH + 18.f));
        btn.setFillColor(sf::Color(240, 140, 60));
        btn.setOutlineThickness(4.f);
        btn.setOutlineColor(sf::Color(160, 40, 120));
        window.draw(btn);

        sf::Text btnText;
        btnText.setFont(font);
        btnText.setCharacterSize(36U);
        btnText.setString(btnLabels[i]);
        sf::FloatRect tb = btnText.getLocalBounds();
        btnText.setOrigin(tb.left + tb.width / 2.f, tb.top + tb.height / 2.f);
        btnText.setPosition(btn.getPosition());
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
