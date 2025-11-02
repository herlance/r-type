/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** MessageService.hpp - Server-side chat and messaging service
*/

#pragma once
#ifndef MESSAGE_SERVICE_HPP
#define MESSAGE_SERVICE_HPP

#include "../../engine/include/network/ChatMessage.hpp"
#include "../../engine/include/network/ChatSerializer.hpp"
#include <unordered_map>
#include <vector>
#include <string>
#include <deque>
#include <algorithm>
#include <chrono>
#include <iostream>

/**
 * @class MessageService
 * @brief Gère tous les aspects de la messagerie serveur
 * 
 * Responsabilités:
 * - Routing des messages (global, room, privé)
 * - Gestion des commandes de chat
 * - Anti-spam et validation
 * - Historique des messages
 * - Broadcast aux clients appropriés
 */
class MessageService {
public:
    /**
     * @brief Configuration anti-spam
     */
    struct SpamConfig {
        size_t maxMessagesPerMinute = 20;     ///< Messages max par minute
        size_t maxMessageLength = 256;        ///< Longueur max d'un message
        size_t minMessageInterval = 500;      ///< Intervalle min entre messages (ms)
    };
    
    /**
     * @brief Info sur un joueur pour le chat
     */
    struct PlayerInfo {
        int clientId;
        std::string name;
        int roomId;                           ///< -1 si pas dans une room
        uint64_t lastMessageTime;
        int messageCount;
    };

private:
    std::unordered_map<int, PlayerInfo> _players;       ///< clientId -> PlayerInfo
    std::deque<ChatMessage> _globalHistory;             ///< Historique global
    std::unordered_map<int, std::deque<ChatMessage>> _roomHistory; ///< roomId -> history
    SpamConfig _spamConfig;
    size_t _maxHistorySize;

public:
    MessageService()
        : _maxHistorySize(100)
    {}
    
    /**
     * @brief Enregistre un joueur dans le système de messagerie
     */
    void registerPlayer(int clientId, const std::string& name, int roomId = -1) {
        PlayerInfo info;
        info.clientId = clientId;
        info.name = name;
        info.roomId = roomId;
        info.lastMessageTime = 0;
        info.messageCount = 0;
        _players[clientId] = info;
        
        std::cout << "[MessageService] Player registered: " << name 
                  << " (clientId=" << clientId << ")" << std::endl;
    }
    
    /**
     * @brief Supprime un joueur du système
     */
    void unregisterPlayer(int clientId) {
        auto it = _players.find(clientId);
        if (it != _players.end()) {
            std::cout << "[MessageService] Player unregistered: " << it->second.name << std::endl;
            _players.erase(it);
        }
    }
    
    /**
     * @brief Met à jour la room d'un joueur
     */
    void updatePlayerRoom(int clientId, int roomId) {
        auto it = _players.find(clientId);
        if (it != _players.end()) {
            it->second.roomId = roomId;
        }
    }
    
    /**
     * @brief Valide un message (anti-spam, contenu)
     */
    bool validateMessage(int clientId, const std::string& content) {
        // Message vide
        if (content.empty()) {
            return false;
        }
        
        // Message trop long
        if (content.size() > _spamConfig.maxMessageLength) {
            return false;
        }
        
        // Vérifier l'intervalle
        auto it = _players.find(clientId);
        if (it == _players.end()) {
            return false;
        }
        
        uint64_t now = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()
        ).count();
        
        if (it->second.lastMessageTime > 0) {
            uint64_t interval = now - it->second.lastMessageTime;
            if (interval < _spamConfig.minMessageInterval) {
                std::cout << "[MessageService] Spam detected from player " 
                          << it->second.name << std::endl;
                return false;
            }
        }
        
        it->second.lastMessageTime = now;
        it->second.messageCount++;
        
        return true;
    }
    
    /**
     * @brief Traite un message entrant et retourne la liste des destinataires
     */
    std::vector<int> processMessage(ChatMessage& msg) {
        std::vector<int> recipients;
        
        // Valider le message
        if (!validateMessage(msg.senderId, msg.content)) {
            return recipients; // Vide = pas de diffusion
        }
        
        // Ajouter timestamp si absent
        if (msg.timestamp == 0) {
            msg.timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::system_clock::now().time_since_epoch()
            ).count();
        }
        
        // Ajouter le nom de l'émetteur
        auto senderIt = _players.find(msg.senderId);
        if (senderIt != _players.end()) {
            msg.senderName = senderIt->second.name;
        }
        
        // Routing selon le type
        switch (msg.type) {
            case ChatMessageType::GLOBAL:
                recipients = broadcastGlobal(msg);
                _globalHistory.push_back(msg);
                trimHistory(_globalHistory);
                break;
                
            case ChatMessageType::ROOM:
                recipients = broadcastRoom(msg);
                _roomHistory[msg.roomId].push_back(msg);
                trimHistory(_roomHistory[msg.roomId]);
                break;
                
            case ChatMessageType::PRIVATE:
                recipients = sendPrivate(msg);
                break;
                
            case ChatMessageType::SYSTEM:
                // Messages système gérés différemment
                recipients = broadcastSystem(msg);
                break;
                
            case ChatMessageType::COMMAND:
                // Commandes traitées séparément
                recipients = processCommand(msg);
                break;
        }
        
        return recipients;
    }
    
    /**
     * @brief Parse et exécute une commande de chat
     */
    std::vector<int> processCommand(const ChatMessage& msg) {
        std::vector<int> recipients;
        
        ChatCommand cmd = parseCommand(msg.content);
        cmd.senderId = msg.senderId;
        
        if (cmd.command == "help") {
            recipients = {msg.senderId};
            // Envoyer le message d'aide
        } else if (cmd.command == "rooms") {
            recipients = {msg.senderId};
            // Lister les rooms
        } else if (cmd.command == "whisper" || cmd.command == "w") {
            // Géré comme message PRIVATE
        } else if (cmd.command == "leave") {
            updatePlayerRoom(msg.senderId, -1);
        } else {
            // Commande inconnue
            recipients = {msg.senderId};
        }
        
        return recipients;
    }
    
    /**
     * @brief Crée un message système
     */
    ChatMessage createSystemMessage(const std::string& content, int roomId = -1) {
        ChatMessage msg;
        msg.type = ChatMessageType::SYSTEM;
        msg.senderId = -1;
        msg.senderName = "System";
        msg.content = content;
        msg.roomId = roomId;
        msg.timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()
        ).count();
        return msg;
    }
    
    /**
     * @brief Envoie une notification système globale
     */
    std::vector<int> broadcastSystemNotification(const std::string& notification) {
        ChatMessage msg = createSystemMessage(notification);
        return broadcastGlobal(msg);
    }
    
    /**
     * @brief Envoie une notification système à une room
     */
    std::vector<int> broadcastSystemNotificationToRoom(const std::string& notification, int roomId) {
        ChatMessage msg = createSystemMessage(notification, roomId);
        return broadcastRoom(msg);
    }

private:
    /**
     * @brief Broadcast global (tous les joueurs)
     */
    std::vector<int> broadcastGlobal(const ChatMessage& /*msg*/) {
        std::vector<int> recipients;
        for (const auto& [clientId, _] : _players) {
            recipients.push_back(clientId);
        }
        return recipients;
    }
    
    /**
     * @brief Broadcast dans une room
     */
    std::vector<int> broadcastRoom(const ChatMessage& msg) {
        std::vector<int> recipients;
        for (const auto& [clientId, info] : _players) {
            if (info.roomId == msg.roomId) {
                recipients.push_back(clientId);
            }
        }
        return recipients;
    }
    
    /**
     * @brief Message privé
     */
    std::vector<int> sendPrivate(const ChatMessage& msg) {
        std::vector<int> recipients;
        
        // Vérifier que le destinataire existe
        if (_players.find(msg.recipientId) != _players.end()) {
            recipients.push_back(msg.recipientId);
            recipients.push_back(msg.senderId); // L'émetteur reçoit aussi (confirmation)
        }
        
        return recipients;
    }
    
    /**
     * @brief Broadcast message système
     */
    std::vector<int> broadcastSystem(const ChatMessage& msg) {
        if (msg.roomId >= 0) {
            return broadcastRoom(msg);
        }
        return broadcastGlobal(msg);
    }
    
    /**
     * @brief Parse une commande de chat
     */
    ChatCommand parseCommand(const std::string& content) {
        ChatCommand cmd;
        
        if (content.empty() || content[0] != '/') {
            return cmd;
        }
        
        // Extraire commande et arguments
        size_t spacePos = content.find(' ');
        if (spacePos == std::string::npos) {
            cmd.command = content.substr(1); // Sans le '/'
        } else {
            cmd.command = content.substr(1, spacePos - 1);
            
            // Parser les arguments
            size_t start = spacePos + 1;
            while (start < content.size()) {
                size_t end = content.find(' ', start);
                if (end == std::string::npos) {
                    cmd.args.push_back(content.substr(start));
                    break;
                }
                cmd.args.push_back(content.substr(start, end - start));
                start = end + 1;
            }
        }
        
        return cmd;
    }
    
    /**
     * @brief Limite la taille de l'historique
     */
    void trimHistory(std::deque<ChatMessage>& history) {
        while (history.size() > _maxHistorySize) {
            history.pop_front();
        }
    }
};

#endif // MESSAGE_SERVICE_HPP
