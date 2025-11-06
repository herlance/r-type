/*
** EndGameScreen.hpp
** Simple modal for Game Over / Victory screens
*/
#pragma once
#include <SFML/Graphics.hpp>

enum class EndGameType {
    GAME_OVER,
    VICTORY
};

enum class EndGameAction {
    NONE,
    RESTART,
    QUIT,
    NEXT_LEVEL
};

class EndGameScreen {
public:
    EndGameScreen();
    bool loadFont(const std::string& path);
    // Non-blocking API: open modal, then caller should forward events and draw each frame
    void open(EndGameType type, int score, const std::string& playerName = "");
    void close();
    bool isOpen() const;
    // Process a window event (should be called from the main event loop)
    void processEvent(const sf::Event& event, sf::RenderWindow& window);
    // Draw overlay and controls (call during render step)
    void draw(sf::RenderWindow& window);
    // Convenience blocking helper (keeps previous semantics)
    void show(sf::RenderWindow& window, EndGameType type, int score);
    EndGameAction getAction() const { return lastAction; }

private:
    sf::Font font;
    bool fontLoaded;
    sf::Text title;
    sf::Text scoreText;
    sf::Text playerNameText;
    sf::Text restartText;
    sf::Text quitText;
    sf::Text nextLevelText;
    sf::RectangleShape overlay;
    EndGameAction lastAction;

    void layout(sf::RenderWindow& window, EndGameType type, int score);
    bool opened = false;
    EndGameType currentType;
    int currentScore = 0;
    std::string currentPlayerName;
};
