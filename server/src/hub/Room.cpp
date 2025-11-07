#include "hub/Room.hpp"

#include <algorithm>
#include <iostream>

namespace rtype::hub {

Room::Room(int id, sf::IpAddress hostAddress, unsigned short hostPort)
    : _id(id)
    , _hostAddress(std::move(hostAddress))
    , _hostPort(hostPort)
    , _lastUpdate(std::chrono::steady_clock::now())
{
}

void Room::setHostEndpoint(sf::IpAddress address, unsigned short port) noexcept
{
    _hostAddress = std::move(address);
    _hostPort = port;
    std::cout << "[Room " << _id << "] Host endpoint set to " << _hostAddress.toString() << ":" << _hostPort << std::endl;
}

bool Room::contains(int playerId) const noexcept
{
    return std::any_of(_players.begin(), _players.end(), [&](const PlayerInfo& info) {
        return info.id == playerId;
    });
}

bool Room::isFull() const noexcept
{
    return _players.size() >= MAX_PLAYERS_PER_ROOM;
}

void Room::addPlayer(const PlayerInfo& player)
{
    if (isFull() || contains(player.id)) {
        std::cout << "[Room " << _id << "] addPlayer ignored for " << player.id << " (full=" << isFull() << ", contains=" << contains(player.id) << ")" << std::endl;
        return;
    }
    _players.push_back(player);
    _state = RoomState::Waiting;  // Mise à jour de l'état
    _lastUpdate = std::chrono::steady_clock::now();
    std::cout << "[Room " << _id << "] Player " << player.id << " added (now=" << _players.size() << ")" << std::endl;
    
    if (_players.size() >= MIN_PLAYERS_PER_ROOM) {
        _state = RoomState::InGame;
        std::cout << "[Room " << _id << "] Room is starting game with " << _players.size() << " players" << std::endl;
    }
}

void Room::removePlayer(int playerId)
{
    auto it = std::remove_if(_players.begin(), _players.end(), [&](const PlayerInfo& info) {
        return info.id == playerId;
    });
    if (it != _players.end()) {
        _players.erase(it, _players.end());
        std::cout << "[Room " << _id << "] Player " << playerId << " removed (now=" << _players.size() << ")" << std::endl;
        if (_players.empty()) {
            _state = RoomState::Ended;
            std::cout << "[Room " << _id << "] Now empty -> state=Ended" << std::endl;
        }
        _lastUpdate = std::chrono::steady_clock::now();
    }
}

void Room::update(std::chrono::steady_clock::time_point now)
{
    (void)now;
    // Placeholder : la logique de mise à jour réseau/jeu sera injectée ici.
}

void Room::broadcast(sf::Packet& packet, sf::UdpSocket& socket) const
{
    for (const auto& player : _players) {
        if (!player.isConnected) {
            continue;
        }
        sf::Packet copy(packet);
        auto status = socket.send(copy, player.address, player.port);
        if (status != sf::Socket::Done) {
            std::cerr << "[Room " << _id << "] Failed to send packet to " << player.address.toString() << ":" << player.port << " (status=" << status << ")" << std::endl;
        }
    }
    for (const auto& p : _players) {
        socket.send(packet, p.address, p.port);
    }
}

bool Room::hasPlayer(uint32_t playerId) const noexcept
{
    return contains(playerId);
}

} // namespace rtype::hub
