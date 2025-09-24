/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** GuiApp.cpp
*/

#include "../include/GuiApp.hpp"
#include <iostream>
#include <thread>
#include <chrono>
#include <string>
#include "../include/MapManager.hpp"

GuiApp::GuiApp(unsigned int width, unsigned int height, const std::string& title)
    : window(width, height, title), running(true)
{
    mapPos = {0.f, 0.f};
    if (!mapTexture.loadFromFile("ressources/map.png")) {
        std::cerr << "Erreur: impossible de charger ressources/map.png" << std::endl;
    }
    mapSprite.setTexture(mapTexture);

    if (!audio.loadMusic("bgm", "ressources/sounds/sound.ogg")) {
        std::cerr << "Erreur: impossible de charger ressources/sounds/sound.ogg" << std::endl;
    } else {
        audio.playMusic("bgm", true, 70.f);
    }
}

void GuiApp::run()
{
    sf::Clock clock;
    while (running && window.isOpen()) {
        float dt = clock.restart().asSeconds();
        window.pollEvents();
        audio.update();
        rtype::manageViewMap(mapSprite, mapPos, mapSpeed, dt);

        window.clear();
        window.Handle().draw(mapSprite);
        window.display();

        // Laisse le CPU respirer si boucle trop rapide
        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }
    audio.stopAllMusic();
}
