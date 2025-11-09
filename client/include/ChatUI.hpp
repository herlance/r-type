#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <functional>
#include <deque>

// Pour Windows, désactiver les macros min/max qui interfèrent avec std::min/std::max
#ifdef _WIN32
    #ifndef NOMINMAX
    #  define NOMINMAX
    #endif
#endif

namespace rtype {

/**
 * @brief In-game chat overlay UI
 * 
 * Features:
 * - Toggle with 'M' key
 * - Message history display
 * - Text input for composing messages
 * - Send messages to room players
 */
class ChatUI {
public:
    struct ChatDisplayMessage {
        std::string sender;
        std::string content;
        sf::Color color;
        float timestamp;
    };

    ChatUI();
    ~ChatUI() = default;

    /**
     * @brief Initialize chat UI with window reference
     * @param window SFML window for rendering
     */
    void initialize(sf::RenderWindow& window);

    /**
     * @brief Toggle chat visibility (M key)
     */
    void toggle();

    /**
     * @brief Show chat overlay
     */
    void show();

    /**
     * @brief Hide chat overlay
     */
    void hide();

    /**
     * @brief Check if chat is visible
     */
    bool isVisible() const { return _visible; }

    /**
     * @brief Check if chat is focused (player is typing)
     */
    bool isFocused() const { return _focused; }

    /**
     * @brief Handle keyboard input events
     * @param event SFML event
     */
    void handleEvent(const sf::Event& event);

    /**
     * @brief Add message to chat history
     * @param sender Player name
     * @param content Message content
     * @param color Message color (default white)
     */
    void addMessage(const std::string& sender, const std::string& content, sf::Color color = sf::Color::White);

    /**
     * @brief Add system notification
     * @param content Notification text
     */
    void addSystemMessage(const std::string& content);

    /**
     * @brief Set callback for sending messages
     * @param callback Function called when player sends message
     */
    void setOnSendMessage(std::function<void(const std::string&)> callback);

    /**
     * @brief Update chat UI (auto-hide old messages)
     * @param deltaTime Frame delta time
     */
    void update(float deltaTime);

    /**
     * @brief Render chat overlay
     * @param window SFML window
     */
    void render(sf::RenderWindow& window);

    /**
     * @brief Clear chat history
     */
    void clear();

private:
    void updateLayout(const sf::Vector2u& windowSize);
    void updateMessageDisplay();
    void sendCurrentMessage();
    void handleTextInput(sf::Uint32 unicode);
    void handleKeyPress(sf::Keyboard::Key key);

    // UI State
    bool _visible;
    bool _focused;
    
    // Message history
    std::deque<ChatDisplayMessage> _messages;
    static constexpr size_t MAX_MESSAGES = 50;
    static constexpr size_t VISIBLE_MESSAGES = 10;
    
    // Current input
    std::string _currentInput;
    static constexpr size_t MAX_INPUT_LENGTH = 256;
    
    // Callback
    std::function<void(const std::string&)> _onSendMessage;
    
    // UI Components
    sf::Font _font;
    sf::RectangleShape _chatBackground;
    sf::RectangleShape _inputBackground;
    sf::Text _inputText;
    std::vector<sf::Text> _messageTexts;
    sf::Text _cursorText;
    
    // Layout constants
    static constexpr float CHAT_WIDTH = 400.0f;
    static constexpr float CHAT_HEIGHT = 300.0f;
    static constexpr float INPUT_HEIGHT = 30.0f;
    static constexpr float PADDING = 10.0f;
    static constexpr unsigned int FONT_SIZE = 14;
    
    // Cursor blink
    float _cursorBlinkTimer;
    bool _cursorVisible;
    static constexpr float CURSOR_BLINK_RATE = 0.5f;
};

} // namespace rtype
