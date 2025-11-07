#pragma once

#include "PlayerInfo.hpp"
#include "Matchmaker.hpp"
#include "RoomManager.hpp"
#include <unordered_map>
#include <thread>
#include <atomic>
#include <mutex>

namespace rtype::network { class Server; }

namespace rtype::hub {

class HubServer {
public:
    HubServer(unsigned short port);
    ~HubServer();

    void start();
    void stop();

private:
    unsigned short port_;
    sf::UdpSocket socket_;
    std::atomic<bool> running_;
    std::thread networkThread_;
    std::mutex playersMutex_;
    
    std::unordered_map<uint32_t, PlayerInfo> players_;
    std::shared_ptr<RoomManager> roomManager_;
    std::unique_ptr<Matchmaker> matchmaker_;
    
    uint32_t nextPlayerId_ = 1;

    void networkLoop();
    void handlePacket(const sf::Packet& packet, const sf::IpAddress& sender, unsigned short senderPort);
    void handleConnect(const sf::IpAddress& sender, unsigned short senderPort);
    void handleDisconnect(uint32_t playerId);
    void cleanupDisconnectedPlayers();
    
    uint32_t generatePlayerId();
    void sendToClient(const sf::Packet& packet, const sf::IpAddress& address, unsigned short port);
    void broadcastToRoom(uint32_t roomId, const sf::Packet& packet);
};

}