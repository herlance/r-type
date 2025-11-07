/*
** EPITECH PROJECT, 2025
** GCPP-500-COT-5-1-rtype-4
** File description:
** Room.cpp
*/


#include "../include/network/Room.hpp"

namespace rtype::network {

void Room::addPlayer(const PlayerInfo& player) {
    players[player.playerId] = player;
    
    // Notifier tous les joueurs qu'un nouveau joueur a rejoint
    sf::Packet packet;
    packet << static_cast<uint8_t>(MessageType::GAME_UPDATE);
    packet << player.playerId;
    broadcast(packet);
    
    checkGameStart();
}

void Room::removePlayer(uint32_t playerId) {
    players.erase(playerId);
    
    // Notifier tous les joueurs qu'un joueur est parti
    sf::Packet packet;
    packet << static_cast<uint8_t>(MessageType::GAME_UPDATE);
    packet << playerId;
    broadcast(packet);
    
    // Si la partie est en cours et qu'il ne reste plus assez de joueurs
    if (state == RoomState::IN_GAME && players.size() < 2) {
        state = RoomState::ENDED;
    }
}

void Room::update() {
    if (state == RoomState::IN_GAME) {
        handleGameLogic();
    }
}
void Room::broadcast(sf::Packet& packet) {
    for (const auto &kv : players) {
        const PlayerInfo &p = kv.second;
        socket.send(packet, p.address, p.port);
    }
}

void Room::checkGameStart() {
    if (state == RoomState::WAITING && players.size() >= 2) {
        state = RoomState::IN_GAME;
        
        // Envoyer le signal de début de partie à tous les joueurs
        sf::Packet packet;
        packet << static_cast<uint8_t>(MessageType::GAME_START);
        broadcast(packet);
    }
}

void Room::handleGameLogic() {
    // Logique de jeu basique à implémenter selon les besoins
    // Par exemple : mise à jour des positions, collision, etc.
}

} // namespace rtype::network