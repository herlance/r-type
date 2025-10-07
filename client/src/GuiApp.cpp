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
#include "../include/InputManager.hpp"

GuiApp::GuiApp(unsigned int width, unsigned int height, const std::string& title,
               unsigned short port)
    : window(width, height, title),
      running(true),
      serverIp("127.0.0.1"),
      serverPort(port)
{
    socket.bind(sf::Socket::AnyPort);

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
    tentacleAnim.load("ressources/r-typesheet36.png", 256, 256, 9, 0.60f);
    tentacleAnim.setPosition(400.f, 250.f);
    tentacleAnim.setScale(1.0f, 1.0f);

}

void GuiApp::run()
{
    sf::Clock clock;
    while (running && window.isOpen()) {
    float dt = clock.restart().asSeconds();
        window.pollEvents();
        audio.update();
        rtype::manageViewMap(mapSprite, mapPos, mapSpeed, dt);

        auto actions = input.poll();
        if (!actions.empty()) {
            std::cout << "Detected actions:";
            for (auto& a : actions) {
                switch (a) {
                    case InputType::LEFT: std::cout << " LEFT"; break;
                    case InputType::RIGHT: std::cout << " RIGHT"; break;
                    case InputType::UP: std::cout << " UP"; break;
                    case InputType::DOWN: std::cout << " DOWN"; break;
                    case InputType::SHOOT: std::cout << " SHOOT"; break;
                }
            }
            std::cout << std::endl;

            sf::Packet packet;
            packet << std::string("INPUT");
            packet << static_cast<sf::Uint32>(actions.size());
            for (auto& action : actions) {
                packet << static_cast<sf::Uint8>(action);
            }
            if (socket.send(packet, serverIp, serverPort) != sf::Socket::Done) {
        
            }
        }
        tentacleAnim.update(dt);
        window.clear();
        window.Handle().draw(mapSprite);
        tentacleAnim.draw(window.Handle());
        window.display();
        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }
    audio.stopAllMusic();
}
