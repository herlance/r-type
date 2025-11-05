/*
 * VoiceChat.hpp
 * Client-side voice chat (Opus encode/decode prototype)
 */
#pragma once

#include <functional>
#include <vector>
#include <cstdint>
#include <memory>
#include <SFML/Audio.hpp>

class VoiceChat {
public:
    // sendPacket receives a vector<uint8_t> containing the raw encoded frame (no type byte)
    explicit VoiceChat(std::function<void(const std::vector<uint8_t>&)> sendPacket);
    ~VoiceChat();

    // Start/stop capturing local microphone (PTT)
    bool startCapture();
    void stopCapture();

    // Called by network layer when a VOICE packet (payload only) is received
    void receiveVoice(const std::vector<uint8_t>& payload);

    // Called each frame to cleanup finished sounds
    void update();

private:
    struct Impl;
    std::unique_ptr<Impl> _p;
};
