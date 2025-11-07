/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** MonitoringService.cpp
*/

#include "../../../engine/include/network/MonitoringService.hpp"
#include <sstream>

MonitoringService::MonitoringService() = default;
void MonitoringService::tick() {
    std::lock_guard<std::mutex> lg(_mtx);
    // compute rolling stats, reset window counters if needed
}

void MonitoringService::onPacketSent() {
    std::lock_guard<std::mutex> lg(_mtx);
    ++_packetsSent;
}

void MonitoringService::onPacketReceived() {
    std::lock_guard<std::mutex> lg(_mtx);
    ++_packetsRecv; 
}

void MonitoringService::onPlayerConnect() {
    std::lock_guard<std::mutex> lg(_mtx);
    ++_players;
}

void MonitoringService::onPlayerDisconnect(){
    std::lock_guard<std::mutex> lg(_mtx);
    if(_players) --_players;
}

uint32_t MonitoringService::getActiveRooms() {
    std::lock_guard<std::mutex> lg(_mtx);
    return _rooms;
}

uint32_t MonitoringService::getConnectedPlayers() {
    std::lock_guard<std::mutex> lg(_mtx);
    return _players;
}

double MonitoringService::getPacketLossRate() {
    std::lock_guard<std::mutex> lg(_mtx); 
    if (_packetsSent==0) return 0.0;
    return double(_packetsLost) / double(_packetsSent);
}
void MonitoringService::snapshotToString(std::string &out){
    std::ostringstream oss;
    oss << "players=" << getConnectedPlayers() << " rooms=" << getActiveRooms()
        << " sent=" << _packetsSent << " recv=" << _packetsRecv << " loss=" << getPacketLossRate();
    out = oss.str();
}