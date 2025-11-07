/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
git add client/CMakeLists.txt
** File description:
** serialisation.hpp
*/

/**
 * @file RTypeSerialisation.hpp
 * @brief Définitions des messages réseau et de la classe Serializer pour R-Type.
 *
 * Ce fichier contient :
 * - Les structures représentant les différents messages réseau,
 * - La classe `Serializer` pour sérialiser/désérialiser les messages.
 */

#pragma once
#ifndef RTYPE_SERIALISATION_HPP
#define RTYPE_SERIALISATION_HPP

#include <cstdint>
#include <vector>
#include <string>
#include <unordered_map>
#include "NetMessage.hpp"

/**
 * @struct HelloMsg
 * @brief Message de salutation envoyé par le client.
 */
struct HelloMsg {
    std::string playerName; ///< Nom du joueur
    uint8_t version;        ///< Version du client
};

/**
 * @struct InputMsg
 * @brief Message représentant l'entrée utilisateur.
 */
struct InputMsg {
    uint8_t playerId; ///< Identifiant du joueur
    uint8_t shoot;    ///< Indique si le joueur tire (1) ou non (0)
    int8_t dx;        ///< Déplacement horizontal (-1, 0, 1)
    int8_t dy;        ///< Déplacement vertical (-1, 0, 1)
};

/**
 * @struct NetEntity
 * @brief Représente une entité réseau de base avec sa position et son état.
 */
struct NetEntity {
    uint8_t entityId; ///< Identifiant unique de l'entité
    int16_t x;        ///< Position X
    int16_t y;        ///< Position Y
    uint8_t state;    ///< État de l'entité
};

/**
 * @struct EntitySnapshot
 * @brief Représente un état complet d'une entité pour le snapshot.
 */
struct EntitySnapshot {
    int id;        ///< Identifiant unique de l'entité
    int type;      ///< Type d'entité : 0=player, 1=enemy, 2=projectile, 3=bonus
    float x;       ///< Position X
    float y;       ///< Position Y
    int health;    ///< Points de vie
    int spriteId;  ///< Identifiant du sprite à afficher
    bool visible;  ///< Visibilité de l'entité
};

struct PlayerState {
    uint32_t roomId;
    float posX;
    float posY;
    bool active;
};

/**
 * @struct SnapshotMsg
 * @brief Message contenant un snapshot complet de toutes les entités.
 */
struct SnapshotMsg {
    uint8_t entityCount {0};
    int gameState {0};  // 0=running, 1=game over, 2=victory
    std::vector<EntitySnapshot> entities;
    std::unordered_map<int, int> playerScores;
    std::unordered_map<int, int> playerLives;
    std::unordered_map<int, std::string> playerNames;
};

/**
 * @class Serializer
 * @brief Fournit des fonctions statiques pour sérialiser et désérialiser les messages réseau.
 *
 * Cette classe empêche l'instanciation et fournit uniquement des méthodes statiques :
 * - serializeHello / deserializeHello
 * - serializeInput / deserializeInput
 * - serializeSnapshot / deserializeSnapshot
 */
class Serializer {
private:
    Serializer() = default; ///< Empêche l'instanciation

public:
    /**
     * @brief Sérialise un message HelloMsg en un buffer d'octets
     * @param msg Message HelloMsg
     * @return Buffer d'octets sérialisé
     */
    static std::vector<uint8_t> serializeHello(const HelloMsg& msg);

    /**
     * @brief Désérialise un buffer d'octets en un message HelloMsg
     * @param buf Buffer d'octets
     * @return Message HelloMsg désérialisé
     */
    static HelloMsg deserializeHello(const std::vector<uint8_t>& buf);

    /**
     * @brief Sérialise un message InputMsg en un buffer d'octets
     * @param msg Message InputMsg
     * @return Buffer d'octets sérialisé
     */
    static std::vector<uint8_t> serializeInput(const InputMsg& msg);

    /**
     * @brief Désérialise un buffer d'octets en un message InputMsg
     * @param buf Buffer d'octets
     * @return Message InputMsg désérialisé
     */
    static InputMsg deserializeInput(const std::vector<uint8_t>& buf);

    /**
     * @brief Sérialise un message SnapshotMsg en un buffer d'octets
     * @param msg Message SnapshotMsg
     * @return Buffer d'octets sérialisé
     */
    static std::vector<uint8_t> serializeSnapshot(const SnapshotMsg& msg);

    /**
     * @brief Désérialise un buffer d'octets en un message SnapshotMsg
     * @param buf Buffer d'octets
     * @return Message SnapshotMsg désérialisé
     */
    static SnapshotMsg deserializeSnapshot(const std::vector<uint8_t>& buf);
    static std::vector<uint8_t> serializeReconnectAck(uint32_t playerId, uint32_t roomId);
    static ReconnectRequestMsg deserializeReconnectRequest(const std::vector<uint8_t>& payload);

};

#endif // RTYPE_SERIALISATION_HPP
