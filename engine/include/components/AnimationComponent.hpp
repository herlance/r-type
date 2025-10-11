/*
** EPITECH PROJECT, 2025
** AnimationComponent.hpp
*/

#pragma once
#include "../engine/Component.hpp"
#include <map>
#include <string>

struct AnimationComponent : public Component {
    int frameWidth {0};
    int frameHeight {0};
    int frameCount {1};
    int currentFrame {0};
    float frameTime {0.1f};
    float elapsedTime {0.0f};
    bool loop {true};
    int row {0}; // ligne dans la spritesheet (direction)

    // Bonus: multi-animations (name -> {w,h,count,time,loop,offsets,cols,row})
    std::string currentAnim {"default"};
    // startLeft/startTop: offset dans la spritesheet
    // cols: nombre de colonnes pour répartir les frames (0/<=1 => une ligne)
    struct AnimData { int w, h, count; float time; bool lp; int startLeft; int startTop; int cols; int row; };
    std::map<std::string, AnimData> animations;

    // Sélection par index (1=vaisseau, 2=deuxième spritesheet, etc.)
    struct IndexAnimData {
        int w{0}, h{0}, count{1};
        float time{0.1f};
        bool loop{true};
        int startLeft{0};
        int startTop{0};
        int cols{1};
        // Pas horizontal/vertical entre deux frames (par défaut = w/h si 0)
        int stepX{0};
        int stepY{0};
    };
    std::map<int, IndexAnimData> animationsByIndex;
    int selectedIndex {-1};

    inline void setAnimation(const std::string& name, bool reset=true) {
        if (animations.find(name) != animations.end()) {
            currentAnim = name;
            if (reset) { currentFrame = 0; elapsedTime = 0.f; }
        }
    }

    inline void setAnimation(int index, bool reset=true) {
        if (animationsByIndex.find(index) != animationsByIndex.end()) {
            selectedIndex = index;
            if (reset) { currentFrame = 0; elapsedTime = 0.f; }
        }
    }
};
