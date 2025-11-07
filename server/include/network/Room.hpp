#pragma once

#include "PlayerInfo.hpp"
#include "NetworkProtocol.hpp"
#include <unordered_map>
#include <memory>
#include <SFML/Network.hpp>

namespace rtype::network {

enum class RoomState {
    WAITING,
    IN_GAME,
    ENDED
};

class Room {
public:
    explicit Room(uint32_t id, size_t maxPlayers = 4)
        : roomId(id), state(RoomState::WAITING), maxPlayers_(maxPlayers) {}

    void addPlayer(const PlayerInfo& player);
    void removePlayer(uint32_t playerId);
    void update();
    void broadcast(const sf::Packet& packet);
    bool isFull() const { return players.size() >= maxPlayers_; }
    bool isEmpty() const { return players.empty(); }
    RoomState getState() const { return state; }

private:
    uint32_t roomId;
    RoomState state;
    size_t maxPlayers_;
    std::unordered_map<uint32_t, PlayerInfo> players;
    sf::UdpSocket socket;

    void checkGameStart();
    void handleGameLogic();
};

} // namespace rtype::network