/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** HubServer.cpp
*/

#include "hub/HubServer.hpp"

#include <SFML/System/Clock.hpp>

#include <chrono>
#include <iostream>
#include <stdexcept>
#include <thread>
#include <vector>
#include <algorithm>

#include "../../../engine/include/network/Server.hpp" 

namespace rtype::hub {

namespace {
struct RoomAssignmentData {
    int roomId;
    sf::IpAddress host;
    unsigned short port;
    std::vector<PlayerInfo> players;
};
} // namespace



HubServer::HubServer(unsigned short port)
: _port(port)
, _matchmaker(_roomManager)
{
    std::cout << "[Hub] Created with port " << _port << std::endl;
}

HubServer::~HubServer()
{
    std::cout << "[Hub] Destroying" << std::endl;
    stop();
}

void HubServer::start()
{
    if (_running.exchange(true)) {
        std::cout << "[Hub] Already running, start ignored" << std::endl;
        return;
    }
    
    std::cout << "[Hub] Starting up..." << std::endl;
    if (_socket.bind(_port) != sf::Socket::Done) {
        _running = false;
        std::cerr << "[Hub] Failed to bind UDP socket on port " << _port << std::endl;
        throw std::runtime_error("Failed to bind hub socket on port " + std::to_string(_port));
    }
    _socket.setBlocking(false);
    
    std::cout << "[Hub] Successfully bound to port " << _port << ", starting worker thread" << std::endl;
    _worker = std::thread(&HubServer::workerLoop, this);
}

void HubServer::attachEngineServer(rtype::network::Server* server)
{
    if (!server) return;

    server->setOnClientReconnect([this](const sockaddr_in& addr, socklen_t /*len*/, uint32_t playerId) -> bool {
        std::scoped_lock lock(_mutex);

        auto it = _players.find(static_cast<int>(playerId));
        if (it == _players.end()) {
            return false;
        }

        sf::IpAddress ip(inet_ntoa(addr.sin_addr));
        unsigned short port = ntohs(addr.sin_port);

        it->second.address = ip;
        it->second.port = port;
        it->second.isConnected = true;
        it->second.lastHeartbeat = std::chrono::steady_clock::now();

        std::cout << "[Hub] Reconnected player " << it->second.name
                  << " (id=" << playerId << ") from " << ip.toString()
                  << ":" << port << std::endl;
        return true;
    });
}

void HubServer::stop()
{
    if (!_running.exchange(false)) {
        std::cout << "[Hub] Already stopped" << std::endl;
        return;
    }

    std::cout << "[Hub] Stopping hub server (active players=" << playerCount() 
              << ", rooms=" << roomCount() << ")..." << std::endl;

    if (_worker.joinable()) {
        std::cout << "[Hub] Waiting for worker thread to finish..." << std::endl;
        _worker.join();
    }

    _socket.unbind();
    std::cout << "[Hub] Successfully stopped and unbound from port " << _port << std::endl;
}

std::string HubServer::listRoomsString() const
{
    std::ostringstream oss;
    oss << "ROOMS: not implemented\n";
    return oss.str();
}

std::size_t HubServer::playerCount() const
{
    std::scoped_lock lock(_mutex);
    return _players.size();
}

std::size_t HubServer::roomCount() const
{
    std::scoped_lock lock(_mutex);
    return _roomManager.activeRoomIds().size();
}

void HubServer::workerLoop()
{
    sf::Clock tickClock;
    while (_running) {
        processIncoming();
        if (tickClock.getElapsedTime().asMilliseconds() > 50) {
            checkTimeouts();  // Vérifier les timeouts
            dispatchMatchmaking();
            tickClock.restart();
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
}

void HubServer::processIncoming()
{
    sf::Packet packet;
    sf::IpAddress sender;
    unsigned short senderPort = 0;

    for (;;) {
        const sf::Socket::Status status = _socket.receive(packet, sender, senderPort);
        if (status == sf::Socket::NotReady) {
            break;
        }
        if (status != sf::Socket::Done) {
            if (status != sf::Socket::Disconnected) {
                std::cerr << "[Hub] Socket receive error: " << status << std::endl;
            }
            break;
        }

        processPacket(packet, sender, senderPort);
        packet.clear();
    }
}

void HubServer::processPacket(sf::Packet& packet, const sf::IpAddress& address, unsigned short port)
{
    sf::Uint8 typeRaw = 0;
    if (!(packet >> typeRaw)) {
        std::cerr << "[Hub] Failed to read message type from " << address << ":" << port << std::endl;
        return;
    }

    const auto type = static_cast<HubMessageType>(typeRaw);
    std::cout << "[Hub] Received " << (type == HubMessageType::Hello ? "HELLO" :
                                     type == HubMessageType::HelloAck ? "HELLO_ACK" :
                                     type == HubMessageType::Disconnect ? "DISCONNECT" :
                                     type == HubMessageType::QueueUpdate ? "QUEUE_UPDATE" :
                                     type == HubMessageType::RoomAssignment ? "ROOM_ASSIGNMENT" :
                                     type == HubMessageType::Heartbeat ? "HEARTBEAT" : "UNKNOWN")
              << " from " << address << ":" << port << std::endl;

    switch (type) {
    case HubMessageType::Hello:
        handleHello(packet, address, port);
        break;
    case HubMessageType::Disconnect:
        handleDisconnect(packet, address, port);
        break;
    case HubMessageType::Heartbeat:
        {
            sf::Int32 playerId = -1;
            if (packet >> playerId) {
                std::scoped_lock lock(_mutex);
                if (auto it = _players.find(static_cast<int>(playerId)); it != _players.end()) {
                    it->second.isConnected = true;
                    it->second.lastHeartbeat = std::chrono::steady_clock::now();
                    std::cout << "[Hub] Heartbeat from player " << playerId 
                             << " (" << address << ":" << port << ")" << std::endl;
                }
            }
        }
        break;
    default:
        std::cerr << "[Hub] Unhandled message type " << static_cast<int>(typeRaw)
                  << " from " << address << ":" << port << std::endl;
        break;
    }
}

void HubServer::handleHello(sf::Packet& packet, const sf::IpAddress& address, unsigned short port)
{
    std::string requestedName;
    if (!(packet >> requestedName) || requestedName.empty()) {
        requestedName = "Player" + std::to_string(_nextPlayerId);
    }

    std::cout << "[Hub] New connection from " << address << ":" << port 
              << " requesting name '" << requestedName << "'" << std::endl;

    PlayerInfo newPlayer;
    std::size_t queuePosition = 0;
    {
        std::scoped_lock lock(_mutex);
        newPlayer.id = _nextPlayerId++;
        newPlayer.address = address;
        newPlayer.port = port;
        newPlayer.name = requestedName;
        newPlayer.isConnected = true;
        newPlayer.lastHeartbeat = std::chrono::steady_clock::now();
        _players[newPlayer.id] = newPlayer;
        
        std::cout << "[Hub] Assigned ID " << newPlayer.id << " to " << requestedName 
                  << " (" << address << ":" << port << ")" << std::endl;
        
        _matchmaker.enqueue(newPlayer.id);
        queuePosition = _matchmaker.queuePosition(newPlayer.id);
    }

    sf::Packet ack;
    ack << static_cast<sf::Uint8>(HubMessageType::HelloAck);
    ack << static_cast<sf::Int32>(newPlayer.id);
    ack << requestedName;
    if (_socket.send(ack, address, port) != sf::Socket::Done) {
        std::cerr << "[Hub] Failed to send HELLO_ACK to " << address << ":" << port << std::endl;
    } else {
        std::cout << "[Hub] Sent HELLO_ACK to " << requestedName << " (id=" << newPlayer.id 
                  << ", addr=" << address << ":" << port << ")" << std::endl;
    }

    notifyQueuePosition(newPlayer.id, queuePosition);
}

void HubServer::handleDisconnect(sf::Packet& packet, const sf::IpAddress& address, unsigned short port)
{
    sf::Int32 playerId = -1;
    if (!(packet >> playerId)) {
        std::cerr << "[Hub] Malformed DISCONNECT from " << address << ":" << port << std::endl;
        return;
    }

    std::cout << "[Hub] Received DISCONNECT from player " << playerId 
              << " (" << address << ":" << port << ")" << std::endl;

    std::scoped_lock lock(_mutex);
    auto* player = findPlayer(static_cast<int>(playerId));
    if (player) {
        std::cout << "[Hub] Processing disconnect for " << player->name 
                  << " (id=" << playerId << ")" << std::endl;
    }
    removePlayerInternal(static_cast<int>(playerId));
}

void HubServer::dispatchMatchmaking()
{
    std::cout << "[Hub] Running matchmaking dispatch..." << std::endl;
    
    std::vector<RoomAssignmentData> assignments;
    {
        std::scoped_lock lock(_mutex);
        size_t connectedPlayers = 0;
        for (const auto& [_, player] : _players) {
            if (player.isConnected) {
                connectedPlayers++;
            }
        }
        std::cout << "[Hub] Current state: " << connectedPlayers << " connected players (" 
                  << _players.size() << " total), "
                  << _roomManager.activeRoomIds().size() << " active rooms" << std::endl;
                  
        _matchmaker.update(_players, [&](Room& room, const std::vector<PlayerInfo>& players) {
            if (room.hostPort() == 0 && !players.empty()) {
                std::cout << "[Hub] Setting room " << room.id() << " host to "
                          << players.front().name << "'s endpoint ("
                          << players.front().address << ":" << _gamePort << ")" << std::endl;
                room.setHostEndpoint(players.front().address, _gamePort);
            }
            
            if (room.players().size() >= MIN_PLAYERS_PER_ROOM) {
                std::cout << "[Hub] Room " << room.id() << " has enough players, setting state to InGame" << std::endl;
                room.setState(RoomState::InGame);
            }
            
            for (const auto& info : players) {
                if (auto it = _players.find(info.id); it != _players.end()) {
                    it->second.roomId = room.id();
                    std::cout << "[Hub] Updated player " << info.name << " (id=" << info.id 
                              << ") with room assignment " << room.id() << std::endl;
                }
            }

            RoomAssignmentData data;
            data.roomId = room.id();
            data.host = room.hostAddress();
            data.port = room.hostPort();
            data.players = players;
            assignments.push_back(std::move(data));
            
            std::cout << "[Hub] Created assignment for room " << room.id() 
                      << " with " << players.size() << " players" << std::endl;
        });
    }

    for (const auto& assignment : assignments) {
        if (Room* room = _roomManager.findRoom(assignment.roomId)) {
            notifyRoomAssignment(*room, assignment.players);
        }
    }
}

void HubServer::notifyQueuePosition(int playerId, std::size_t position)
{
    if (position == static_cast<std::size_t>(-1)) {
        std::cout << "[Hub] Not sending queue position to player " << playerId 
                  << " (invalid position)" << std::endl;
        return;
    }

    PlayerInfo playerCopy;
    {
        std::scoped_lock lock(_mutex);
        auto it = _players.find(playerId);
        if (it == _players.end()) {
            std::cout << "[Hub] Not sending queue position: player " << playerId 
                      << " not found" << std::endl;
            return;
        }
        playerCopy = it->second;
    }

    sf::Packet packet;
    packet << static_cast<sf::Uint8>(HubMessageType::QueueUpdate);
    packet << static_cast<sf::Uint32>(position + 1);
    
    if (_socket.send(packet, playerCopy.address, playerCopy.port) != sf::Socket::Done) {
        std::cerr << "[Hub] Failed to send queue position to " << playerCopy.name 
                  << " (id=" << playerId << ")" << std::endl;
    } else {
        std::cout << "[Hub] Sent queue position " << (position + 1) << " to " 
                  << playerCopy.name << " (id=" << playerId << ")" << std::endl;
    }
}

void HubServer::notifyRoomAssignment(const Room& room, const std::vector<PlayerInfo>& playersAssigned)
{
    std::cout << "[Hub] Notifying " << playersAssigned.size() << " players of assignment to room " 
              << room.id() << " (host=" << room.hostAddress().toString() << ":" << room.hostPort() 
              << ")" << std::endl;

    for (const auto& player : playersAssigned) {
        sf::Packet packet;
        packet << static_cast<sf::Uint8>(HubMessageType::RoomAssignment);
        packet << static_cast<sf::Int32>(room.id());
        packet << room.hostAddress().toString();
        packet << static_cast<sf::Uint16>(room.hostPort());
        
        if (_socket.send(packet, player.address, player.port) != sf::Socket::Done) {
            std::cerr << "[Hub] Failed to send room assignment to " << player.name 
                      << " (id=" << player.id << ")" << std::endl;
        } else {
            std::cout << "[Hub] Sent room " << room.id() << " assignment to " << player.name 
                      << " (id=" << player.id << ")" << std::endl;
        }
    }
}

PlayerInfo* HubServer::findPlayer(int playerId)
{
    auto it = _players.find(playerId);
    if (it == _players.end()) {
        return nullptr;
    }
    return &it->second;
}

void HubServer::removePlayerInternal(int playerId)
{
    auto it = _players.find(playerId);
    if (it == _players.end()) {
        std::cout << "[Hub] Cannot remove player " << playerId << ": not found" << std::endl;
        return;
    }

    PlayerInfo info = it->second;
    std::cout << "[Hub] Removing player " << info.name << " (id=" << playerId 
              << ") from matchmaker" << std::endl;
    _matchmaker.remove(playerId);

    if (info.roomId != -1) {
        if (Room* room = _roomManager.findRoom(info.roomId)) {
            std::cout << "[Hub] Removing player " << info.name << " from room " 
                      << info.roomId << std::endl;
            room->removePlayer(playerId);
            
            if (room->isEmpty()) {
                std::cout << "[Hub] Room " << info.roomId << " is now empty, removing" << std::endl;
                _roomManager.removeRoom(room->id());
            } else if (room->state() == RoomState::InGame && room->players().size() < MIN_PLAYERS_PER_ROOM) {
                std::cout << "[Hub] Room " << info.roomId 
                          << " now has insufficient players, setting to Waiting" << std::endl;
                room->setState(RoomState::Waiting);
            }
        } else {
            std::cout << "[Hub] Could not find room " << info.roomId 
                      << " to remove player " << info.name << std::endl;
        }
    }

    std::cout << "[Hub] Removed player " << info.name << " from hub" << std::endl;
    _players.erase(it);
}

void HubServer::checkTimeouts()
{
    const auto now = std::chrono::steady_clock::now();
    std::vector<int> playersToDisconnect;

    {
        std::scoped_lock lock(_mutex);
        for (const auto& [playerId, player] : _players) {
            // Si le joueur n'a pas envoyé de heartbeat depuis plus de 5 secondes
            if (player.isConnected && 
                std::chrono::duration_cast<std::chrono::seconds>(now - player.lastHeartbeat).count() > 5) {
                std::cout << "[Hub] Player " << player.name << " (id=" << playerId 
                         << ") timed out" << std::endl;
                playersToDisconnect.push_back(playerId);
            }
        }

        // Déconnecter les joueurs inactifs
        for (int playerId : playersToDisconnect) {
            auto* player = findPlayer(playerId);
            if (player) {
                player->isConnected = false;
                std::cout << "[Hub] Marked player " << player->name << " (id=" << playerId 
                         << ") as disconnected due to timeout" << std::endl;
            }
        }
    }
}

} // namespace rtype::hub
