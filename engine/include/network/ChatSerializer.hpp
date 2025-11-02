/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** ChatSerializer.hpp - Serialization for chat messages
*/

#pragma once
#ifndef CHAT_SERIALIZER_HPP
#define CHAT_SERIALIZER_HPP

#include "ChatMessage.hpp"
#include <vector>
#include <cstring>

/**
 * @class ChatSerializer
 * @brief Sérialisation et désérialisation des messages de chat pour le réseau
 */
class ChatSerializer {
public:
    /**
     * @brief Sérialise un message de chat en buffer binaire
     * Format: [type:1][senderId:4][senderNameLen:2][senderName:N][recipientId:4]
     *         [roomId:4][timestamp:8][contentLen:2][content:N]
     */
    static std::vector<uint8_t> serialize(const ChatMessage& msg) {
        std::vector<uint8_t> buffer;
        
        // Type (1 byte)
        buffer.push_back(static_cast<uint8_t>(msg.type));
        
        // SenderId (4 bytes)
        const auto senderId = static_cast<int32_t>(msg.senderId);
        buffer.insert(buffer.end(), 
                     reinterpret_cast<const uint8_t*>(&senderId),
                     reinterpret_cast<const uint8_t*>(&senderId) + sizeof(senderId));
        
        // SenderName length (2 bytes) + content
        const auto nameLen = static_cast<uint16_t>(msg.senderName.size());
        buffer.insert(buffer.end(),
                     reinterpret_cast<const uint8_t*>(&nameLen),
                     reinterpret_cast<const uint8_t*>(&nameLen) + sizeof(nameLen));
        buffer.insert(buffer.end(), msg.senderName.begin(), msg.senderName.end());
        
        // RecipientId (4 bytes)
        const auto recipientId = static_cast<int32_t>(msg.recipientId);
        buffer.insert(buffer.end(),
                     reinterpret_cast<const uint8_t*>(&recipientId),
                     reinterpret_cast<const uint8_t*>(&recipientId) + sizeof(recipientId));
        
        // RoomId (4 bytes)
        const auto roomId = static_cast<int32_t>(msg.roomId);
        buffer.insert(buffer.end(),
                     reinterpret_cast<const uint8_t*>(&roomId),
                     reinterpret_cast<const uint8_t*>(&roomId) + sizeof(roomId));
        
        // Timestamp (8 bytes)
        buffer.insert(buffer.end(),
                     reinterpret_cast<const uint8_t*>(&msg.timestamp),
                     reinterpret_cast<const uint8_t*>(&msg.timestamp) + sizeof(msg.timestamp));
        
        // Content length (2 bytes) + content
        const auto contentLen = static_cast<uint16_t>(msg.content.size());
        buffer.insert(buffer.end(),
                     reinterpret_cast<const uint8_t*>(&contentLen),
                     reinterpret_cast<const uint8_t*>(&contentLen) + sizeof(contentLen));
        buffer.insert(buffer.end(), msg.content.begin(), msg.content.end());
        
        return buffer;
    }
    
    /**
     * @brief Désérialise un buffer binaire en message de chat
     */
    static ChatMessage deserialize(const std::vector<uint8_t>& buffer) {
        ChatMessage msg;
        size_t offset = 0;
        
        if (buffer.size() < 1) return msg;
        
        // Type
        msg.type = static_cast<ChatMessageType>(buffer[offset++]);
        
        // SenderId
        if (offset + sizeof(int32_t) > buffer.size()) return msg;
        std::memcpy(&msg.senderId, &buffer[offset], sizeof(int32_t));
        offset += sizeof(int32_t);
        
        // SenderName
        if (offset + sizeof(uint16_t) > buffer.size()) return msg;
        uint16_t nameLen;
        std::memcpy(&nameLen, &buffer[offset], sizeof(uint16_t));
        offset += sizeof(uint16_t);
        
        if (offset + nameLen > buffer.size()) return msg;
        msg.senderName = std::string(buffer.begin() + offset, buffer.begin() + offset + nameLen);
        offset += nameLen;
        
        // RecipientId
        if (offset + sizeof(int32_t) > buffer.size()) return msg;
        std::memcpy(&msg.recipientId, &buffer[offset], sizeof(int32_t));
        offset += sizeof(int32_t);
        
        // RoomId
        if (offset + sizeof(int32_t) > buffer.size()) return msg;
        std::memcpy(&msg.roomId, &buffer[offset], sizeof(int32_t));
        offset += sizeof(int32_t);
        
        // Timestamp
        if (offset + sizeof(uint64_t) > buffer.size()) return msg;
        std::memcpy(&msg.timestamp, &buffer[offset], sizeof(uint64_t));
        offset += sizeof(uint64_t);
        
        // Content
        if (offset + sizeof(uint16_t) > buffer.size()) return msg;
        uint16_t contentLen;
        std::memcpy(&contentLen, &buffer[offset], sizeof(uint16_t));
        offset += sizeof(uint16_t);
        
        if (offset + contentLen > buffer.size()) return msg;
        msg.content = std::string(buffer.begin() + offset, buffer.begin() + offset + contentLen);
        
        return msg;
    }
};

#endif // CHAT_SERIALIZER_HPP
