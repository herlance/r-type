/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** GuiApp.cpp
*/
#include "../include/GuiApp.hpp"
#include <SFML/Network/Packet.hpp>
#include <cstdint>
#include <iostream>
#include <thread>
#include <chrono>
#include <string>
#include "../include/MapManager.hpp"
#include "../include/InputManager.hpp"

// Intégration ECS (moteur maison)
#include "../../engine/include/engine/Engine.hpp"
#include "../../engine/include/engine/Entity.hpp"
#include "../../engine/include/components/PositionComponent.hpp"
#include "../../engine/include/components/SpriteComponent.hpp"
#include "../../engine/include/components/AnimationComponent.hpp"
#include "../../engine/include/systems/AnimationSystem.hpp"

GuiApp::GuiApp(unsigned int width, unsigned int height, const std::string& title,
               unsigned short port)
    : window(width, height, title),
      running(true),
      serverIp("127.0.0.1"),
      serverPort(port)
{
    socket.bind(sf::Socket::AnyPort);

    mapPos = {0.f, 0.f};
    if (!mapTexture.loadFromFile("ressources/map.png")) {
        std::cerr << "Erreur: impossible de charger ressources/map.png" << std::endl;
    }
    mapSprite.setTexture(mapTexture);

    if (!audio.loadMusic("bgm", "ressources/sounds/sound.ogg")) {
        std::cerr << "Erreur: impossible de charger ressources/sounds/sound.ogg" << std::endl;
    } else {
        audio.playMusic("bgm", true, 70.f);
    }
    // Retiré: spritesheet r-typesheet36 (coeur/tentacule) non utilisée

    // --- ECS client: setup d'une entité animée ---
    setupClientEcs();

}

GuiApp::~GuiApp() = default;

void GuiApp::run()
{
    sf::Clock clock;
    while (running && window.isOpen()) {
    float dt = clock.restart().asSeconds();
        window.pollEvents();
        audio.update();
        rtype::manageViewMap(mapSprite, mapPos, mapSpeed, dt);

        auto actions = input.poll();
        if (!actions.empty()) {
            std::cout << "Detected actions:";
            for (auto& a : actions) {
                switch (a) {
                    case InputType::LEFT: std::cout << " LEFT"; break;
                    case InputType::RIGHT: std::cout << " RIGHT"; break;
                    case InputType::UP: std::cout << " UP"; break;
                    case InputType::DOWN: std::cout << " DOWN"; break;
                    case InputType::SHOOT: std::cout << " SHOOT"; break;
                }
            }
            std::cout << std::endl;

            sf::Packet packet;
            packet << std::string("INPUT");
            packet << static_cast<std::uint32_t>(actions.size());
            for (auto& action : actions) {
                packet << static_cast<std::uint8_t>(action);
            }
            if (socket.send(packet, serverIp, serverPort) != sf::Socket::Done) {
        
            }
        }
        // Mettre à jour ECS animations
        if (_engine && _ecsInitialized) {
            _engine->update(dt);
        }

    // (r-typesheet36 retiré)
        window.clear();
        window.Handle().draw(mapSprite);
        // Construire la liste de dessin depuis l'ECS et dessiner
        buildDrawListFromEcs();
        for (auto& di : _drawList) {
            window.Handle().draw(di.sprite);
        }
    // (r-typesheet36 retiré)
        window.display();
        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }
    audio.stopAllMusic();
}

// Crée un mini monde ECS avec une entité animée affichée par le client
void GuiApp::setupClientEcs()
{
    if (_ecsInitialized) return;
    _engine = std::make_unique<Engine>();
    _engine->addSystem(std::make_shared<AnimationSystem>());

    // Créer une entité avec Sprite + Animation + Position
    auto entity = std::make_shared<Entity>();
    // Texture de démo: utiliser la spritesheet r-typesheet1.gif/png si disponible
    const std::string texPath = "ressources/r-typesheet1.gif";
    entity->addComponent(std::make_shared<SpriteComponent>(texPath));

    auto anim = std::make_shared<AnimationComponent>();
    // Définir une animation indexée: 1 = vaisseau (première ligne en haut)
    AnimationComponent::IndexAnimData ship;
    ship.count = 8;              // nombre de frames sur la première rangée (ajustez ici si besoin)
    ship.time = 0.10f;           // vitesse d'animation
    ship.loop = true;
    ship.startLeft = 0;          // départ à gauche
    ship.startTop = 0;           // tout en haut de la spritesheet
    ship.cols = ship.count;      // toutes les frames sur une seule ligne
    anim->animationsByIndex[1] = ship;
    anim->selectedIndex = 1; // par défaut, animer le vaisseau
    anim->currentFrame = 0; anim->elapsedTime = 0.f;
    entity->addComponent(anim);

    auto pos = std::make_shared<PositionComponent>(200.f, 300.f);
    entity->addComponent(pos);

    // Agrandir le vaisseau (ex: x2)
    if (auto spr = entity->getComponent<SpriteComponent>()) {
        spr->scaleX = 2.0f;
        spr->scaleY = 2.0f;
    }

    _engine->addEntity(entity);
    _demoEntity = entity;
    _ecsInitialized = true;
}

// Construit les sprites SFML depuis l'état ECS (SpriteComponent + PositionComponent)
void GuiApp::buildDrawListFromEcs()
{
    _drawList.clear();
    if (!_engine) return;
    for (auto& spEntity : _engine->getEntities()) {
        if (!spEntity) continue;
        auto spriteComp = spEntity->getComponent<SpriteComponent>();
        auto pos = spEntity->getComponent<PositionComponent>();
        if (!spriteComp || !pos) continue;

        // Charger ou récupérer la texture selon texturePath
        sf::Texture* texPtr = nullptr;
        auto it = _textures.find(spriteComp->texturePath);
        if (it == _textures.end()) {
            sf::Texture tex;
            if (!tex.loadFromFile(spriteComp->texturePath)) {
                // Fallback: utiliser la map comme texture pour éviter crash
                tex = mapTexture; // copie autorisée
            }
            auto [insIt, ok] = _textures.emplace(spriteComp->texturePath, std::move(tex));
            texPtr = &insIt->second;
        } else {
            texPtr = &it->second;
        }

    DrawItem di;
        di.path = spriteComp->texturePath;
        di.sprite.setTexture(*texPtr);
    // lissage utile si on upscale (evite l’aliasing lors du scale)
    texPtr->setSmooth(true);

        // Appliquer le rect d'animation si défini (>0), sinon init via AnimationComponent
        const auto& r = spriteComp->rect;
        if (r.width > 0 && r.height > 0) {
            di.sprite.setTextureRect(sf::IntRect(r.left, r.top, r.width, r.height));
            // Centre l'origine pour éviter l'impression de rotation/jitter entre frames
            di.sprite.setOrigin(static_cast<float>(r.width) * 0.5f, static_cast<float>(r.height) * 0.5f);
        } else if (auto a = spEntity->getComponent<AnimationComponent>(); a) {
            if (a->selectedIndex > 0) {
                auto itIdx = a->animationsByIndex.find(a->selectedIndex);
                if (itIdx != a->animationsByIndex.end()) {
                    const auto& A = itIdx->second;
                    di.sprite.setTextureRect(sf::IntRect(A.startLeft, A.startTop, A.w, A.h));
                    di.sprite.setOrigin(static_cast<float>(A.w) * 0.5f, static_cast<float>(A.h) * 0.5f);
                }
            }
        }
    // Avec une origine centrée, pos représente le centre visuel
    di.sprite.setPosition(pos->x, pos->y);
    // Appliquer l'échelle éventuelle
    di.sprite.setScale(spriteComp->scaleX, spriteComp->scaleY);
        _drawList.emplace_back(std::move(di));
    }
}

// API: sélectionner l'animation par index (1=vaisseau,...)
void GuiApp::setEcsAnimation(int index)
{
    if (!_demoEntity) return;
    if (auto anim = _demoEntity->getComponent<AnimationComponent>(); anim) {
        anim->setAnimation(index, true);
        if (auto spr = _demoEntity->getComponent<SpriteComponent>(); spr) {
            spr->rect = {0,0,0,0};
        }
    }
}
