/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** AudioManager.cpp
*/

#include "../include/AudioManager.hpp"
#include <iostream>

AudioManager::AudioManager() : muted(false)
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
    m->setLoop(true);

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
    sf::Sound s;
    s.setBuffer(*it->second);
    float vol = muted ? 0.f : volumePercent;
    s.setVolume(vol);
    s.play();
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
    m->setLoop(loop);
    float vol = muted ? 0.f : volumePercent;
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

void AudioManager::setMute(bool mute) 
{
    muted = mute;

    for (auto &p : musics) {
        if (p.second->getStatus() == sf::Music::Playing) {
            p.second->setVolume(mute ? 0.f : p.second->getVolume());
        }
    }
}

void AudioManager::update() 
{
    activeSounds.erase(std::remove_if(activeSounds.begin(), activeSounds.end(), [](const sf::Sound &s){
        return s.getStatus() == sf::Sound::Stopped;
    }), activeSounds.end());
}