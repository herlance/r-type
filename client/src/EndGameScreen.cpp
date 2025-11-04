/*
** EndGameScreen.cpp
*/
#include "../include/EndGameScreen.hpp"
#include <iostream>

EndGameScreen::EndGameScreen()
    : fontLoaded(false), lastAction(EndGameAction::NONE)
{
}

bool EndGameScreen::loadFont(const std::string& path)
{
    fontLoaded = font.loadFromFile(path);
    if (!fontLoaded) std::cerr << "EndGameScreen: failed to load font '" << path << "'\n";
    return fontLoaded;
}

void EndGameScreen::layout(sf::RenderWindow& window, EndGameType type, int score)
{
    (void)score;
    sf::Vector2u ws = window.getSize();

    overlay.setSize(sf::Vector2f(static_cast<float>(ws.x), static_cast<float>(ws.y)));
    overlay.setFillColor(sf::Color(0,0,0,180));

    if (!fontLoaded) return;

    if (type == EndGameType::GAME_OVER) {
        title.setFont(font); title.setCharacterSize(64); title.setString("GAME OVER"); title.setFillColor(sf::Color::Red);
        restartText.setFont(font); restartText.setCharacterSize(28); restartText.setString("Restart"); restartText.setFillColor(sf::Color::White);
        quitText.setFont(font); quitText.setCharacterSize(28); quitText.setString("Quit"); quitText.setFillColor(sf::Color::White);
    } else {
        title.setFont(font); title.setCharacterSize(64); title.setString("VICTORY !"); title.setFillColor(sf::Color::Green);
        nextLevelText.setFont(font); nextLevelText.setCharacterSize(28); nextLevelText.setString("Next Level"); nextLevelText.setFillColor(sf::Color::White);
        restartText.setFont(font); restartText.setCharacterSize(28); restartText.setString("Restart"); restartText.setFillColor(sf::Color::White);
        quitText.setFont(font); quitText.setCharacterSize(28); quitText.setString("Quit"); quitText.setFillColor(sf::Color::White);
    }

    // Score text
    scoreText.setFont(font); scoreText.setCharacterSize(28);
    // Do not display score on the modal per UX request: leave string empty
    scoreText.setString(""); scoreText.setFillColor(sf::Color::White);

    // Player name text
    playerNameText.setFont(font); playerNameText.setCharacterSize(24);
    // Do not display player name on the modal per UX request
    playerNameText.setString("");
    playerNameText.setFillColor(sf::Color::White);

    // Center placements will be computed when drawing
}

void EndGameScreen::open(EndGameType type, int score, const std::string& playerName)
{
    opened = true;
    currentType = type;
    currentScore = score;
    lastAction = EndGameAction::NONE;
    currentPlayerName = playerName;
}

void EndGameScreen::close()
{
    opened = false;
}

bool EndGameScreen::isOpen() const
{
    return opened;
}

void EndGameScreen::processEvent(const sf::Event& event, sf::RenderWindow& window)
{
    if (!opened) return;
    if (event.type == sf::Event::Closed) {
        lastAction = EndGameAction::QUIT;
        window.close();
        return;
    }
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::R || event.key.code == sf::Keyboard::Return) {
            lastAction = EndGameAction::RESTART; return;
        } else if (event.key.code == sf::Keyboard::Q || event.key.code == sf::Keyboard::Escape) {
            lastAction = EndGameAction::QUIT; return;
        } else if (currentType == EndGameType::VICTORY && event.key.code == sf::Keyboard::N) {
            lastAction = EndGameAction::NEXT_LEVEL; return;
        }
    }
    if (event.type == sf::Event::MouseButtonPressed) {
        int mx = event.mouseButton.x; int my = event.mouseButton.y;
        sf::Vector2u ws = window.getSize();
        float centerX = ws.x / 2.f; float centerY = ws.y / 2.f;

        // Buttons positions approximate
        sf::FloatRect restartRect(centerX - 120.f - 60.f, centerY + 20.f - 20.f, 160.f, 48.f);
        sf::FloatRect quitRect(centerX + 120.f - 60.f, centerY + 20.f - 20.f, 160.f, 48.f);
        sf::FloatRect nextRect(centerX - 120.f - 60.f, centerY + 20.f - 20.f, 160.f, 48.f);

        if (restartRect.contains(static_cast<float>(mx), static_cast<float>(my))) { lastAction = EndGameAction::RESTART; return; }
        if (quitRect.contains(static_cast<float>(mx), static_cast<float>(my))) { lastAction = EndGameAction::QUIT; return; }
        if (currentType == EndGameType::VICTORY && nextRect.contains(static_cast<float>(mx), static_cast<float>(my))) { lastAction = EndGameAction::NEXT_LEVEL; return; }
    }
}

void EndGameScreen::draw(sf::RenderWindow& window)
{
    if (!opened) return;
    layout(window, currentType, currentScore);

    // Draw overlay only (caller is responsible for drawing world underneath)
    window.draw(overlay);

    sf::Vector2u ws = window.getSize();
    float centerX = ws.x / 2.f; float centerY = ws.y / 2.f;

    if (title.getString() != "") {
        sf::FloatRect tb = title.getLocalBounds();
        title.setOrigin(tb.left + tb.width/2.f, tb.top + tb.height/2.f);
        title.setPosition(centerX, centerY - 80.f);
        window.draw(title);
    }

    // Per UX request: do not draw player name or score on the Game Over / Victory modal

    // Buttons layout
    if (currentType == EndGameType::VICTORY) {
        sf::FloatRect nextBounds = nextLevelText.getLocalBounds();
        nextLevelText.setOrigin(nextBounds.left + nextBounds.width/2.f, nextBounds.top + nextBounds.height/2.f);
        nextLevelText.setPosition(centerX - 240.f/2.f, centerY + 30.f);
        sf::RectangleShape nextBg(sf::Vector2f(nextBounds.width + 40.f, nextBounds.height + 20.f));
        nextBg.setOrigin(nextBg.getSize()/2.f);
        nextBg.setPosition(centerX - 240.f/2.f, centerY + 30.f);
        nextBg.setFillColor(sf::Color(50,50,50,220)); nextBg.setOutlineColor(sf::Color::White); nextBg.setOutlineThickness(2.f);
        window.draw(nextBg);
        window.draw(nextLevelText);

        sf::FloatRect rb = restartText.getLocalBounds();
        restartText.setOrigin(rb.left + rb.width/2.f, rb.top + rb.height/2.f);
        restartText.setPosition(centerX, centerY + 30.f);
        sf::RectangleShape restartBg(sf::Vector2f(rb.width + 40.f, rb.height + 20.f)); restartBg.setOrigin(restartBg.getSize()/2.f); restartBg.setPosition(centerX, centerY + 30.f); restartBg.setFillColor(sf::Color(50,50,50,220)); restartBg.setOutlineColor(sf::Color::White); restartBg.setOutlineThickness(2.f);
        window.draw(restartBg); window.draw(restartText);

        sf::FloatRect qb = quitText.getLocalBounds();
        quitText.setOrigin(qb.left + qb.width/2.f, qb.top + qb.height/2.f);
        quitText.setPosition(centerX + 240.f/2.f, centerY + 30.f);
        sf::RectangleShape quitBg(sf::Vector2f(qb.width + 40.f, qb.height + 20.f)); quitBg.setOrigin(quitBg.getSize()/2.f); quitBg.setPosition(centerX + 240.f/2.f, centerY + 30.f); quitBg.setFillColor(sf::Color(50,50,50,220)); quitBg.setOutlineColor(sf::Color::White); quitBg.setOutlineThickness(2.f);
        window.draw(quitBg); window.draw(quitText);
    } else {
        sf::FloatRect rb = restartText.getLocalBounds();
        restartText.setOrigin(rb.left + rb.width/2.f, rb.top + rb.height/2.f);
        restartText.setPosition(centerX - 120.f, centerY + 30.f);
        sf::RectangleShape restartBg(sf::Vector2f(rb.width + 40.f, rb.height + 20.f)); restartBg.setOrigin(restartBg.getSize()/2.f); restartBg.setPosition(centerX - 120.f, centerY + 30.f); restartBg.setFillColor(sf::Color(50,50,50,220)); restartBg.setOutlineColor(sf::Color::White); restartBg.setOutlineThickness(2.f);
        window.draw(restartBg); window.draw(restartText);

        sf::FloatRect qb = quitText.getLocalBounds();
        quitText.setOrigin(qb.left + qb.width/2.f, qb.top + qb.height/2.f);
        quitText.setPosition(centerX + 120.f, centerY + 30.f);
        sf::RectangleShape quitBg(sf::Vector2f(qb.width + 40.f, qb.height + 20.f)); quitBg.setOrigin(quitBg.getSize()/2.f); quitBg.setPosition(centerX + 120.f, centerY + 30.f); quitBg.setFillColor(sf::Color(50,50,50,220)); quitBg.setOutlineColor(sf::Color::White); quitBg.setOutlineThickness(2.f);
        window.draw(quitBg); window.draw(quitText);
    }
}

// Backwards-compatible blocking helper: open and then spin until closed (discouraged)
void EndGameScreen::show(sf::RenderWindow& window, EndGameType type, int score)
{
    open(type, score, "");
    // Blocking: process events & draw until an action is selected
    while (window.isOpen() && lastAction == EndGameAction::NONE) {
        sf::Event event;
        while (window.pollEvent(event)) {
            processEvent(event, window);
            if (lastAction != EndGameAction::NONE) break;
        }
        window.draw(overlay);
        draw(window);
        window.display();
        sf::sleep(sf::milliseconds(16));
    }
}
