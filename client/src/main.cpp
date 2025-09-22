/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** main.cpp
*/

#include "../include/Window.hpp"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <thread>
#include <chrono>
#include <string>
#include "../include/GuiApp.hpp"

int main()
{
    GuiApp app(1980, 1080, "R-Type - Client");
    app.run();
    return 0;
}
