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
        title.setFont(font);
        title.setCharacterSize(96);
        title.setString("VICTORY");
        title.setFillColor(sf::Color::Green);
        nextLevelText.setString("");
        restartText.setString("");
        quitText.setFont(font); quitText.setCharacterSize(28); quitText.setString("Quit"); quitText.setFillColor(sf::Color::White);
    }

    // Score text
    scoreText.setFont(font); scoreText.setCharacterSize(28);
    scoreText.setString(""); scoreText.setFillColor(sf::Color::White);


    playerNameText.setFont(font); playerNameText.setCharacterSize(24);
    playerNameText.setString("");
    playerNameText.setFillColor(sf::Color::White);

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
        // Allow quitting (Escape / Q / window close) even on Victory; ignore Restart/Next for Victory
        if (event.key.code == sf::Keyboard::Q || event.key.code == sf::Keyboard::Escape) {
            lastAction = EndGameAction::QUIT; return;
        }

        if (currentType == EndGameType::VICTORY) {
            // ignore other keys on victory
            return;
        }

        if (event.key.code == sf::Keyboard::R || event.key.code == sf::Keyboard::Return) {
            lastAction = EndGameAction::RESTART; return;
        } else if (event.key.code == sf::Keyboard::N) {
            lastAction = EndGameAction::NEXT_LEVEL; return;
        }
    }
    if (event.type == sf::Event::MouseButtonPressed) {
        int mx = event.mouseButton.x; int my = event.mouseButton.y;
        sf::Vector2u ws = window.getSize();
        float centerX = ws.x / 2.f; float centerY = ws.y / 2.f;

    if (currentType == EndGameType::VICTORY) {
        // For victory, only show Quit button centered
        sf::FloatRect quitRect(centerX - 80.f, centerY + 20.f - 20.f, 160.f, 48.f);
        if (quitRect.contains(static_cast<float>(mx), static_cast<float>(my))) { 
            lastAction = EndGameAction::QUIT; 
            return; 
        }
    } else {
        // For game over, show Restart and Quit buttons
        sf::FloatRect restartRect(centerX - 120.f - 60.f, centerY + 20.f - 20.f, 160.f, 48.f);
        sf::FloatRect quitRect(centerX + 120.f - 60.f, centerY + 20.f - 20.f, 160.f, 48.f);

        if (restartRect.contains(static_cast<float>(mx), static_cast<float>(my))) { lastAction = EndGameAction::RESTART; return; }
        if (quitRect.contains(static_cast<float>(mx), static_cast<float>(my))) { lastAction = EndGameAction::QUIT; return; }
    }
    }
}

void EndGameScreen::draw(sf::RenderWindow& window)
{
    if (!opened) return;
    layout(window, currentType, currentScore);

    window.draw(overlay);

    sf::Vector2u ws = window.getSize();
    float centerX = ws.x / 2.f; float centerY = ws.y / 2.f;

    if (title.getString() != "") {
        sf::FloatRect tb = title.getLocalBounds();
        title.setOrigin(tb.left + tb.width/2.f, tb.top + tb.height/2.f);
        title.setPosition(centerX, centerY - 80.f);
        window.draw(title);
    }

    if (currentType == EndGameType::VICTORY) {
        // Display the title and centered Quit button for victory
        sf::FloatRect qb = quitText.getLocalBounds();
        quitText.setOrigin(qb.left + qb.width/2.f, qb.top + qb.height/2.f);
        quitText.setPosition(centerX, centerY + 30.f);
        sf::RectangleShape quitBg(sf::Vector2f(qb.width + 40.f, qb.height + 20.f)); 
        quitBg.setOrigin(quitBg.getSize()/2.f); 
        quitBg.setPosition(centerX, centerY + 30.f); 
        quitBg.setFillColor(sf::Color(50,50,50,220)); 
        quitBg.setOutlineColor(sf::Color::White); 
        quitBg.setOutlineThickness(2.f);
        window.draw(quitBg); 
        window.draw(quitText);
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

void EndGameScreen::show(sf::RenderWindow& window, EndGameType type, int score)
{
    open(type, score, "");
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
