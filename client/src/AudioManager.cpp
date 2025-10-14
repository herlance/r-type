/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** AudioManager.cpp
*/

#include "../include/AudioManager.hpp"
#include <iostream>

AudioManager::AudioManager() : masterVolume(100.0f), muted(false) 
{}

AudioManager::~AudioManager() = default;

bool AudioManager::loadSoundBuffer(const std::string& id, const std::string& filepath) 
{
    auto buf = std::make_shared<sf::SoundBuffer>();
    if (!buf->loadFromFile(filepath)) {
        std::cerr << "[AudioManager] Failed to load sound buffer: " << filepath << std::endl;
        return false;
    }
    soundBuffers[id] = buf;
    return true;
}

bool AudioManager::loadMusic(const std::string& id, const std::string& filepath) 
{
    auto m = std::make_unique<sf::Music>();
    if (!m->openFromFile(filepath)) {
        std::cerr << "[AudioManager] Failed to open music file: " << filepath << std::endl;
        return false;
    }
    // Note: SFML 3 changed some music APIs; keep loop/volume at play time
    m->setVolume(masterVolume);
    musics[id] = std::move(m);
    return true;
}

void AudioManager::playSound(const std::string& id, float volumePercent) 
{
    auto it = soundBuffers.find(id);
    if (it == soundBuffers.end()) {
        std::cerr << "[AudioManager] playSound: buffer not found: " << id << std::endl;
        return;
    }
    // sf::Sound has no default constructor in some SFML builds; construct with buffer
    sf::Sound s(*it->second);
    float vol = muted ? 0.f : (volumePercent * masterVolume / 100.f);
    s.setVolume(vol);
    s.play();
    // store a copy
    activeSounds.push_back(std::move(s));
}

void AudioManager::playMusic(const std::string& id, bool loop, float volumePercent)
{
    auto it = musics.find(id);
    if (it == musics.end()) {
        std::cerr << "[AudioManager] playMusic: music not found: " << id << std::endl;
        return;
    }
    auto &m = it->second;
    // set looping if available via play/setLoop in this SFML version
    try {
        m->setLoop(loop);
    } catch (...) {
        // ignore if not present
    }
    float vol = muted ? 0.f : (volumePercent * masterVolume / 100.f);
    m->setVolume(vol);
    m->play();
}

void AudioManager::stopMusic(const std::string& id) 
{
    auto it = musics.find(id);
    if (it != musics.end()) it->second->stop();
}

void AudioManager::stopAllSounds() 
{
    for (auto &s : activeSounds) s.stop();
    activeSounds.clear();
}

void AudioManager::stopAllMusic() 
{
    for (auto &p : musics) p.second->stop();
}

void AudioManager::setMasterVolume(float volumePercent)
{
    masterVolume = volumePercent;
    for (auto &p : musics) {
        p.second->setVolume(masterVolume);
    }
}

void AudioManager::setMute(bool mute) 
{
    muted = mute;
    for (auto &p : musics) {
        p.second->setVolume(mute ? 0.f : masterVolume);
    }
}

void AudioManager::update() 
{
    // Cleanup finished sounds
    activeSounds.erase(std::remove_if(activeSounds.begin(), activeSounds.end(), [](const sf::Sound &s){
        return s.getStatus() == sf::Sound::Status::Stopped;
    }), activeSounds.end());
}