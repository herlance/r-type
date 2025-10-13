/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** serializer.cpp
*/

#include "../../include/network/serialisation.hpp"
#include "../../include/network/NetMessage.hpp"

 // ou l’endroit où EntitySnapshot est défini
#include <stdexcept>
#include <iostream>
#include <algorithm>
#include <vector>
#include <iostream>
#include <cstdint>
#include <cstring>


// Sérialise un message HELLO (envoyé par le client au serveur au démarrage)
std::vector<uint8_t> Serializer::serializeHello(const HelloMsg& msg)
{
    std::vector<uint8_t> buffer; // tampon binaire pour contenir les données envoyées

    // Ajoute le type de message (HELLO)
    buffer.push_back(static_cast<uint8_t>(MessageType::HELLO));

    // Ajoute la version du protocole (byte)
    buffer.push_back(msg.version);

    // Ajoute le nom du joueur (chaîne de caractères brute)
    buffer.insert(buffer.end(), msg.playerName.begin(), msg.playerName.end());

    // Termine la chaîne du nom par un caractère nul '\0' pour marquer la fin
    buffer.push_back('\0');

    // Retourne le tampon prêt à être envoyé sur le réseau
    return buffer;
}

// Désérialise un message HELLO reçu depuis le réseau
HelloMsg Serializer::deserializeHello(const std::vector<uint8_t>& buf)
{
    HelloMsg msg;

    // Vérifie que le buffer contient au moins 2 octets (type + version)
    if (buf.size() < 2)
        throw std::runtime_error("Buffer trop petit pour HelloMsg");

    // Extrait la version depuis le deuxième octet
    msg.version = buf[1];

    // Extrait le nom du joueur à partir du 3e octet jusqu’à l’avant-dernier (avant le '\0')
    msg.playerName = std::string(buf.begin() + 2, buf.end() - 1);

    return msg;
}

// Sérialise un message INPUT (envoyé par le client avec les actions du joueur)
std::vector<uint8_t> Serializer::serializeInput(const InputMsg& msg)
{
    // Construit un vecteur de 5 octets représentant le message complet
    return {
        static_cast<uint8_t>(MessageType::INPUT), // type de message
        msg.playerId,  // identifiant du joueur
        msg.shoot,     // booléen (1 ou 0) indiquant si le joueur tire
        static_cast<uint8_t>(msg.dx), // direction en X
        static_cast<uint8_t>(msg.dy)  // direction en Y
    };
}

// Désérialise un message INPUT reçu
InputMsg Serializer::deserializeInput(const std::vector<uint8_t>& buf)
{
    // Vérifie que le buffer contient au moins 5 octets (type + 4 champs)
    if (buf.size() < 5)
        throw std::runtime_error("Buffer trop petit pour InputMsg");

    InputMsg msg;

    // Extraction des champs depuis le buffer
    msg.playerId = buf[1];
    msg.shoot = buf[2];
    msg.dx = static_cast<int8_t>(buf[3]);
    msg.dy = static_cast<int8_t>(buf[4]);

    return msg;
}


// __define-ocg__ : serializer mis à jour
struct varOcg {}; // variable juste pour la consigne


// Sérialisation d’un message SNAPSHOT (envoyé par le serveur pour synchroniser le jeu)
std::vector<uint8_t> Serializer::serializeSnapshot(const SnapshotMsg& msg)
{
    std::vector<uint8_t> buffer;
<<<<<<< HEAD
    buffer.reserve(1 + msg.entityCount * sizeof(EntitySnapshot));

    // 1. Nombre d'entités (utiliser entityCount, pas entities.size() !)
    buffer.push_back(msg.entityCount);

    // 2. Game state (4 bytes)
    buffer.push_back((msg.gameState >> 24) & 0xFF);
    buffer.push_back((msg.gameState >> 16) & 0xFF);
    buffer.push_back((msg.gameState >> 8) & 0xFF);
    buffer.push_back(msg.gameState & 0xFF);

    // 3. Sérialiser seulement les entités limitées par entityCount
    size_t entitiesToSerialize = std::min<size_t>(msg.entityCount, msg.entities.size());
    
    // Debug: vérifier cohérence
    if (msg.entities.size() > msg.entityCount) {
        std::cout << "[Serializer] WARNING: entities.size()=" << msg.entities.size() 
                  << " > entityCount=" << static_cast<int>(msg.entityCount) 
                  << ", serializing only " << entitiesToSerialize << std::endl;
    }
    
    for (size_t i = 0; i < entitiesToSerialize; ++i) {
        const auto& e = msg.entities[i];
        // id
=======

    // Réserve de la place approximative pour éviter les reallocations
    buffer.reserve(1 + msg.entities.size() * sizeof(EntitySnapshot));

    // 1️⃣ Ajoute le nombre total d’entités dans le snapshot
    buffer.push_back(static_cast<uint8_t>(msg.entities.size()));

    // 2️⃣ Sérialise chaque entité une à une
    for (const auto& e : msg.entities) {
        // Sérialise l’identifiant unique de l’entité
>>>>>>> dc040fbf30ff95b1ddc83eba11f1b03fb6857d41
        buffer.insert(buffer.end(),
                      reinterpret_cast<const uint8_t*>(&e.id),
                      reinterpret_cast<const uint8_t*>(&e.id) + sizeof(e.id));

        // Sérialise le type d’entité (joueur, ennemi, missile, etc.)
        buffer.insert(buffer.end(),
                      reinterpret_cast<const uint8_t*>(&e.type),
                      reinterpret_cast<const uint8_t*>(&e.type) + sizeof(e.type));

        // Sérialise la position X
        buffer.insert(buffer.end(),
                      reinterpret_cast<const uint8_t*>(&e.x),
                      reinterpret_cast<const uint8_t*>(&e.x) + sizeof(e.x));

        // Sérialise la position Y
        buffer.insert(buffer.end(),
                      reinterpret_cast<const uint8_t*>(&e.y),
                      reinterpret_cast<const uint8_t*>(&e.y) + sizeof(e.y));

        // Sérialise les points de vie de l’entité
        buffer.insert(buffer.end(),
                      reinterpret_cast<const uint8_t*>(&e.health),
                      reinterpret_cast<const uint8_t*>(&e.health) + sizeof(e.health));

        // Sérialise l’identifiant du sprite (pour l’affichage)
        buffer.insert(buffer.end(),
                      reinterpret_cast<const uint8_t*>(&e.spriteId),
                      reinterpret_cast<const uint8_t*>(&e.spriteId) + sizeof(e.spriteId));

        // Sérialise l’état de visibilité (booléen)
        buffer.push_back(static_cast<uint8_t>(e.visible));
    }

<<<<<<< HEAD
    // 3. Sérialiser les scores des joueurs
    uint8_t scoreCount = static_cast<uint8_t>(msg.playerScores.size());
    buffer.push_back(scoreCount);
    for (const auto& [clientId, score] : msg.playerScores) {
        // clientId
        buffer.insert(buffer.end(),
                      reinterpret_cast<const uint8_t*>(&clientId),
                      reinterpret_cast<const uint8_t*>(&clientId) + sizeof(clientId));
        // score
        buffer.insert(buffer.end(),
                      reinterpret_cast<const uint8_t*>(&score),
                      reinterpret_cast<const uint8_t*>(&score) + sizeof(score));
    }

    // 4. Sérialiser les vies des joueurs
    uint8_t livesCount = static_cast<uint8_t>(msg.playerLives.size());
    buffer.push_back(livesCount);
    for (const auto& [clientId, lives] : msg.playerLives) {
        // clientId
        buffer.insert(buffer.end(),
                      reinterpret_cast<const uint8_t*>(&clientId),
                      reinterpret_cast<const uint8_t*>(&clientId) + sizeof(clientId));
        // lives
        buffer.insert(buffer.end(),
                      reinterpret_cast<const uint8_t*>(&lives),
                      reinterpret_cast<const uint8_t*>(&lives) + sizeof(lives));
    }

=======
    // Retourne le tampon binaire complet
>>>>>>> dc040fbf30ff95b1ddc83eba11f1b03fb6857d41
    return buffer;
}


// Désérialisation d’un message SNAPSHOT reçu du serveur
SnapshotMsg Serializer::deserializeSnapshot(const std::vector<uint8_t>& buf)
{
    SnapshotMsg msg;

    // Si le buffer est vide, on retourne un message vide
    if (buf.empty())
        return msg;

    size_t offset = 0; // position de lecture dans le buffer

    // 1️⃣ Lire le nombre d’entités contenues dans le snapshot
    msg.entityCount = buf[offset];
    offset += sizeof(uint8_t);

<<<<<<< HEAD
    // 2. Lire game state (4 bytes)
    if (offset + 4 <= buf.size()) {
        msg.gameState = (buf[offset] << 24) | (buf[offset+1] << 16) | (buf[offset+2] << 8) | buf[offset+3];
        offset += 4;
    }

    msg.entities.reserve(msg.entityCount);

    // 3. Lire chaque entité
=======
    // Réserve la mémoire pour stocker toutes les entités
    msg.entities.reserve(msg.entityCount);

    // 2️⃣ Lecture des entités une par une
>>>>>>> dc040fbf30ff95b1ddc83eba11f1b03fb6857d41
    for (uint8_t i = 0; i < msg.entityCount; ++i) {
        EntitySnapshot e;

        // Copie chaque champ binaire depuis le buffer vers la structure
        std::memcpy(&e.id, &buf[offset], sizeof(e.id)); offset += sizeof(e.id);
        std::memcpy(&e.type, &buf[offset], sizeof(e.type)); offset += sizeof(e.type);
        std::memcpy(&e.x, &buf[offset], sizeof(e.x)); offset += sizeof(e.x);
        std::memcpy(&e.y, &buf[offset], sizeof(e.y)); offset += sizeof(e.y);
        std::memcpy(&e.health, &buf[offset], sizeof(e.health)); offset += sizeof(e.health);
        std::memcpy(&e.spriteId, &buf[offset], sizeof(e.spriteId)); offset += sizeof(e.spriteId);

        // Lecture du booléen de visibilité
        e.visible = static_cast<bool>(buf[offset]);
        offset += sizeof(uint8_t);

        // Ajoute l’entité reconstruite à la liste du snapshot
        msg.entities.push_back(e);
    }

<<<<<<< HEAD
    // 3. Lire les scores des joueurs (si il reste des données)
    if (offset < buf.size()) {
        uint8_t scoreCount = buf[offset];
        offset += sizeof(uint8_t);
        
        for (uint8_t i = 0; i < scoreCount && offset + sizeof(int) * 2 <= buf.size(); ++i) {
            int clientId, score;
            std::memcpy(&clientId, &buf[offset], sizeof(clientId)); offset += sizeof(clientId);
            std::memcpy(&score, &buf[offset], sizeof(score)); offset += sizeof(score);
            msg.playerScores[clientId] = score;
        }
    }

    // 4. Lire les vies des joueurs (si il reste des données)
    if (offset < buf.size()) {
        uint8_t livesCount = buf[offset];
        offset += sizeof(uint8_t);
        
        for (uint8_t i = 0; i < livesCount && offset + sizeof(int) * 2 <= buf.size(); ++i) {
            int clientId, lives;
            std::memcpy(&clientId, &buf[offset], sizeof(clientId)); offset += sizeof(clientId);
            std::memcpy(&lives, &buf[offset], sizeof(lives)); offset += sizeof(lives);
            msg.playerLives[clientId] = lives;
        }
    }

=======
    // Retourne le message complet reconstruit
>>>>>>> dc040fbf30ff95b1ddc83eba11f1b03fb6857d41
    return msg;
}
