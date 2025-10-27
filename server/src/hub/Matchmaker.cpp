#include "hub/Matchmaker.hpp"

#include <algorithm>
#include <iostream>

namespace rtype::hub {

Matchmaker::Matchmaker(RoomManager& manager)
    : _roomManager(manager)
{
}

void Matchmaker::enqueue(int playerId)
{
    if (_queuedIds.insert(playerId).second) {
        _queue.push_back(playerId);
        std::cout << "[Matchmaker] Enqueued player " << playerId << " (queue size=" << _queue.size() << ")" << std::endl;
    } else {
        std::cout << "[Matchmaker] Player " << playerId << " already queued" << std::endl;
    }
}

void Matchmaker::remove(int playerId)
{
    if (_queuedIds.erase(playerId) == 0) {
        return;
    }
    _queue.erase(std::remove(_queue.begin(), _queue.end(), playerId), _queue.end());
    std::cout << "[Matchmaker] Removed player " << playerId << " from queue (new size=" << _queue.size() << ")" << std::endl;
}

bool Matchmaker::isQueued(int playerId) const noexcept
{
    return _queuedIds.contains(playerId);
}

std::size_t Matchmaker::queuePosition(int playerId) const
{
    std::size_t index = 0;
    for (const int queuedId : _queue) {
        if (queuedId == playerId) {
            return index;
        }
        ++index;
    }
    return static_cast<std::size_t>(-1);
}

void Matchmaker::update(const std::unordered_map<int, PlayerInfo>& players,
                        const std::function<void(Room&, const std::vector<PlayerInfo>&)>& onAssignment)
{
    std::cout << "[Matchmaker] Update called (queued=" << _queue.size() << ")" << std::endl;
    while (_queue.size() >= MIN_PLAYERS_PER_ROOM) {
        std::vector<PlayerInfo> playersToAssign;
        std::vector<int> assignedIds;
        
        // Collecter d'abord tous les joueurs valides
        size_t count = 0;
        for (auto it = _queue.begin(); it != _queue.end() && count < MAX_PLAYERS_PER_ROOM; ++it) {
            auto playerIt = players.find(*it);
            if (playerIt != players.end() && playerIt->second.isConnected) {
                playersToAssign.push_back(playerIt->second);
                assignedIds.push_back(*it);
                count++;
            }
        }

        if (playersToAssign.size() < MIN_PLAYERS_PER_ROOM) {
            break;
        }

        // Créer une nouvelle room pour ce groupe
        Room* room = &_roomManager.createRoom(sf::IpAddress::Any, 0);
        std::cout << "[Matchmaker] Created new room " << room->id() << " for " << playersToAssign.size() << " players" << std::endl;

        // Ajouter les joueurs à la room
        for (const auto& player : playersToAssign) {
            const int playerId = _queue.front();
            _queue.pop_front();
            _queuedIds.erase(playerId);

            auto it = players.find(playerId);
            if (it == players.end() || !it->second.isConnected) {
                std::cout << "[Matchmaker] Skipping player " << playerId << " (not found or not connected)" << std::endl;
                continue;
            }

            room->addPlayer(player);
            std::cout << "[Matchmaker] Assigned player " << player.id << " to room " << room->id()
                      << " (room size=" << room->players().size() << ")" << std::endl;
        }

        // Retirer les joueurs assignés de la file d'attente
        for (int id : assignedIds) {
            _queue.erase(std::remove(_queue.begin(), _queue.end(), id), _queue.end());
            _queuedIds.erase(id);
        }

        if (!playersToAssign.empty()) {
            onAssignment(*room, playersToAssign);
        }
    }
}

} // namespace rtype::hub
