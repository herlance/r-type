/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** ReconnectManager.hpp
*/

#include <unordered_map>
#include <mutex>
#include "../../../server/include/GameState.hpp"

struct SavedPlayerState {
    uint32_t roomId;
    float x;
    float y;
    bool active;
};

class ReconnectManager {
public:
    void saveState(const Player& p, uint32_t roomId);
    bool restorePlayer(uint32_t playerId, SavedPlayerState& out);

private:
    std::mutex _mtx;
    std::unordered_map<uint32_t, SavedPlayerState> _states;
};
