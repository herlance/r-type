#pragma once
#include <queue>
#include <cstdint>
#include <vector>
#include <netinet/in.h>
#include "udpsocket.hpp"

struct PendingPacket {
    uint16_t seqId;
    std::vector<uint8_t> data;
    sockaddr_in dest;
    uint64_t timestamp;
};

class ReliableChannel {
public:
    void sendReliable(UdpSocket& sock, const std::vector<uint8_t>& data, const sockaddr_in& dest);
    void handleAck(uint16_t seqId);
    void retransmitExpired(UdpSocket& sock);

private:
    std::queue<PendingPacket> _pending;
    uint16_t _nextSeq {0};
};
