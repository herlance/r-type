#pragma once

#include "HubTypes.hpp"

#include <SFML/Network/IpAddress.hpp>
#include <SFML/Network/Packet.hpp>
#include <SFML/Network/UdpSocket.hpp>

#include <chrono>
#include <vector>

namespace rtype::hub {

/**
 * @brief Représente une instance de partie isolée.
 */
class Room {
public:
    Room(int id, sf::IpAddress hostAddress, unsigned short hostPort);

    int id() const noexcept { return _id; }
    RoomState state() const noexcept { return _state; }
    const std::vector<PlayerInfo>& players() const noexcept { return _players; }

    void setState(RoomState state) noexcept { _state = state; }
    void setHostEndpoint(sf::IpAddress address, unsigned short port) noexcept;

    bool contains(int playerId) const noexcept;
    bool isFull() const noexcept;
    bool isEmpty() const noexcept { return _players.empty(); }

    void addPlayer(const PlayerInfo& player);
    void removePlayer(int playerId);

    void update(std::chrono::steady_clock::time_point now);

    void broadcast(sf::Packet& packet, sf::UdpSocket& socket) const;

    sf::IpAddress hostAddress() const noexcept { return _hostAddress; }
    unsigned short hostPort() const noexcept { return _hostPort; }
    bool hasPlayer(uint32_t playerId) const noexcept;
    int getId() const noexcept {
        return _id;
    }


private:
    int _id;
    sf::IpAddress _hostAddress;
    unsigned short _hostPort;
    RoomState _state {RoomState::Waiting};
    std::vector<PlayerInfo> _players;
    std::chrono::steady_clock::time_point _lastUpdate;
};

} // namespace rtype::hub
