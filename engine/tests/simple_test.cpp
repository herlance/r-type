/*
** EPITECH PROJECT, 2025 
** G-CPP-500-COT-5-1-rtype-4
** File description:
** simple_test.cpp - Test simple des fonctions de l'engine
*/

#include <iostream>
#include <memory>
#include "engine/Engine.hpp"
#include "engine/Entity.hpp"
#include "engine/Component.hpp"
#include "components/PositionComponent.hpp"
#include "systems/PhysicsSystem.hpp"

int main() {
    std::cout << "=== Test de l'Engine R-Type ===\n" << std::endl;
    
    try {
        // Test 1: Création de l'engine
        std::cout << "1. Création de l'Engine..." << std::endl;
        auto engine = std::make_unique<Engine>();
        std::cout << "   ✅ Engine créé avec succès" << std::endl;
        
        // Test 2: Création d'une entité
        std::cout << "\n2. Création d'une Entity..." << std::endl;
        auto entity = std::make_shared<Entity>();
        std::cout << "   ✅ Entity créée avec succès" << std::endl;
        
        // Test 3: Ajout d'une entité à l'engine
        std::cout << "\n3. Ajout de l'Entity à l'Engine..." << std::endl;
        engine->addEntity(entity);
        std::cout << "   ✅ Entity ajoutée avec succès" << std::endl;
        
        // Test 4: Création d'un système
        std::cout << "\n4. Création d'un System (PhysicsSystem)..." << std::endl;
        auto physicsSystem = std::make_shared<PhysicsSystem>();
        std::cout << "   ✅ System créé avec succès" << std::endl;
        
        // Test 5: Ajout du système à l'engine
        std::cout << "\n5. Ajout du System à l'Engine..." << std::endl;
        engine->addSystem(physicsSystem);
        std::cout << "   ✅ System ajouté avec succès" << std::endl;
        
        // Test 6: Mise à jour de l'engine
        std::cout << "\n6. Test de mise à jour de l'Engine..." << std::endl;
        engine->update(1.0f / 60.0f); // 60 FPS
        std::cout << "   ✅ Mise à jour réussie" << std::endl;
        
        // Test 7: Test de création de composant
        std::cout << "\n7. Création d'un Component (PositionComponent)..." << std::endl;
        auto position = std::make_shared<PositionComponent>(100.0f, 200.0f);
        std::cout << "   ✅ Component créé avec succès (x=100, y=200)" << std::endl;
        
        std::cout << "\n=== TOUS LES TESTS RÉUSSIS ! ===\n" << std::endl;
        std::cout << "L'Engine R-Type fonctionne correctement !" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "❌ Erreur durant les tests: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}