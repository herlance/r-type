#pragma once

#include <atomic>
#include <cstdint>
#include <chrono>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

namespace rtype::hub {

enum class RoomStatus {
    Waiting,
    Running,
    Closing
};

// Holds session metadata for a connected player while they are authenticated on the hub.
struct PlayerSession {
    std::string playerId;
    std::string displayName;
    std::string assignedRoomId;
    std::chrono::steady_clock::time_point lastSeen;
};

// Aggregate describing a game room managed by the hub.
struct RoomInfo {
    std::string roomId;
    std::string host;
    std::uint16_t port;
    std::size_t maxPlayers;
    std::vector<std::string> playerIds;
    RoomStatus status {RoomStatus::Waiting};
};

// HubServer orchestrates matchmaking and room lifecycle without running game logic itself.
class HubServer {
public:
    explicit HubServer(std::uint16_t port); // `explicit` avoids implicit conversions from raw port numbers.
    ~HubServer();

    // Starts the background loop announcing hub activity.
    void start();
    // Stops the hub loop and joins the worker thread.
    void stop();

    // Returns a snapshot of all registered rooms.
    std::vector<RoomInfo> listRooms() const; // [[nodiscard]] warns if the caller ignores the returned data.
    // Retrieves detailed info about a specific room, if any.
    std::optional<RoomInfo> findRoom(const std::string& roomId) const; // std::optional conveys "value may be absent" semantics without sentinel values.

    // Registers a new room that clients may later join.
    std::string createRoom(std::string host, std::uint16_t port, std::size_t maxPlayers);
    // Adds a player to an existing room if capacity allows.
    bool assignPlayerToRoom(const std::string& playerId, const std::string& roomId);
    // Removes room metadata once the room shuts down.
    void unregisterRoom(const std::string& roomId);

    // Inserts or updates information about a connected player.
    void upsertPlayer(PlayerSession session);
    // Removes a player session and detaches it from any room assignment.
    void removePlayer(const std::string& playerId);

private:
    // Runs periodic background tasks (currently just logging state).
    void runLoop();
    // Emits a human-readable snapshot of hub metrics.
    void logStateSnapshot() const;

    std::uint16_t _port;
    std::atomic<bool> _running {false}; // std::atomic makes concurrent flag checks/updates race-free.
    std::thread _worker;
    mutable std::mutex _stateMutex; // `mutable` so const methods can still lock/unlock this mutex.
    std::unordered_map<std::string, RoomInfo> _rooms;
    std::unordered_map<std::string, PlayerSession> _players;
};

} // namespace rtype::hub
