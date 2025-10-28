#pragma once

#include "HubTypes.hpp"
#include "RoomManager.hpp"

#include <deque>
#include <functional>
#include <unordered_set>

namespace rtype::hub {

/**
 * @brief Service responsable d'associer les joueurs disponibles aux rooms.
 */
class Matchmaker {
public:
    explicit Matchmaker(RoomManager& manager);

    void enqueue(int playerId);
    void remove(int playerId);
    bool isQueued(int playerId) const noexcept;
    std::size_t queuePosition(int playerId) const;

    void update(const std::unordered_map<int, PlayerInfo>& players,
                const std::function<void(Room&, const std::vector<PlayerInfo>&)>& onAssignment);

private:
    RoomManager& _roomManager;
    std::deque<int> _queue;
    std::unordered_set<int> _queuedIds;
};

} // namespace rtype::hub
