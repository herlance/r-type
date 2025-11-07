/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** MonitoringService.hpp
*/


#include <atomic>
#include <mutex>
#include <cstdint>
#include <string>

class MonitoringService {
public:
    MonitoringService();
    void tick(); // called periodically
    void onPacketSent();
    void onPacketReceived();
    void onPlayerConnect();
    void onPlayerDisconnect();
    // getters
    uint32_t getActiveRooms();
    uint32_t getConnectedPlayers();
    double getPacketLossRate();

    void snapshotToString(std::string &out); // human readable
private:
    std::mutex _mtx;
    uint64_t _packetsSent{0};
    uint64_t _packetsRecv{0};
    uint64_t _packetsLost{0};
    uint32_t _players{0};
    uint32_t _rooms{0};
};