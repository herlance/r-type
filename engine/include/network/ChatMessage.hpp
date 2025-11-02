/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** ChatMessage.hpp - Chat and messaging system structures
*/

#pragma once
#ifndef CHAT_MESSAGE_HPP
#define CHAT_MESSAGE_HPP

#include <string>
#include <cstdint>
#include <chrono>
#include <vector>

/**
 * @enum ChatMessageType
 * @brief Types de messages de chat supportés
 */
enum class ChatMessageType : uint8_t {
    GLOBAL = 0,      ///< Message visible par tous les joueurs connectés
    ROOM = 1,        ///< Message visible uniquement dans la room actuelle
    PRIVATE = 2,     ///< Message privé entre deux joueurs
    SYSTEM = 3,      ///< Notification automatique du serveur
    COMMAND = 4      ///< Commande de chat (/help, /rooms, etc.)
};

/**
 * @struct ChatMessage
 * @brief Structure représentant un message de chat complet
 */
struct ChatMessage {
    ChatMessageType type;           ///< Type de message
    int senderId;                   ///< ID du joueur émetteur (-1 si système)
    std::string senderName;         ///< Nom d'affichage de l'émetteur
    int recipientId;                ///< ID du destinataire (pour PRIVATE), -1 sinon
    int roomId;                     ///< ID de la room (pour ROOM), -1 sinon
    std::string content;            ///< Contenu du message
    uint64_t timestamp;             ///< Horodatage (millisecondes depuis epoch)
    
    ChatMessage()
        : type(ChatMessageType::GLOBAL)
        , senderId(-1)
        , senderName("System")
        , recipientId(-1)
        , roomId(-1)
        , content("")
        , timestamp(0)
    {}
};

/**
 * @struct ChatCommand
 * @brief Commande de chat parsée
 */
struct ChatCommand {
    std::string command;            ///< Nom de la commande (help, rooms, whisper, etc.)
    std::vector<std::string> args;  ///< Arguments de la commande
    int senderId;                   ///< ID du joueur qui exécute la commande
    
    ChatCommand() : senderId(-1) {}
};

/**
 * @brief Types de notifications système
 */
namespace SystemNotification {
    inline std::string playerJoined(const std::string& playerName) {
        return "[SYSTEM] " + playerName + " a rejoint le serveur";
    }
    
    inline std::string playerLeft(const std::string& playerName) {
        return "[SYSTEM] " + playerName + " a quitté le serveur";
    }
    
    inline std::string playerJoinedRoom(const std::string& playerName, int roomId) {
        return "[SYSTEM] " + playerName + " a rejoint la Room #" + std::to_string(roomId);
    }
    
    inline std::string playerLeftRoom(const std::string& playerName, int roomId) {
        return "[SYSTEM] " + playerName + " a quitté la Room #" + std::to_string(roomId);
    }
    
    inline std::string gameStarted() {
        return "[SYSTEM] La partie commence !";
    }
    
    inline std::string gameEnded(const std::string& result) {
        return "[SYSTEM] Partie terminée - " + result;
    }
    
    inline std::string invalidCommand(const std::string& cmd) {
        return "[SYSTEM] Commande invalide: " + cmd + ". Tapez /help pour voir les commandes";
    }
}

#endif // CHAT_MESSAGE_HPP
