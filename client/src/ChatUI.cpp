#include "ChatUI.hpp"
#include <iostream>

namespace rtype
{

    ChatUI::ChatUI()
        : _visible(false), _focused(false), _currentInput(""), _cursorBlinkTimer(0.0f), _cursorVisible(true)
    {
    }

    void ChatUI::initialize(sf::RenderWindow &window)
    {
        // Load font (use same font as game)
        if (!_font.loadFromFile("ressources/font.ttf"))
        {
            std::cerr << "[ChatUI] ERROR: Could not load ressources/font.ttf" << std::endl;
            std::cerr << "[ChatUI] Chat UI will not display correctly!" << std::endl;
        }
        else
        {
            std::cout << "[ChatUI] Font loaded successfully" << std::endl;
        }

        // Setup chat background (semi-transparent black)
        _chatBackground.setFillColor(sf::Color(0, 0, 0, 180));
        _chatBackground.setOutlineColor(sf::Color(100, 100, 100, 200));
        _chatBackground.setOutlineThickness(2.0f);

        // Setup input background
        _inputBackground.setFillColor(sf::Color(20, 20, 20, 220));
        _inputBackground.setOutlineColor(sf::Color(150, 150, 150, 255));
        _inputBackground.setOutlineThickness(2.0f);

        // Setup input text
        _inputText.setFont(_font);
        _inputText.setCharacterSize(FONT_SIZE);
        _inputText.setFillColor(sf::Color::White);

        // Setup cursor
        _cursorText.setFont(_font);
        _cursorText.setCharacterSize(FONT_SIZE);
        _cursorText.setFillColor(sf::Color::White);
        _cursorText.setString("|");

        // Update layout AFTER setting up shapes
        updateLayout(window.getSize());

        // Add welcome messages
        addSystemMessage("=== CHAT READY ===");
        addSystemMessage("Press Enter to open/close chat");
        addSystemMessage("When focused, Enter sends message");
        addSystemMessage("Press Escape to close chat");

        std::cout << "[ChatUI] Initialized successfully at position ("
                  << _chatBackground.getPosition().x << ", "
                  << _chatBackground.getPosition().y << ")" << std::endl;
    }

    void ChatUI::toggle()
    {
        if (_visible)
        {
            hide();
        }
        else
        {
            show();
        }
    }

    void ChatUI::show()
    {
        _visible = true;
        _focused = true; // Auto-focus when showing chat
        std::cout << "[ChatUI] Chat opened and focused, ready to type" << std::endl;
    }

    void ChatUI::hide()
    {
        _visible = false;
        _focused = false;
        _currentInput.clear();
        std::cout << "[ChatUI] Chat closed, game inputs should work now" << std::endl;
    }

    void ChatUI::handleEvent(const sf::Event &event)
    {
        if (!_visible)
            return;

        if (event.type == sf::Event::KeyPressed)
        {
            // Enter focuses input or sends message
            if (event.key.code == sf::Keyboard::Return || event.key.code == sf::Keyboard::Enter)
            {
                if (_focused)
                {
                    // Si on est déjà focus, envoyer le message
                    sendCurrentMessage();
                }
                else
                {
                    // Si pas focus, focus l'input
                    _focused = true;
                    std::cout << "[ChatUI] Input focused, ready to type" << std::endl;
                }
                return;
            }

            // Escape handled by GuiApp (closes chat)
            // Just clear focus and input here
            if (event.key.code == sf::Keyboard::Escape)
            {
                _focused = false;
                _currentInput.clear();
                return;
            }

            handleKeyPress(event.key.code);
        }

        if (event.type == sf::Event::TextEntered && _focused)
        {
            handleTextInput(event.text.unicode);
        }

        if (event.type == sf::Event::MouseButtonPressed)
        {
            // Check if click is inside input box
            sf::Vector2f mousePos(static_cast<float>(event.mouseButton.x), 
                                static_cast<float>(event.mouseButton.y));
            if (_inputBackground.getGlobalBounds().contains(mousePos))
            {
                _focused = true;
                std::cout << "[ChatUI] Input focused by click" << std::endl;
            }
            else if (_chatBackground.getGlobalBounds().contains(mousePos))
            {
                // Click inside chat area but not input - do nothing special
            }
            else
            {
                // Click outside chat - remove focus
                _focused = false;
            }
        }
    }

    void ChatUI::handleTextInput(sf::Uint32 unicode)
    {
        // Ignore special characters
        if (unicode < 32 || unicode == 127)
            return;
        if (unicode == 13)
            return; // Enter handled separately

        // Add character if under max length
        if (_currentInput.size() < MAX_INPUT_LENGTH)
        {
            _currentInput += static_cast<char>(unicode);
        }
    }

    void ChatUI::handleKeyPress(sf::Keyboard::Key key)
    {
        if (!_focused)
            return;

        if (key == sf::Keyboard::Backspace && !_currentInput.empty())
        {
            _currentInput.pop_back();
        }
    }

    void ChatUI::sendCurrentMessage()
    {
        if (_currentInput.empty())
        {
            _focused = false;
            return;
        }

        std::cout << "[ChatUI] ✉️  Message sent: \"" << _currentInput << "\"" << std::endl;

        // Call callback to send message
        if (_onSendMessage)
        {
            _onSendMessage(_currentInput);
        }

        // Clear input
        _currentInput.clear();
        _focused = false;
    }

    void ChatUI::addMessage(const std::string &sender, const std::string &content, sf::Color color)
    {
        ChatDisplayMessage msg;
        msg.sender = sender;
        msg.content = content;
        msg.color = color;
        msg.timestamp = 0.0f; // Could use real time if needed

        _messages.push_back(msg);

        // Limit history size
        if (_messages.size() > MAX_MESSAGES)
        {
            _messages.pop_front();
        }

        updateMessageDisplay();
    }

    void ChatUI::addSystemMessage(const std::string &content)
    {
        addMessage("[SYSTEM]", content, sf::Color(255, 255, 0)); // Yellow for system
    }

    void ChatUI::setOnSendMessage(std::function<void(const std::string &)> callback)
    {
        _onSendMessage = callback;
    }

    void ChatUI::update(float deltaTime)
    {
        if (!_visible)
            return;

        // Update cursor blink
        _cursorBlinkTimer += deltaTime;
        if (_cursorBlinkTimer >= CURSOR_BLINK_RATE)
        {
            _cursorBlinkTimer = 0.0f;
            _cursorVisible = !_cursorVisible;
        }
    }

    void ChatUI::render(sf::RenderWindow &window)
    {
        if (!_visible)
            return;

        // Draw chat background
        window.draw(_chatBackground);

        // Draw messages
        for (const auto &text : _messageTexts)
        {
            window.draw(text);
        }

        // Draw input background
        window.draw(_inputBackground);

        // Draw input text with prefix to show it's the input area
        std::string displayInput = _currentInput;
        if (_focused && displayInput.empty())
        {
            displayInput = "> Type your message and press Enter...";
            _inputText.setFillColor(sf::Color(150, 150, 150)); // Grey placeholder
        }
        else if (!displayInput.empty())
        {
            displayInput = "> " + displayInput; // Add prompt prefix
            _inputText.setFillColor(sf::Color::White);
        }
        else
        {
            displayInput = "> Press Enter to type...";
            _inputText.setFillColor(sf::Color(100, 100, 100)); // Darker grey when not focused
        }
        _inputText.setString(displayInput);
        window.draw(_inputText);

        // Draw cursor when focused
        if (_focused && _cursorVisible)
        {
            sf::FloatRect textBounds = _inputText.getGlobalBounds();
            _cursorText.setPosition(textBounds.left + textBounds.width + 2, _inputText.getPosition().y);
            window.draw(_cursorText);
        }

        // Draw focus indicator
        if (_focused)
        {
            _inputBackground.setOutlineColor(sf::Color(100, 200, 255, 255)); // Blue when focused
        }
        else
        {
            _inputBackground.setOutlineColor(sf::Color(150, 150, 150, 255)); // Grey when not focused
        }
    }

    void ChatUI::clear()
    {
        _messages.clear();
        _messageTexts.clear();
        _currentInput.clear();
    }

    void ChatUI::updateLayout(const sf::Vector2u &windowSize)
    {
        // Position chat in bottom-left corner
        // Use fixed position that works for most game views (typically 1024x768 game area)
        float chatX = PADDING;
        float chatY = 400.0f; // Fixed position that should be visible in game view

        std::cout << "[ChatUI] updateLayout: windowSize=" << windowSize.x << "x" << windowSize.y
                  << " using fixed chatY=" << chatY << std::endl;

        _chatBackground.setSize(sf::Vector2f(CHAT_WIDTH, CHAT_HEIGHT));
        _chatBackground.setPosition(chatX, chatY);

        _inputBackground.setSize(sf::Vector2f(CHAT_WIDTH, INPUT_HEIGHT));
        _inputBackground.setPosition(chatX, chatY + CHAT_HEIGHT + PADDING);

        _inputText.setPosition(chatX + PADDING, chatY + CHAT_HEIGHT + PADDING + 5);

        std::cout << "[ChatUI] Chat background positioned at (" << chatX << ", " << chatY << ")" << std::endl;
    }

    void ChatUI::updateMessageDisplay()
    {
        _messageTexts.clear();

        // Get last N messages
        size_t startIdx = _messages.size() > VISIBLE_MESSAGES ? _messages.size() - VISIBLE_MESSAGES : 0;

        float chatX = _chatBackground.getPosition().x + PADDING;
        float chatY = _chatBackground.getPosition().y + PADDING;
        float lineHeight = FONT_SIZE + 4;

        for (size_t i = startIdx; i < _messages.size(); ++i)
        {
            const auto &msg = _messages[i];

            sf::Text text;
            text.setFont(_font);
            text.setCharacterSize(FONT_SIZE);
            text.setFillColor(msg.color);

            // Format: [Sender] Message
            std::string fullText = msg.sender + ": " + msg.content;
            text.setString(fullText);

            // Position
            float yPos = chatY + (i - startIdx) * lineHeight;
            text.setPosition(chatX, yPos);

            _messageTexts.push_back(text);
        }
    }

} // namespace rtype
