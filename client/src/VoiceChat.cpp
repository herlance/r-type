/*
 * VoiceChat.cpp
 * Minimal Opus-based voice chat prototype.
 * - Assumes capture sample-rate is 48000 Hz (no resampler implemented).
 * - Encodes 20 ms frames (960 samples at 48kHz mono).
 * - Sends encoded frames via provided callback.
 * - Decodes incoming frames and plays them using sf::Sound (simple playback).
 */

#include "../include/VoiceChat.hpp"
#ifdef HAVE_OPUS
#include <opus/opus.h>
#endif
#include <SFML/Audio.hpp>
#include <cstring>
#include <iostream>
#include <thread>
#include <mutex>
#include <map>
#include <unordered_map>
#include <chrono>
#include <cstdint>

struct VoiceChat::Impl {
    std::function<void(const std::vector<uint8_t>&)> sendPacket;
#ifdef HAVE_OPUS
    OpusEncoder* encoder = nullptr;
    OpusDecoder* decoder = nullptr;
#endif
    int opusFrameSize = 960; // 20ms @ 48kHz (used for Opus) or frame size for raw PCM when OPUS unavailable
    int sampleRate = 48000;
    int channels = 1;

    // Recorder that forwards captured samples to parent
    struct Recorder : public sf::SoundRecorder {
        Recorder(Impl* p) : parent(p) {}
        bool onStart() override { return true; }
        void onStop() override { }
        bool onProcessSamples(const sf::Int16* samples, std::size_t sampleCount) override {
            std::lock_guard<std::mutex> lock(parent->mutex);
            for (std::size_t i = 0; i < sampleCount; ++i) parent->captureBuffer.push_back(samples[i]);
            // When we have enough samples for a frame, encode and send
            while (parent->captureBuffer.size() >= static_cast<std::size_t>(parent->opusFrameSize)) {
                std::vector<int16_t> frame(parent->opusFrameSize);
                for (int i = 0; i < parent->opusFrameSize; ++i) frame[i] = parent->captureBuffer[i];
                // remove consumed samples
                parent->captureBuffer.erase(parent->captureBuffer.begin(), parent->captureBuffer.begin() + parent->opusFrameSize);

#ifdef HAVE_OPUS
                unsigned char out[4000];
                int outLen = opus_encode(parent->encoder, frame.data(), parent->opusFrameSize, out, sizeof(out));
                if (outLen < 0) {
                    std::cerr << "Opus encode error: " << opus_strerror(outLen) << std::endl;
                    continue;
                }
                std::vector<uint8_t> payload(out, out + outLen);
                parent->sendPacket(payload);
#else
                // raw PCM: copy int16 samples as bytes (little-endian)
                std::vector<uint8_t> payload(parent->opusFrameSize * sizeof(int16_t));
                std::memcpy(payload.data(), frame.data(), payload.size());
                parent->sendPacket(payload);
#endif
            }
            return true;
        }
        Impl* parent;
    } recorder{nullptr};

    // Playback: decoded samples are stored into sf::SoundBuffer and played with sf::Sound
    std::vector<sf::Sound> activeSounds;
    std::vector<sf::SoundBuffer> soundBuffers; // must own buffers so sounds reference valid data
    std::mutex mutex;
    std::vector<int16_t> captureBuffer;
    
    // Jitter buffer: per-sender ordered frames
    struct ReceivedFrame {
        uint32_t seq = 0;
        uint64_t timestamp_ms = 0; // server timestamp (informational)
        uint64_t arrival_ms = 0;   // client arrival time steady ms
        uint16_t sampleRate = 48000;
        uint16_t frameSamples = 960;
        std::vector<uint8_t> data;
    };

    // senderId -> map<seq, ReceivedFrame>
    std::unordered_map<uint32_t, std::map<uint32_t, ReceivedFrame>> recvBuffers;
    // expected next sequence per sender
    std::unordered_map<uint32_t, uint32_t> nextExpectedSeq;

    Impl(std::function<void(const std::vector<uint8_t>&)> send) : sendPacket(std::move(send)) {
#ifdef HAVE_OPUS
        int err;
        encoder = opus_encoder_create(sampleRate, channels, OPUS_APPLICATION_VOIP, &err);
        if (err != OPUS_OK) {
            std::cerr << "Failed to create Opus encoder: " << opus_strerror(err) << std::endl;
            encoder = nullptr;
        } else {
            opus_encoder_ctl(encoder, OPUS_SET_BITRATE(24000));
        }
        decoder = opus_decoder_create(sampleRate, channels, &err);
        if (err != OPUS_OK) {
            std::cerr << "Failed to create Opus decoder: " << opus_strerror(err) << std::endl;
            decoder = nullptr;
        }
#else
        // No Opus available: operate in raw PCM mode (frames of opusFrameSize samples)
#endif
        recorder.parent = this;
    }

    ~Impl() {
#ifdef HAVE_OPUS
        if (encoder) opus_encoder_destroy(encoder);
        if (decoder) opus_decoder_destroy(decoder);
#endif
    }

    // Decode payload and play (either Opus or raw PCM)
    void decodeAndPlay(const ReceivedFrame& f) {
        // If Opus enabled, decode using encoder/decoder; otherwise treat payload as raw PCM
        std::vector<int16_t> out(f.frameSamples * channels);
        if (f.data.empty()) return;
#ifdef HAVE_OPUS
        if (decoder) {
            int frameCount = opus_decode(decoder, f.data.data(), static_cast<int>(f.data.size()), out.data(), f.frameSamples, 0);
            if (frameCount < 0) {
                std::cerr << "Opus decode error: " << opus_strerror(frameCount) << std::endl;
                return;
            }

            sf::SoundBuffer buffer;
            if (!buffer.loadFromSamples(reinterpret_cast<const sf::Int16*>(out.data()), frameCount * channels, channels, f.sampleRate)) {
                std::cerr << "Failed to create sound buffer from decoded samples" << std::endl;
                return;
            }
#else
        // raw PCM: payload contains int16 samples
        int sampleCount = static_cast<int>(f.data.size() / sizeof(int16_t));
        if (sampleCount <= 0) return;
        std::vector<int16_t> pcm(sampleCount);
        std::memcpy(pcm.data(), f.data.data(), f.data.size());
        sf::SoundBuffer buffer;
        if (!buffer.loadFromSamples(reinterpret_cast<const sf::Int16*>(pcm.data()), sampleCount, channels, f.sampleRate)) {
            std::cerr << "Failed to create sound buffer from raw PCM" << std::endl;
            return;
        }
#endif

        std::lock_guard<std::mutex> lock(mutex);
        soundBuffers.emplace_back(std::move(buffer));
        activeSounds.emplace_back();
        sf::Sound& s = activeSounds.back();
        s.setBuffer(soundBuffers.back());
        s.setVolume(80.f);
        s.play();
    }
};

VoiceChat::VoiceChat(std::function<void(const std::vector<uint8_t>&)> sendPacket)
    : _p(std::make_unique<Impl>(std::move(sendPacket))) {}

VoiceChat::~VoiceChat() = default;

bool VoiceChat::startCapture()
{
    if (!sf::SoundRecorder::isAvailable()) {
        std::cerr << "No audio capture device available" << std::endl;
        return false;
    }
    // Start recorder at sampleRate (48000). If device doesn't support, SFML will attempt to use closest.
    _p->recorder.setChannelCount(_p->channels);
    if (!_p->recorder.start(_p->sampleRate)) {
        std::cerr << "Failed to start audio capture" << std::endl;
        return false;
    }
    return true;
}

void VoiceChat::stopCapture()
{
    _p->recorder.stop();
    std::lock_guard<std::mutex> lock(_p->mutex);
    _p->captureBuffer.clear();
}

void VoiceChat::receiveVoice(const std::vector<uint8_t>& payload)
{
    // New packet layout: [VoiceHeader (20 bytes)][payload]
    const size_t headerSize = sizeof(uint32_t) + sizeof(uint64_t) + sizeof(uint32_t) + sizeof(uint16_t) + sizeof(uint16_t);
    if (payload.size() <= headerSize) return;

    // parse little-endian fields
    const uint8_t* data = payload.data();
    auto read_u32_le = [&](const uint8_t* ptr) -> uint32_t {
        return static_cast<uint32_t>(ptr[0]) | (static_cast<uint32_t>(ptr[1]) << 8) | (static_cast<uint32_t>(ptr[2]) << 16) | (static_cast<uint32_t>(ptr[3]) << 24);
    };
    auto read_u64_le = [&](const uint8_t* ptr) -> uint64_t {
        uint64_t lo = read_u32_le(ptr);
        uint64_t hi = read_u32_le(ptr + 4);
        return lo | (hi << 32);
    };

    size_t off = 0;
    uint32_t seq = read_u32_le(data + off); off += 4;
    uint64_t ts = read_u64_le(data + off); off += 8;
    uint32_t senderId = read_u32_le(data + off); off += 4;
    uint16_t sampleRate = static_cast<uint16_t>(data[off] | (data[off+1] << 8)); off += 2;
    uint16_t frameSamples = static_cast<uint16_t>(data[off] | (data[off+1] << 8)); off += 2;

    std::vector<uint8_t> body(payload.begin() + off, payload.end());

    // Store in jitter buffer
    Impl::ReceivedFrame rf;
    rf.seq = seq;
    rf.timestamp_ms = ts;
    rf.arrival_ms = static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count());
    rf.sampleRate = sampleRate;
    rf.frameSamples = frameSamples;
    rf.data = std::move(body);

    std::lock_guard<std::mutex> lock(_p->mutex);
    auto &mapRef = _p->recvBuffers[ senderId ];
    mapRef[ seq ] = std::move(rf);
    if (_p->nextExpectedSeq.find(senderId) == _p->nextExpectedSeq.end()) {
        // initialize expected seq to first seen seq
        _p->nextExpectedSeq[senderId] = seq;
    }
}

void VoiceChat::update()
{
    std::lock_guard<std::mutex> lock(_p->mutex);
    // Remove finished sounds
    _p->activeSounds.erase(std::remove_if(_p->activeSounds.begin(), _p->activeSounds.end(), [](const sf::Sound& s){
        return s.getStatus() == sf::Sound::Stopped;
    }), _p->activeSounds.end());

    // Process jitter buffers per sender: deliver in-order frames when available
    const uint64_t now_ms = static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count());
    const uint64_t jitterTimeoutMs = 200; // if expected frame not arrived after this, skip to oldest available
    for (auto it = _p->recvBuffers.begin(); it != _p->recvBuffers.end(); ) {
        uint32_t senderId = it->first;
        auto &frameMap = it->second;
        uint32_t expected = _p->nextExpectedSeq[senderId];

    // Deliver while we have expected seq
        while (!frameMap.empty()) {
            auto fIt = frameMap.find(expected);
            if (fIt != frameMap.end()) {
                // play
                _p->decodeAndPlay(fIt->second);
                frameMap.erase(fIt);
                ++expected;
                _p->nextExpectedSeq[senderId] = expected;
                continue;
            }
            // If expected absent, if the oldest frame is too old, jump to it
            auto oldest = frameMap.begin();
            if (oldest != frameMap.end()) {
                uint64_t age = now_ms > oldest->second.arrival_ms ? now_ms - oldest->second.arrival_ms : 0;
                if (age >= jitterTimeoutMs) {
                    // skip to oldest
                    expected = oldest->first;
                    _p->nextExpectedSeq[senderId] = expected;
                    continue; // next loop will deliver oldest
                }
            }
            break; // wait for more packets
        }

        // If buffer emptied and no more expected, erase maps to free memory
        if (frameMap.empty()) {
            it = _p->recvBuffers.erase(it);
            _p->nextExpectedSeq.erase(senderId);
        } else {
            ++it;
        }
    }
}
