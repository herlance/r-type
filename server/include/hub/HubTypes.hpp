#pragma once

#include <SFML/Config.hpp>
#include <SFML/Network/IpAddress.hpp>
#include <cstddef>
#include <string>
#include <chrono>

namespace rtype::hub {

/**
 * @brief État logique d'une room de matchmaking.
 */
enum class RoomState {
    Waiting,  ///< Room en attente de joueurs supplémentaires ou du lancement.
    InGame,   ///< Room en cours de partie.
    Ended     ///< Room terminée, en attente de nettoyage.
};

/**
 * @brief Type de message haut niveau échangé entre le hub et les clients.
 */
enum class HubMessageType : sf::Uint8 {
    Hello = 0x01,        ///< Demande de connexion initiale d'un client.
    HelloAck = 0x02,     ///< Attribution d'un identifiant joueur.
    QueueUpdate = 0x03,  ///< Information sur la position dans la file d'attente.
    RoomAssignment = 0x04, ///< Notification d'affectation à une room.
    Heartbeat = 0x05,    ///< Ping régulier du client.
    Disconnect = 0x06    ///< Notification de déconnexion.
};

/**
 * @brief Métadonnées associées à un joueur connecté au hub.
 */
struct PlayerInfo {
    int id = -1;                     ///< Identifiant unique attribué par le hub.
    sf::IpAddress address;           ///< Adresse IP détectée du client.
    unsigned short port = 0;         ///< Port UDP source du client.
    std::string name;                ///< Pseudonyme fourni par le client.
    int roomId = -1;                 ///< Room rejointe, -1 si aucune.
    bool isConnected = false;        ///< Indique si le client est actif.
    std::chrono::steady_clock::time_point lastHeartbeat;  ///< Dernier heartbeat reçu
};

/// Nombre maximal de joueurs par room.
inline constexpr std::size_t MAX_PLAYERS_PER_ROOM = 2;
/// Nombre minimal de joueurs pour lancer une room.
inline constexpr std::size_t MIN_PLAYERS_PER_ROOM = 2;

} // namespace rtype::hub
