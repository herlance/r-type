#include "../include/network/RoomManager.hpp"

namespace rtype::network {

uint32_t RoomManager::createRoom() {
    std::lock_guard<std::mutex> lock(mutex_);
    uint32_t roomId = generateRoomId();
    rooms_[roomId] = std::make_shared<Room>(roomId);
    return roomId;
}

void RoomManager::removeRoom(uint32_t roomId) {
    std::lock_guard<std::mutex> lock(mutex_);
    rooms_.erase(roomId);
}

std::shared_ptr<Room> RoomManager::getRoom(uint32_t roomId) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = rooms_.find(roomId);
    return (it != rooms_.end()) ? it->second : nullptr;
}

void RoomManager::addPlayerToRoom(uint32_t roomId, const PlayerInfo& player) {
    if (auto room = getRoom(roomId)) {
        room->addPlayer(player);
    }
}

void RoomManager::removePlayerFromRoom(uint32_t roomId, uint32_t playerId) {
    if (auto room = getRoom(roomId)) {
        room->removePlayer(playerId);
        if (room->isEmpty()) {
            removeRoom(roomId);
        }
    }
}

std::shared_ptr<Room> RoomManager::findAvailableRoom() {
    std::lock_guard<std::mutex> lock(mutex_);
    for (const auto& [_, room] : rooms_) {
        if (!room->isFull() && room->getState() == RoomState::WAITING) {
            return room;
        }
    }
    // Aucune room disponible trouvée, en créer une nouvelle
    uint32_t newRoomId = createRoom();
    return rooms_[newRoomId];
}

uint32_t RoomManager::generateRoomId() {
    return nextRoomId_++;
}

} // namespace rtype::network