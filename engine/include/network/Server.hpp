/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Server.hpp
*/

#include <atomic>
#include <functional>
#include <cstdint>
#include <netinet/in.h> // sockaddr_in, socklen_t
#include <sys/types.h>

// Include the message definitions so HelloMsg/InputMsg/SnapshotMsg are complete
#include "NetMessage.hpp"
#include "serialisation.hpp"

namespace rtype::network {

// If the message structs are declared in the global namespace in your project headers,
// alias them into this namespace to avoid mismatches.
using ::HelloMsg;
using ::InputMsg;
using ::SnapshotMsg;

class Server {
public:
    explicit Server(int po);
    ~Server();

    void run();
    void stop();

    // Send helpers used by Server.cpp
    void sendWelcome(sockaddr_in& client_addr, socklen_t addr_len, int clientId);
    void sendReconnectAck(sockaddr_in& client_addr, socklen_t addr_len, uint32_t playerId, uint32_t roomId);
    void sendReconnectFailed(sockaddr_in& client_addr, socklen_t addr_len);
    void sendSnapshot(sockaddr_in& client_addr, socklen_t addr_len, const SnapshotMsg& snapshot);

    // Callback setters
    void setOnClientHello(std::function<void(const sockaddr_in&, socklen_t, const HelloMsg&)> cb) { _onClientHello = std::move(cb); }
    void setOnClientDisconnect(std::function<void(const sockaddr_in&, socklen_t)> cb) { _onClientDisconnect = std::move(cb); }
    void setOnClientInput(std::function<void(const sockaddr_in&, socklen_t, const InputMsg&)> cb) { _onClientInput = std::move(cb); }

    // Callback for reconnection: should return true if reconnection accepted
    void setOnClientReconnect(std::function<bool(const sockaddr_in&, socklen_t, uint32_t)> cb) { _onClientReconnect = std::move(cb); }

private:
    int port{0};
    int sock{-1};
    std::atomic_bool _running{false};

    std::function<void(const sockaddr_in&, socklen_t, const HelloMsg&)> _onClientHello;
    std::function<void(const sockaddr_in&, socklen_t)> _onClientDisconnect;
    std::function<void(const sockaddr_in&, socklen_t, const InputMsg&)> _onClientInput;
    std::function<bool(const sockaddr_in&, socklen_t, uint32_t)> _onClientReconnect;
};

} // namespace rtype::network
// ...existing code...