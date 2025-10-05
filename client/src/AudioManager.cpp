/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** AudioManager.cpp
*/

#include "../include/AudioManager.hpp"
#include <iostream>

AudioManager::AudioManager() : masterVolume(100.0f), muted(false) {
    std::cout << "[AudioManager] Audio disabled (no SFML Audio)" << std::endl;
}

AudioManager::~AudioManager() = default;

bool AudioManager::loadSoundBuffer(const std::string& id, const std::string& filepath) {
    std::cout << "[AudioManager] loadSoundBuffer: " << id << " from " << filepath << " (disabled)" << std::endl;
    return true; // Fake success
}

bool AudioManager::loadMusic(const std::string& id, const std::string& filepath) {
    std::cout << "[AudioManager] loadMusic: " << id << " from " << filepath << " (disabled)" << std::endl;
    return true; // Fake success
}

void AudioManager::playSound(const std::string& id, float volumePercent) {
    std::cout << "[AudioManager] playSound: " << id << " at " << volumePercent << "% (disabled)" << std::endl;
}

void AudioManager::playMusic(const std::string& id, bool loop, float volumePercent) {
    std::cout << "[AudioManager] playMusic: " << id << " loop=" << loop << " at " << volumePercent << "% (disabled)" << std::endl;
}

void AudioManager::stopMusic(const std::string& id) {
    std::cout << "[AudioManager] stopMusic: " << id << " (disabled)" << std::endl;
}

void AudioManager::stopAllSounds() {
    std::cout << "[AudioManager] stopAllSounds (disabled)" << std::endl;
}

void AudioManager::stopAllMusic() {
    std::cout << "[AudioManager] stopAllMusic (disabled)" << std::endl;
}

void AudioManager::setMasterVolume(float volumePercent) {
    masterVolume = volumePercent;
    std::cout << "[AudioManager] setMasterVolume: " << volumePercent << "% (disabled)" << std::endl;
}

void AudioManager::setMute(bool mute) {
    muted = mute;
    std::cout << "[AudioManager] setMute: " << mute << " (disabled)" << std::endl;
}

void AudioManager::update() {
    // Nothing to update when audio is disabled
}