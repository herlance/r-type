/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** window.cpp
*/

#include "../include/Window.hpp"
#include <SFML/Graphics.hpp>
#include <iostream>

Window::Window(unsigned int width, unsigned int height, const std::string& title)
    : window(sf::VideoMode(sf::Vector2u(width, height)), title){}

Window::~Window(){}

bool Window::isOpen() const
{
    return window.isOpen();
}

void Window::pollEvents()
{
    // SFML 3 uses optional<Event> for pollEvent
    while (true) {
        auto opt = window.pollEvent();
        if (!opt.has_value()) break;
        const sf::Event &event = *opt;
        if (std::holds_alternative<sf::WindowEvent>(event.m_event)) {
            const sf::WindowEvent &we = std::get<sf::WindowEvent>(event.m_event);
            if (we.type == sf::WindowEventType::Closed) window.close();
        }
        if (std::holds_alternative<sf::KeyEvent>(event.m_event)) {
            const sf::KeyEvent &ke = std::get<sf::KeyEvent>(event.m_event);
            if (ke.code == sf::Keyboard::Key::Escape) window.close();
        }
    }
}

void Window::clear()
{
    window.clear(sf::Color::Black);
}

void Window::display()
{
    window.display();
}

sf::RenderWindow& Window::Handle()
{
    return window;
}
