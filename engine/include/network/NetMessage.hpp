/**
 * @file Protocol.hpp
 * @brief Définition du protocole réseau pour R-Type.
 *
 * Ce fichier contient :
 * - L'énumération des types de messages (`MessageType`),
 * - La structure décrivant les messages (`MessageSpec`),
 * - La classe `Protocol` qui fournit la documentation et les spécifications des messages.
 */

/**
 * @file Protocol.hpp
 * @brief Définition du protocole réseau pour R-Type.
 *
 * Ce fichier contient :
 * - Les inclusions nécessaires pour le protocole,
 * - La déclaration des types de messages et de leurs spécifications,
 * - La classe `Protocol` pour gérer et documenter les messages.
 */

#pragma once
#ifndef PROTOCOL_HPP
#define PROTOCOL_HPP

/**
 * @brief Inclusions standard pour les conteneurs et flux
 */
#include <map>           ///< Map ordonnée pour stocker les messages
#include <string>        ///< Gestion des chaînes de caractères
#include <iostream>      ///< Flux d'entrée/sortie pour la documentation
#include <unordered_map> ///< Map non ordonnée (potentiellement plus rapide)
#include <stdexcept>     ///< Gestion des exceptions standard

#endif // PROTOCOL_HPP


/** 
 * @brief Includes pour la gestion des sockets cross-platform
 */
#ifdef _WIN32
    // Assurer l'utilisation d'une version récente du SDK Windows pour les API socket
    #ifndef _WIN32_WINNT
    #  define _WIN32_WINNT 0x0601
    #endif
    #include <winsock2.h>
    #include <mstcpip.h>  ///< Nécessaire pour les filtres multicast IP
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
#else
    #include <arpa/inet.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <unistd.h>
#endif

/**
 * @enum MessageType
 * @brief Types de messages utilisés par le protocole R-Type.
 */
enum class MessageType : uint8_t {
    HELLO = 0x01,       ///< Message de salutation du client
    HELLO_ACK = 0x02,   ///< Accusé de réception d'un HELLO
    INPUT = 0x03,       ///< Message d'entrée utilisateur (input)
    SNAPSHOT = 0x04,    ///< Snapshot de l'état du jeu
    DISCONNECT = 0x05,  ///< Message de déconnexion
    CHAT = 0x06,        ///< Message de chat/messagerie
    VOICE = 0x07        ///< Message vocal (payload = Opus frames)
};

// Header placed at the beginning of VOICE payloads relayed by the server.
// This provides a sequence number, a server timestamp and the sender id.
// Serialized layout (little-endian on the wire):
// uint32_t seq; uint64_t timestamp_ms; uint32_t senderId; uint16_t sampleRate; uint16_t frameSamples;
struct VoiceHeader {
    uint32_t seq = 0;            // monotonic sequence per-sender
    uint64_t timestamp_ms = 0;   // steady clock ms since epoch on server
    uint32_t senderId = 0;       // assigned clientId
    uint16_t sampleRate = 48000; // sample rate of the payload
    uint16_t frameSamples = 960; // number of samples per channel in this frame
};

/**
 * @struct MessageSpec
 * @brief Spécifications d'un type de message
 */
struct MessageSpec {
    std::string name;   ///< Nom du message
    uint16_t size;      ///< Taille fixe du message en octets (si applicable)
};

/**
 * @class Protocol
 * @brief Classe représentant le protocole réseau R-Type
 *
 * Cette classe fournit :
 * - La liste des messages et leurs spécifications,
 * - L'accès aux spécifications via `getSpec`,
 * - La documentation des messages via `printDoc`.
 */
class Protocol {
public:
    /**
     * @brief Constructeur de Protocol
     *
     * Initialise la map `_messages` avec les types de messages et leurs spécifications.
     */
    Protocol();

    /**
     * @brief Récupère les spécifications d'un type de message
     * @param type Type de message
     * @return Référence constante vers la spécification du message
     * @throws std::out_of_range si le type de message n'existe pas
     */
    const MessageSpec& getSpec(MessageType type) const;

    /**
     * @brief Affiche la documentation de tous les messages dans la console
     */
    void printDoc() const;

private:
    std::map<MessageType, MessageSpec> _messages; ///< Map des types de messages vers leurs spécifications
};

