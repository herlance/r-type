#include "../include/network/Matchmaker.hpp"

namespace rtype::network {

void Matchmaker::addToQueue(const PlayerInfo& player) {
    std::lock_guard<std::mutex> lock(mutex_);
    playerQueue_.push(player);
    tryCreateMatch();
}

void Matchmaker::removeFromQueue(uint32_t playerId) {
    std::lock_guard<std::mutex> lock(mutex_);
    // Créer une nouvelle queue temporaire sans le joueur à retirer
    std::queue<PlayerInfo> newQueue;
    while (!playerQueue_.empty()) {
        const auto& player = playerQueue_.front();
        if (player.playerId != playerId) {
            newQueue.push(player);
        }
        playerQueue_.pop();
    }
    playerQueue_ = std::move(newQueue);
}

void Matchmaker::update() {
    std::lock_guard<std::mutex> lock(mutex_);
    tryCreateMatch();
}

void Matchmaker::tryCreateMatch() {
    while (playerQueue_.size() >= 2) {
        // Trouver ou créer une room disponible
        auto room = roomManager_->findAvailableRoom();
        if (!room) continue;

        // Ajouter les joueurs à la room
        size_t playersToAdd = std::min(size_t(4), playerQueue_.size());
        for (size_t i = 0; i < playersToAdd; ++i) {
            const auto& player = playerQueue_.front();
            room->addPlayer(player);
            playerQueue_.pop();
        }
    }
}

} // namespace rtype::network