/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Server.hpp
*/

#pragma once

#include <atomic>
#include <functional>
#include <cstdint>
#include <vector>
#include <netinet/in.h> // sockaddr_in, socklen_t

// Include the message definitions so HelloMsg/InputMsg/SnapshotMsg are complete
#include "NetMessage.hpp"
#include "serialisation.hpp"

namespace rtype::network {

using ::HelloMsg;
using ::InputMsg;
using ::SnapshotMsg;

class Server {
public:
    explicit Server(int po);
    ~Server();

    void run();
    void stop();

    // Send helpers
    void sendWelcome(sockaddr_in& client_addr, socklen_t addr_len, int clientId);
    void sendReconnectAck(sockaddr_in& client_addr, socklen_t addr_len, uint32_t playerId, uint32_t roomId);
    void sendReconnectFailed(sockaddr_in& client_addr, socklen_t addr_len);
    void sendSnapshot(sockaddr_in& client_addr, socklen_t addr_len, const SnapshotMsg& snapshot);
    void sendRaw(const void* data, size_t size, const sockaddr_in& addr);

    // Callbacks setters
    void setOnClientHello(std::function<void(const sockaddr_in&, socklen_t, const HelloMsg&)> cb) { _onClientHello = std::move(cb); }
    void setOnClientDisconnect(std::function<void(const sockaddr_in&, socklen_t)> cb) { _onClientDisconnect = std::move(cb); }
    void setOnClientInput(std::function<void(const sockaddr_in&, socklen_t, const InputMsg&)> cb) { _onClientInput = std::move(cb); }
    void setOnClientChat(std::function<void(const sockaddr_in&, socklen_t, const std::vector<uint8_t>&)> cb) { _onClientChat = std::move(cb); }
    void setOnClientReconnect(std::function<bool(const sockaddr_in&, socklen_t, uint32_t)> cb) { _onClientReconnect = std::move(cb); }

private:
    int port{0};                  ///< Port sur lequel le serveur écoute
    int sock{-1};                 ///< Socket UDP
    std::atomic_bool _running{false}; ///< Indique si la boucle réseau est active

    // Callbacks pour les événements clients
    std::function<void(const sockaddr_in&, socklen_t, const HelloMsg&)> _onClientHello;       ///< Callback HELLO
    std::function<void(const sockaddr_in&, socklen_t)> _onClientDisconnect;  ///< Callback DISCONNECT
    std::function<void(const sockaddr_in&, socklen_t, const InputMsg&)> _onClientInput; ///< Callback INPUT
    std::function<void(const sockaddr_in&, socklen_t, const std::vector<uint8_t>&)> _onClientChat; ///< Callback CHAT
    std::function<bool(const sockaddr_in&, socklen_t, uint32_t)> _onClientReconnect;
};

} // namespace rtype::network