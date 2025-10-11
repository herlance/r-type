// Simple tool to send a binary snapshot to a client for testing
#include <iostream>
#include <vector>
#include <cstring>
#include <cstdint>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#include "../client/include/SnapshotStruct.hpp"

// Helper to append raw POD to buffer
template<typename T>
void appendRaw(std::vector<uint8_t>& buf, const T& val) {
    size_t old = buf.size();
    buf.resize(old + sizeof(T));
    std::memcpy(buf.data() + old, &val, sizeof(T));
}

template<typename T>
void appendVector(std::vector<uint8_t>& buf, const std::vector<T>& vec) {
    uint32_t count = static_cast<uint32_t>(vec.size());
    appendRaw(buf, count);
    for (const auto &v : vec) appendRaw(buf, v);
}

int main(int argc, char** argv) {
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <ip> <port>\n";
        return 1;
    }
    const char* ip = argv[1];
    int port = std::stoi(argv[2]);

    GameSnapshot snap{};
    snap.tick = 42;
    snap.timestamp = 123456789ULL;
    snap.scroll_position = 12.34f;
    snap.current_wave = 1;

    PlayerSnapshot p1{1, 100.f, 200.f, 75.f, 1234};
    PlayerSnapshot p2{2, 220.f, 210.f, 60.f, 4321};
    snap.players = {p1, p2};

    EnemySnapshot e1{11, 1, 900.f, 120.f, 30.f};
    snap.enemies = {e1};

    snap.projectiles = {};
    snap.powerups = {};

    // Serialize according to SnapshotParser expectations
    std::vector<uint8_t> buf;
    appendRaw(buf, snap.tick);
    appendRaw(buf, snap.timestamp);
    appendRaw(buf, snap.scroll_position);
    appendRaw(buf, snap.current_wave);
    appendVector(buf, snap.players);
    appendVector(buf, snap.enemies);
    appendVector(buf, snap.projectiles);
    appendVector(buf, snap.powerups);

    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) { perror("socket"); return 1; }
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(static_cast<uint16_t>(port));
    if (inet_pton(AF_INET, ip, &addr.sin_addr) != 1) { std::cerr << "Invalid ip\n"; return 1; }

    ssize_t sent = sendto(sock, buf.data(), buf.size(), 0, (sockaddr*)&addr, sizeof(addr));
    if (sent < 0) perror("sendto");
    else std::cout << "Sent snapshot (" << sent << " bytes) to " << ip << ":" << port << "\n";
    close(sock);
    return 0;
}
