
/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** SnapshotParser.hpp
*/

#include "SnapshotParser.hpp"

SnapshotParser::SnapshotParser(const uint8_t* data, size_t size)
    : buffer(data), buffer_size(size), offset(0) {}

template<typename T>
T SnapshotParser::read() 
{
    if (offset + sizeof(T) > buffer_size) {
        throw std::runtime_error("Buffer overflow");
    }
    T value;
    std::memcpy(&value, buffer + offset, sizeof(T));
    offset += sizeof(T);
    return value;
}

template<typename T>
std::vector<T> SnapshotParser::readVector()
{
    uint32_t count = read<uint32_t>();
    std::vector<T> result;
    result.reserve(count);

    for (uint32_t i = 0; i < count; i++) {
        result.push_back(read<T>());
    }
    return result;
}

GameSnapshot SnapshotParser::parse() 
{
    GameSnapshot snapshot;

    snapshot.tick = read<uint32_t>();
    snapshot.timestamp = read<uint64_t>();
    snapshot.scroll_position = read<float>();
    snapshot.current_wave = read<uint32_t>();

    snapshot.players = readVector<PlayerSnapshot>();
    snapshot.enemies = readVector<EnemySnapshot>();
    snapshot.projectiles = readVector<ProjectileSnapshot>();
    snapshot.powerups = readVector<PowerUpSnapshot>();

    return snapshot;
}

void onReceiveSnapshot(const uint8_t* data, size_t size) 
{
    try {
        SnapshotParser parser(data, size);
        GameSnapshot snapshot = parser.parse();

        std::cout << "Tick: " << snapshot.tick << std::endl;
        std::cout << "Players: " << snapshot.players.size() << std::endl;

        for (const auto& player : snapshot.players) {
            std::cout << "  Player " << player.id
                      << " at (" << player.x << ", " << player.y << ")"
                      << " HP: " << player.health << std::endl;
        }

        for (const auto& enemy : snapshot.enemies) {
            std::cout << "  Enemy " << enemy.id
                      << " at (" << enemy.x << ", " << enemy.y << ")" << std::endl;
        }

    } catch (const std::exception& e) {
        std::cerr << "Error parsing snapshot: " << e.what() << std::endl;
    }
}

// Instanciation explicite des templates
template uint32_t SnapshotParser::read<uint32_t>();
template uint64_t SnapshotParser::read<uint64_t>();
template float SnapshotParser::read<float>();

template std::vector<PlayerSnapshot> SnapshotParser::readVector<PlayerSnapshot>();
template std::vector<EnemySnapshot> SnapshotParser::readVector<EnemySnapshot>();
template std::vector<ProjectileSnapshot> SnapshotParser::readVector<ProjectileSnapshot>();
template std::vector<PowerUpSnapshot> SnapshotParser::readVector<PowerUpSnapshot>();