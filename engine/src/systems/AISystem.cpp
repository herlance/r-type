/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** AISystem.cpp
*/



#include "../../include/systems/AISystem.hpp"
#include "../../include/components/AIComponent.hpp"
#include "../../include/components/VelocityComponent.hpp"
#include "../../include/components/WeaponComponent.hpp"
#include "../../include/components/PositionComponent.hpp"
#include "../../include/components/TagComponent.hpp"
#include <random>
#include <iostream>

// AI System Constants
namespace {
    constexpr double ENEMY_SHOOTING_PROBABILITY = 0.02; // 2% chance per frame
    constexpr int DEBUG_LOG_FREQUENCY = 300; // Log every 300 frames
}

void AISystem::update(float deltaTime, Registry& registry) {
    (void)deltaTime;
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_real_distribution<> shootChance(0.0, 1.0);
    
    static int frameCounter = 0;
    frameCounter++;
    
    for (Entity entity : registry.getAliveEntities()) {
        auto ai = registry.getComponent<AIComponent>(entity);
        auto vel = registry.getComponent<VelocityComponent>(entity);
        if (!ai || !vel)
            continue;
            
        // Basic enemy movement (already handled by VelocityComponent)
        // Pas de comportement par défaut agressif; laisser Movement/Physics utiliser la vélocité courante.
        
        // Enemy shooting logic
        auto weapon = registry.getComponent<WeaponComponent>(entity);
        auto tag = registry.getComponent<TagComponent>(entity);
        
        if (weapon && tag && tag->tag == "Enemy") {
            // Debug: Log every 120 frames (2 seconds)
            if (frameCounter % 120 == 0) {
                std::cout << "[AISystem] Found enemy entity " << static_cast<int>(entity) 
                          << " with weapon (cooldown=" << weapon->cooldown << ")" << std::endl;
            }
            
            // Enemies shoot randomly with a higher probability for testing
            if (shootChance(gen) < 0.02) { // Increased to 2% chance per frame for more visible testing
                weapon->trigger = true;
                std::cout << "[AISystem] Enemy " << static_cast<int>(entity) << " triggered to shoot!" << std::endl;
            }
        }
    }
}
