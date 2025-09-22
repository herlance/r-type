/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** AudioManager.cpp
*/

#ifndef AUDIOMANAGER_CPP
    #define AUDIOMANAGER_CPP
    #include <iostream>
    #include "../include/AudioManager.hpp"
    #include <iostream>
    #include <algorithm>

AudioManager::AudioManager() : masterVolume(100.f), muted(false) {}
AudioManager::~AudioManager() { stopAllSounds(); stopAllMusic(); }

bool AudioManager::loadSoundBuffer(const std::string& id, const std::string& filepath)
{
    auto buffer = std::make_shared<sf::SoundBuffer>();
    if (!buffer->loadFromFile(filepath)) {
        std::cerr << "[AudioManager] Erreur: impossible de charger " << filepath << std::endl;
        return false;
    }
    soundBuffers[id] = buffer;
    return true;
}

bool AudioManager::loadMusic(const std::string& id, const std::string& filepath)
{
    auto music = std::make_unique<sf::Music>();
    if (!music->openFromFile(filepath)) {
        std::cerr << "[AudioManager] Erreur: impossible d’ouvrir " << filepath << std::endl;
        return false;
    }
    musics[id] = std::move(music);
    return true;
}

void AudioManager::playSound(const std::string& id, float volumePercent)
{
    auto it = soundBuffers.find(id);
    if (it == soundBuffers.end()) {
        std::cerr << "[AudioManager] Son introuvable: " << id << std::endl;
        return;
    }

    for (auto &s : activeSounds) {
        if (s.getStatus() == sf::Sound::Stopped) {
            s.setBuffer(*it->second);
            s.setVolume(muted ? 0.f : masterVolume * (volumePercent / 100.f));
            s.play();
            return;
        }
    }

    activeSounds.emplace_back();
    sf::Sound& sound = activeSounds.back();
    sound.setBuffer(*it->second);
    sound.setVolume(muted ? 0.f : masterVolume * (volumePercent / 100.f));
    sound.play();
}

void AudioManager::playMusic(const std::string& id, bool loop, float volumePercent)
{
    auto it = musics.find(id);
    if (it == musics.end()) {
        std::cerr << "[AudioManager] Musique introuvable: " << id << std::endl;
        return;
    }

    sf::Music* m = it->second.get();
    m->setLoop(loop);
    m->setVolume(muted ? 0.f : masterVolume * (volumePercent / 100.f));
    m->play();
}

void AudioManager::stopMusic(const std::string& id)
{
    auto it = musics.find(id);
    if (it != musics.end())
        it->second->stop();
}

void AudioManager::stopAllMusic()
{
    for (auto& kv : musics)
        kv.second->stop();
}

void AudioManager::stopAllSounds()
{
    for (auto& s : activeSounds)
        s.stop();
    activeSounds.clear();
}

void AudioManager::setMasterVolume(float volumePercent)
{
    masterVolume = volumePercent;
    for (auto &s : activeSounds)
        s.setVolume(muted ? 0.f : masterVolume);
    for (auto &kv : musics)
        kv.second->setVolume(muted ? 0.f : masterVolume);
}

void AudioManager::setMute(bool mute)
{
    muted = mute;
    float vol = muted ? 0.f : masterVolume;
    for (auto &s : activeSounds)
        s.setVolume(vol);
    for (auto &kv : musics)
        kv.second->setVolume(vol);
}

void AudioManager::update()
{
    activeSounds.erase(
        std::remove_if(activeSounds.begin(), activeSounds.end(),
            [](const sf::Sound& s){ return s.getStatus() == sf::Sound::Stopped; }),
        activeSounds.end()
    );
}
#endif


