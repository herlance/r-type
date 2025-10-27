#pragma once

#include "Room.hpp"
#include <unordered_map>
#include <memory>
#include <mutex>

namespace rtype::network {

class RoomManager {
public:
    RoomManager() = default;

    uint32_t createRoom();
    void removeRoom(uint32_t roomId);
    std::shared_ptr<Room> getRoom(uint32_t roomId);
    void addPlayerToRoom(uint32_t roomId, const PlayerInfo& player);
    void removePlayerFromRoom(uint32_t roomId, uint32_t playerId);
    std::shared_ptr<Room> findAvailableRoom();

private:
    std::mutex mutex_;
    std::unordered_map<uint32_t, std::shared_ptr<Room>> rooms_;
    uint32_t nextRoomId_ = 1;

    uint32_t generateRoomId();
};

} // namespace rtype::network