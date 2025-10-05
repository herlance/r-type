#pragma once
#include <thread>
#include <mutex>
#include <vector>
#include "udpsocket.hpp"
#include "clientmanager.hpp"
#include "serialisation.hpp"

class NetworkManager {
public:
    NetworkManager();
    ~NetworkManager();

    bool start(uint16_t port);
    void stop();
    void sendToAll(const std::vector<uint8_t>& data);

private:
    void recvLoop();

    UdpSocket _socket;
    ClientManager _clients;
    std::thread _recvThread;
    std::mutex _mtx;
    bool _running {false};
};
