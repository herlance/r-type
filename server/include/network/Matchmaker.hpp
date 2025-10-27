#pragma once

#include "PlayerInfo.hpp"
#include "RoomManager.hpp"
#include <queue>
#include <mutex>
#include <memory>

namespace rtype::network {

class Matchmaker {
public:
    explicit Matchmaker(std::shared_ptr<RoomManager> roomManager)
        : roomManager_(roomManager) {}

    void addToQueue(const PlayerInfo& player);
    void removeFromQueue(uint32_t playerId);
    void update();

private:
    std::mutex mutex_;
    std::queue<PlayerInfo> playerQueue_;
    std::shared_ptr<RoomManager> roomManager_;

    void tryCreateMatch();
};

} // namespace rtype::network