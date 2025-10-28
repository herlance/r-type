/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** AudioManager.hpp
*/

#ifndef AUDIOMANAGER_HPP
    #define AUDIOMANAGER_HPP
    #pragma once
    #include <SFML/Audio.hpp>
    #include <string>
    #include <unordered_map>
    #include <vector>
    #include <memory>

class AudioManager {
public:
    AudioManager();
    ~AudioManager();

    bool loadSoundBuffer(const std::string& id, const std::string& filepath);
    bool loadMusic(const std::string& id, const std::string& filepath);

    void playSound(const std::string& id, float volumePercent = 100.f);
    void playMusic(const std::string& id, bool loop = true, float volumePercent = 100.f);
    void stopMusic(const std::string& id);

    void stopAllSounds();
    void stopAllMusic();
    void setMasterVolume(float volumePercent);
    void setMute(bool mute);

    void update(); // nettoyage des sons terminés

private:
    std::unordered_map<std::string, std::shared_ptr<sf::SoundBuffer>> soundBuffers;
    std::vector<sf::Sound> activeSounds;
    std::unordered_map<std::string, std::unique_ptr<sf::Music>> musics;

    float masterVolume;
    bool muted;
};

#endif
