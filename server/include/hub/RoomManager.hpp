#pragma once

#include "Room.hpp"

#include <functional>
#include <memory>
#include <optional>
#include <unordered_map>
#include <vector>

namespace rtype::hub {

/**
 * @brief Gestionnaire de rooms responsable de leur cycle de vie.
 */
class RoomManager {
public:
    RoomManager() = default;

    Room& createRoom(sf::IpAddress host, unsigned short port);
    void removeRoom(int roomId);

    Room* findRoom(int roomId) noexcept;
    const Room* findRoom(int roomId) const noexcept;

    Room* findJoinableRoom();
    Room* findRoomByPlayerId(uint32_t playerId);

    std::vector<int> activeRoomIds() const;

    void forEachRoom(const std::function<void(Room&)>& visitor);

private:
    int _nextRoomId {1};
    std::unordered_map<int, std::unique_ptr<Room>> _rooms;
};

} // namespace rtype::hub
