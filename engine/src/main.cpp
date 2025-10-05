/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** main.cpp
*/

// src/main.cpp
#include <iostream>
#include <memory>
#include "../include/engine/Engine.hpp"
#include "../include/systems/RenderSystem.hpp"
#include "../include/systems/PhysicsSystem.hpp"
#include "../include/systems/InputSystem.hpp"
#include "../include/components/PositionComponent.hpp"
#include "../include/components/VelocityComponent.hpp"
#include "../include/components/SpriteComponent.hpp"
#include "../include/components/HealthComponent.hpp"

int main() {
    Engine engine;

    // Ajout des systèmes
    engine.addSystem(std::make_shared<InputSystem>());
    engine.addSystem(std::make_shared<PhysicsSystem>());
    engine.addSystem(std::make_shared<RenderSystem>());

    // Création d'une entité joueur
    auto player = std::make_shared<Entity>();
    player->addComponent(std::make_shared<PositionComponent>(100, 200));
    player->addComponent(std::make_shared<VelocityComponent>(0, 0));
    player->addComponent(std::make_shared<SpriteComponent>("assets/player.png"));
    player->addComponent(std::make_shared<HealthComponent>(100, 100));

    engine.addEntity(player);

    // Boucle de jeu simulée
    const float deltaTime = 1.0f / 60.0f; // 60 FPS
    for (int frame = 0; frame < 5; ++frame) {
        std::cout << "Frame " << frame + 1 << ":\n";
        engine.update(deltaTime);
        std::cout << "--------------------------\n";
    }

    return 0;
}