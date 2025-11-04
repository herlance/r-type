/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** SnapshotParser.cpp
*/

#include "../include/SnapshotParser.hpp"
#include "../../engine/include/network/serialisation.hpp"

SnapshotParser::SnapshotParser(const uint8_t* data, size_t size)
    : buffer(data), buffer_size(size), offset(0)
{
}

GameSnapshot SnapshotParser::parse()
{
    GameSnapshot out{};

    std::vector<uint8_t> buf(buffer, buffer + buffer_size);
    SnapshotMsg msg = Serializer::deserializeSnapshot(buf);

    out.tick = 0;
    out.timestamp = 0;
    out.scroll_position = 0.f;
    out.current_wave = 0;
    out.gameState = msg.gameState;

    for (const auto& e : msg.entities) {
        switch (e.type) {
            case 0: { // player
                PlayerSnapshot p{};
                p.id = static_cast<uint32_t>(e.id);
                p.x = e.x;
                p.y = e.y;
                p.health = static_cast<float>(e.health);
                const int clientId = static_cast<int>(p.id);
                if (auto itScore = msg.playerScores.find(clientId); itScore != msg.playerScores.end()) {
                    p.score = static_cast<uint32_t>(itScore->second);
                } else {
                    p.score = 0;
                }
                if (auto itLives = msg.playerLives.find(clientId); itLives != msg.playerLives.end()) {
                    p.lives = itLives->second;
                } else {
                    p.lives = 0;
                }
                if (auto itName = msg.playerNames.find(clientId); itName != msg.playerNames.end()) {
                    p.name = itName->second;
                } else {
                    p.name = "Player " + std::to_string(clientId + 1);
                }
                out.players.push_back(p);
            } break;
            case 1: { // enemy
                EnemySnapshot en{};
                en.id = static_cast<uint32_t>(e.id);
                en.type = static_cast<uint8_t>(e.spriteId);
                en.x = e.x;
                en.y = e.y;
                en.health = static_cast<float>(e.health);
                out.enemies.push_back(en);
            } break;
            case 2: { // projectile
                ProjectileSnapshot pr{};
                pr.id = static_cast<uint32_t>(e.id);
                pr.x = e.x;
                pr.y = e.y;
                pr.vx = 0.f;
                pr.vy = 0.f;
                pr.owner_id = 0;
                pr.spriteId = static_cast<uint8_t>(e.spriteId);  // Copier le spriteId
                out.projectiles.push_back(pr);
            } break;
            case 3: { // powerup
                PowerUpSnapshot pu{};
                pu.id = static_cast<uint32_t>(e.id);
                pu.type = static_cast<uint8_t>(e.spriteId);
                pu.x = e.x;
                pu.y = e.y;
                out.powerups.push_back(pu);
            } break;
            default: {
                EnemySnapshot en{};
                en.id = static_cast<uint32_t>(e.id);
                en.type = static_cast<uint8_t>(e.spriteId);
                en.x = e.x;
                en.y = e.y;
                en.health = static_cast<float>(e.health);
                out.enemies.push_back(en);
            } break;
        }
    }

    // Extraire les scores, vies et noms des joueurs
    out.playerScores = msg.playerScores;
    out.playerLives = msg.playerLives;
    out.playerNames = msg.playerNames;

    return out;
}

void onReceiveSnapshot(const uint8_t* data, size_t size)
{
    SnapshotParser parser(data, size);
    (void)parser.parse();
}
