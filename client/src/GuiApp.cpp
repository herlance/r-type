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

GuiApp::GuiApp(unsigned int width, unsigned int height, const std::string& title)
    : window(width, height, title), running(true)
{
    // Charger la map (fond)
    if (!mapTexture.loadFromFile("ressources/map.png")) {
        std::cerr << "Erreur: impossible de charger ressources/map.png" << std::endl;
    }
    mapSprite.setTexture(mapTexture);

    // Charger et lancer musique de fond
    if (!audio.loadMusic("bgm", "ressources/sounds/sound.ogg")) {
        std::cerr << "Erreur: impossible de charger ressources/sounds/sound.ogg" << std::endl;
    } else {
        audio.playMusic("bgm", true, 70.f); // boucle + volume 70%
    }
}

void GuiApp::run()
{
    while (running && window.isOpen()) {
        // 1. Events
        window.pollEvents();

        // 2. Audio update
        audio.update();

        // 3. Render
        window.clear();
        window.Handle().draw(mapSprite); // affiche la map
        window.display();

        // 60 fps ≈ 16 ms
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }

    // Stop musique à la fermeture
    audio.stopAllMusic();
}
