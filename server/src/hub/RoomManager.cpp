#include "hub/RoomManager.hpp"

#include <algorithm>
#include <iostream>

namespace rtype::hub {

Room& RoomManager::createRoom(sf::IpAddress host, unsigned short port)
{
    const int roomId = _nextRoomId++;
    auto room = std::make_unique<Room>(roomId, std::move(host), port);
    Room& ref = *room;
    _rooms.emplace(roomId, std::move(room));
    std::cout << "[RoomManager] Created room " << roomId << " (host=" << ref.hostAddress().toString() << ", port=" << ref.hostPort() << ")" << std::endl;
    return ref;
}

void RoomManager::removeRoom(int roomId)
{
    _rooms.erase(roomId);
    std::cout << "[RoomManager] Removed room " << roomId << std::endl;
}

Room* RoomManager::findRoom(int roomId) noexcept
{
    if (auto it = _rooms.find(roomId); it != _rooms.end()) {
        return it->second.get();
    }
    return nullptr;
}

const Room* RoomManager::findRoom(int roomId) const noexcept
{
    if (auto it = _rooms.find(roomId); it != _rooms.end()) {
        return it->second.get();
    }
    return nullptr;
}

Room* RoomManager::findJoinableRoom()
{
    for (auto& [_, room] : _rooms) {
        if (room->state() == RoomState::Waiting && !room->isFull()) {
            return room.get();
        }
    }
    return nullptr;
}

Room* RoomManager::findRoomByPlayerId(uint32_t playerId)
{
    for (auto& [roomId, room] : _rooms) {
        if (room && room->hasPlayer(playerId)) {
            return room.get();
        }
    }
    return nullptr;
}

std::vector<int> RoomManager::activeRoomIds() const
{
    std::vector<int> ids;
    ids.reserve(_rooms.size());
    for (const auto& [roomId, _] : _rooms) {
        ids.push_back(roomId);
    }
    return ids;
}

void RoomManager::forEachRoom(const std::function<void(Room&)>& visitor)
{
    for (auto& [_, room] : _rooms) {
        visitor(*room);
    }
}

} // namespace rtype::hub
