/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4 [WSL : FedoraLinux-42]
** File description:
** Entity.hpp
*/

#pragma once
#include <unordered_map>
#include <typeindex>
#include <memory>
#include <cstddef>

class Component;
// L'Entity n'est plus qu'un ID
class Entity {
    private:
        // Constructeur privé, seul Registry peut créer des Entity
        explicit Entity(size_t id);
        size_t _id;
        friend class Registry;
    public:
        // Conversion implicite vers size_t
        operator size_t() const;
        
        // Opérateurs de comparaison
        bool operator==(const Entity& other) const;
        bool operator!=(const Entity& other) const;
        
        // Getter
        size_t getId() const;

};