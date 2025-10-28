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
    : window(sf::VideoMode(width, height), title)
{
}

Window::~Window(){}

bool Window::isOpen() const
{
    return window.isOpen();
}

void Window::pollEvents()
{
    sf::Event event;
    while (window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed) {
            window.close();
        }
        
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Escape) {
                window.close();
            }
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
