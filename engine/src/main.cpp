/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** main.cpp
*/

#include <iostream>
#include <memory>
#include "../include/engine/Engine.hpp"
#include "../include/engine/EntityFactory.hpp"
#include "../include/systems/RenderSystem.hpp"
#include "../include/systems/PhysicsSystem.hpp"
#include "../include/systems/InputSystem.hpp"

int main() {
    Engine engine;

    // Ajout des systèmes
    engine.addSystem(std::make_shared<InputSystem>());
    engine.addSystem(std::make_shared<PhysicsSystem>());
    engine.addSystem(std::make_shared<RenderSystem>());

    // Création d'entités à l'aide de l'EntityFactory
    auto player = EntityFactory::createPlayer(100, 200);
    engine.addEntity(player);

    // Création de quelques ennemis
    auto enemy1 = EntityFactory::createEnemy(500, 100);
    auto enemy2 = EntityFactory::createEnemy(600, 200);
    engine.addEntity(enemy1);
    engine.addEntity(enemy2);

    // Création d'un missile tiré par le joueur
    auto missile = EntityFactory::createMissile(110, 200, 300, 0); // Missile rapide se déplaçant vers la droite
    engine.addEntity(missile);

    // Boucle de jeu simulée
    const float deltaTime = 0.1f; // Augmentons le deltaTime pour voir les mouvements plus clairement
    for (int frame = 0; frame < 20; ++frame) {
        std::cout << "Frame " << frame + 1 << ":\n";
        engine.update(deltaTime);
        std::cout << "--------------------------\n";
    }

    return 0;
}