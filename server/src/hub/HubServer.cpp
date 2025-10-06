#include "../../include/hub/HubServer.hpp"

#include <algorithm>
#include <atomic>
#include <iostream>
#include <random>
#include <thread>

namespace rtype::hub {

namespace {
// Generates simple incremental identifiers for new rooms.
std::string generateRoomId()
{
    static std::atomic_uint counter {1}; // `std::atomic_uint` guarantees thread-safe increment across threads.
    return "ROOM-" + std::to_string(counter.fetch_add(1));
}
} // namespace

HubServer::HubServer(std::uint16_t port)
    : _port(port)
{
    // All heavy initialisation is deferred until start().
}

HubServer::~HubServer()
{
    stop();
}

void HubServer::start()
{
    if (_running) {
        return;
    }
    _running = true;
    std::cout << "[Hub] Starting hub server on port " << _port << std::endl;

    // Launch a worker thread to run periodic maintenance tasks.
    _worker = std::thread(&HubServer::runLoop, this);
}

void HubServer::stop()
{
    if (!_running) {
        return;
    }
    _running = false;
    if (_worker.joinable()) {
        // Ensure the background thread terminates before returning.
        _worker.join();
    }
    std::cout << "[Hub] Hub server stopped" << std::endl;
}

std::vector<RoomInfo> HubServer::listRooms() const
{
    // Copy the current room registry under lock to avoid data races.
    std::scoped_lock lock(_stateMutex);
    std::vector<RoomInfo> rooms;
    rooms.reserve(_rooms.size());
    for (const auto& [_, room] : _rooms) {
        rooms.push_back(room);
    }
    return rooms;
}

std::optional<RoomInfo> HubServer::findRoom(const std::string& roomId) const
{
    // Look up a single room; returns std::nullopt if not found.
    std::scoped_lock lock(_stateMutex);
    auto it = _rooms.find(roomId);
    if (it == _rooms.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::string HubServer::createRoom(std::string host, std::uint16_t port, std::size_t maxPlayers)
{
    // Register a new room entry so that clients can be redirected to it.
    std::scoped_lock lock(_stateMutex);
    RoomInfo room;
    room.roomId = generateRoomId();
    room.host = std::move(host);
    room.port = port;
    room.maxPlayers = maxPlayers;
    room.status = RoomStatus::Waiting;

    _rooms.emplace(room.roomId, room);
    std::cout << "[Hub] Room created: " << room.roomId << " (" << room.host << ":" << room.port << ")" << std::endl;
    return room.roomId;
}

bool HubServer::assignPlayerToRoom(const std::string& playerId, const std::string& roomId)
{
    // Attach a player session to a room if capacity allows.
    std::scoped_lock lock(_stateMutex);
    auto roomIt = _rooms.find(roomId);
    if (roomIt == _rooms.end()) {
        return false;
    }
    auto& room = roomIt->second;
    if (room.playerIds.size() >= room.maxPlayers) {
        return false;
    }

    if (std::find(room.playerIds.begin(), room.playerIds.end(), playerId) == room.playerIds.end()) {
        room.playerIds.push_back(playerId);
    }

    if (auto playerIt = _players.find(playerId); playerIt != _players.end()) {
        playerIt->second.assignedRoomId = roomId;
    }

    return true;
}

void HubServer::unregisterRoom(const std::string& roomId)
{
    // Remove room metadata and detach any players that referenced it.
    std::scoped_lock lock(_stateMutex);
    _rooms.erase(roomId);
    for (auto& [_, player] : _players) {
        if (player.assignedRoomId == roomId) {
            player.assignedRoomId.clear();
        }
    }
    std::cout << "[Hub] Room unregistered: " << roomId << std::endl;
}

void HubServer::upsertPlayer(PlayerSession session)
{
    // Insert or refresh a player session, updating their last activity time.
    std::scoped_lock lock(_stateMutex);
    session.lastSeen = std::chrono::steady_clock::now();
    _players[session.playerId] = std::move(session);
}

void HubServer::removePlayer(const std::string& playerId)
{
    // Completely remove a player session and update any room roster that includes them.
    std::scoped_lock lock(_stateMutex);
    if (auto it = _players.find(playerId); it != _players.end()) {
        if (!it->second.assignedRoomId.empty()) {
            if (auto roomIt = _rooms.find(it->second.assignedRoomId); roomIt != _rooms.end()) {
                auto& ids = roomIt->second.playerIds;
                ids.erase(std::remove(ids.begin(), ids.end(), playerId), ids.end());
            }
        }
        _players.erase(it);
    }
}

void HubServer::runLoop()
{
    while (_running) {
        // TODO: extend with matchmaking, heartbeat checks, etc.
        logStateSnapshot();
        std::this_thread::sleep_for(std::chrono::seconds(5));
    }
}

void HubServer::logStateSnapshot() const
{
    // Currently logs aggregate counts for observability.
    std::scoped_lock lock(_stateMutex);
    std::cout << "[Hub] Rooms: " << _rooms.size() << ", Players: " << _players.size() << std::endl;
}

} // namespace rtype::hub
