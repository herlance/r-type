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

/**
 * @enum RoomStatus
 * @brief Lifecycle state for a room managed by the hub.
 */
enum class RoomStatus {
    Waiting,  ///< Room is open and awaiting players.
    Running,  ///< Associated game instance is currently in progress.
    Closing   ///< Room is shutting down and will be unregistered shortly.
};

/**
 * @struct PlayerSession
 * @brief Session metadata describing an authenticated player on the hub.
 *
 * Tracks player identity, display name, assigned room and heartbeat timestamp
 * so the hub can monitor activity and perform matchmaking responsibilities.
 */
struct PlayerSession {
    std::string playerId;                                ///< Unique identifier issued to the player.
    std::string displayName;                             ///< User-facing display name.
    std::string assignedRoomId;                          ///< Room currently joined (empty if none).
    std::chrono::steady_clock::time_point lastSeen;      ///< Timestamp of last heartbeat or activity.
};

/**
 * @struct RoomInfo
 * @brief Aggregate describing a game room under hub supervision.
 *
 * Stores host endpoint, capacity, joined player list and status so
 * the hub can advertise rooms to clients and coordinate lifecycle events.
 */
struct RoomInfo {
    std::string roomId;                      ///< Unique identifier for the room.
    std::string host;                        ///< Host IP or hostname of the game server.
    std::uint16_t port;                      ///< Port on which the game server listens.
    std::size_t maxPlayers;                  ///< Maximum number of players allowed to join.
    std::vector<std::string> playerIds;      ///< Identifiers of players currently assigned.
    RoomStatus status {RoomStatus::Waiting}; ///< Current lifecycle status of the room.
};

/**
 * @class HubServer
 * @brief Central hub service orchestrating matchmaking and room lifecycle.
 *
 * Maintains player sessions, advertises available rooms, assigns players to
 * rooms, and runs a background worker that periodically logs the state of the
 * hub. It does not host gameplay; it coordinates metadata for authoritative
 * game servers.
 */
class HubServer {
public:
    /**
     * @brief Construct a HubServer listening on the specified port.
     *
     * @param port Port used to expose hub services or monitoring endpoints.
     */
    explicit HubServer(std::uint16_t port);
    ~HubServer();

    /**
     * @brief Start the hub background worker thread.
     *
     * Launches the periodic loop responsible for logging hub state and future
     * housekeeping tasks.
     */
    void start();

    /**
     * @brief Stop the hub worker thread and wait for termination.
     */
    void stop();

    /**
     * @brief Obtain a copy of all currently registered rooms.
     *
     * @return std::vector<RoomInfo> Collection describing each room snapshot.
     */
    std::vector<RoomInfo> listRooms() const;

    /**
     * @brief Retrieve detailed information about a specific room.
     *
     * @param roomId Identifier of the room to look up.
     * @return std::optional<RoomInfo> Populated when the room is tracked, empty otherwise.
     */
    std::optional<RoomInfo> findRoom(const std::string& roomId) const;

    /**
     * @brief Register a new room that clients may later join.
     *
     * @param host Hostname or IP address of the game server running the room.
     * @param port Port on which the game server listens.
     * @param maxPlayers Maximum capacity for the room.
     * @return std::string Generated room identifier.
     */
    std::string createRoom(std::string host, std::uint16_t port, std::size_t maxPlayers);

    /**
     * @brief Assign a player to an existing room.
     *
     * @param playerId Identifier of the player to assign.
     * @param roomId Identifier of the target room.
     * @return true Assignment succeeded.
     * @return false Room does not exist or capacity reached.
     */
    bool assignPlayerToRoom(const std::string& playerId, const std::string& roomId);

    /**
     * @brief Remove a room's metadata from the hub registry.
     *
     * @param roomId Identifier of the room to unregister.
     */
    void unregisterRoom(const std::string& roomId);

    /**
     * @brief Insert or update a player session in the hub registry.
     *
     * @param session Player session data containing identifiers and metadata.
     */
    void upsertPlayer(PlayerSession session);

    /**
     * @brief Remove a player session and detach it from any room assignment.
     *
     * @param playerId Identifier of the player to remove.
     */
    void removePlayer(const std::string& playerId);

private:
    /**
     * @brief Background task executed by the worker thread.
     *
     * Handles periodic maintenance such as logging hub state.
     */
    void runLoop();

    /**
     * @brief Emit a human-readable snapshot of current hub metrics.
     */
    void logStateSnapshot() const;

    std::uint16_t _port;                                       ///< Port used by the hub service.
    std::atomic<bool> _running {false};                         ///< Flag controlling worker lifecycle.
    std::thread _worker;                                        ///< Background worker thread.
    mutable std::mutex _stateMutex;                             ///< Protects access to shared state.
    std::unordered_map<std::string, RoomInfo> _rooms;           ///< Registry of active rooms.
    std::unordered_map<std::string, PlayerSession> _players;    ///< Registry of active player sessions.
};

} // namespace rtype::hub
