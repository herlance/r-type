/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** GameEngine.hpp
*/

#ifndef FB924CC6_EF80_42C8_A4F5_4BBBACA5ADA1
#define FB924CC6_EF80_42C8_A4F5_4BBBACA5ADA1

#include <vector>
#include <memory>
#include <unordered_map>
#include <typeindex>
#include "Entity.hpp"
#include "System.hpp"

class GameEngine {
    public:
        GameEngine();
        ~GameEngine() = default;

        // === Gestion des entités ===
        void addEntity(std::shared_ptr<Entity> entity);
        void removeEntity(std::shared_ptr<Entity> entity);
        const std::vector<std::shared_ptr<Entity>>& getEntities() const;
        
        // === Factory d'entités ===
        std::shared_ptr<Entity> createPlayer(float x, float y);
        std::shared_ptr<Entity> createEnemy(float x, float y);
        std::shared_ptr<Entity> createMissile(float x, float y, float vx, float vy);
        std::shared_ptr<Entity> createPowerUp(float x, float y);

        // === Gestion des systèmes ===
        void addSystem(std::shared_ptr<System> system);
        void removeSystem(std::shared_ptr<System> system);
        
        template<typename T>
        std::shared_ptr<T> getSystem() {
            auto it = _systemsMap.find(typeid(T));
            if (it != _systemsMap.end()) {
                return std::dynamic_pointer_cast<T>(it->second);
            }
            return nullptr;
        }

        template<typename T>
        void addSystem(std::shared_ptr<T> system) {
            _systems.push_back(system);
            _systemsMap[typeid(T)] = system;
        }

        // === Boucle principale ===
        void update(float deltaTime);
        void render();
        void cleanup();
        
        // === Utilitaires ===
        void clear();
        size_t getEntityCount() const;
        size_t getSystemCount() const;

    private:
        std::vector<std::shared_ptr<Entity>> _entities;
        std::vector<std::shared_ptr<System>> _systems;
        std::unordered_map<std::type_index, std::shared_ptr<System>> _systemsMap;
        
        // Helper pour convertir shared_ptr<Entity> en Entity* pour les systèmes
        std::vector<Entity*> getEntityPointers();
};


#endif /* FB924CC6_EF80_42C8_A4F5_4BBBACA5ADA1 */
