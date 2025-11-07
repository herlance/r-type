/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** HubServer.hpp
*/

#include "HubTypes.hpp"
#include "Matchmaker.hpp"
#include "RoomManager.hpp"

#include <SFML/Network/Packet.hpp>
#include <SFML/Network/UdpSocket.hpp>

#include <atomic>
#include <cstdint>
#include <mutex>
#include <thread>
#include <unordered_map>
#include <vector>


namespace rtype::network { class Server; }
namespace rtype::hub {

/**
 * @brief Service hub centralisé pour la connexion et le matchmaking.
 */
class HubServer {
public:
    explicit HubServer(unsigned short port);
    ~HubServer();
    void attachEngineServer(rtype::network::Server* server);

    void start();
    void stop();

    void setGamePort(unsigned short port) noexcept { _gamePort = port; }
    std::string listRoomsString() const;
    std::size_t playerCount() const;
    std::size_t roomCount() const;

private:
    void workerLoop();
    void processIncoming();
    void processPacket(sf::Packet& packet, const sf::IpAddress& address, unsigned short port);

    void handleHello(sf::Packet& packet, const sf::IpAddress& address, unsigned short port);
    void handleDisconnect(sf::Packet& packet, const sf::IpAddress& address, unsigned short port);

    void dispatchMatchmaking();
    void notifyQueuePosition(int playerId, std::size_t position);
    void notifyRoomAssignment(const Room& room, const std::vector<PlayerInfo>& playersAssigned);
    void checkTimeouts();

    PlayerInfo* findPlayer(int playerId);
    void removePlayerInternal(int playerId);

    unsigned short _port;
    unsigned short _gamePort {4242};
    sf::UdpSocket _socket;
    std::atomic<bool> _running {false};
    std::thread _worker;

    mutable std::mutex _mutex;
    std::unordered_map<int, PlayerInfo> _players;
    RoomManager _roomManager;
    Matchmaker _matchmaker;
    int _nextPlayerId {1};
};

}