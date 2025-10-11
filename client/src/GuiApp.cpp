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
#include "../include/SnapshotParser.hpp"

// Intégration ECS (moteur maison)
//#include "../../engine/include/engine/Engine.hpp"
#include "../../engine/include/engine/Entity.hpp"
#include "../../engine/include/components/VelocityComponent.hpp"
#include "../../engine/include/systems/MovementSystem.hpp"

GuiApp::GuiApp(unsigned int width, unsigned int height, const std::string& title,
               unsigned short port)
    : window(width, height, title),
      running(true),
      serverIp("127.0.0.1"),
      serverPort(port)
{
    socket.bind(sf::Socket::AnyPort);
    unsigned short localPort = socket.getLocalPort();
    std::cout << "Client UDP bound to local port: " << localPort << std::endl;
    socket.setBlocking(false);
    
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
    //tentacleAnim.load("ressources/r-typesheet36.png", 256, 256, 9, 0.60f);
    //tentacleAnim.setPosition(400.f, 250.f);
    //tentacleAnim.setScale(1.0f, 1.0f);
    injectFakeSnapshot();

}

GuiApp::~GuiApp() = default;

void GuiApp::injectFakeSnapshot()
{
    GameSnapshot snap;
    snap.tick = 12345;
    snap.timestamp = static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::milliseconds>(
                        std::chrono::system_clock::now().time_since_epoch()).count());
    snap.scroll_position = 0.f;
    snap.current_wave = 1;

    // Add two players
    PlayerSnapshot p1{};
    p1.id = 1; p1.x = 200.f; p1.y = 300.f; p1.health = 100.f; p1.score = 420;
    PlayerSnapshot p2{};
    p2.id = 2; p2.x = 260.f; p2.y = 300.f; p2.health = 80.f; p2.score = 1337;
    snap.players.push_back(p1);
    snap.players.push_back(p2);

    // Add a couple of enemies
    EnemySnapshot e1{}; e1.id = 10; e1.type = 1; e1.x = 500.f; e1.y = 200.f; e1.health = 50.f;
    EnemySnapshot e2{}; e2.id = 11; e2.type = 2; e2.x = 540.f; e2.y = 250.f; e2.health = 70.f;
    snap.enemies.push_back(e1);
    snap.enemies.push_back(e2);

    // Add projectiles
    ProjectileSnapshot b1{}; b1.id = 100; b1.x = 220.f; b1.y = 290.f; b1.vx = 0.f; b1.vy = -200.f; b1.owner_id = 1;
    snap.projectiles.push_back(b1);

    // Add a powerup
    PowerUpSnapshot u1{}; u1.id = 200; u1.type = 3; u1.x = 600.f; u1.y = 120.f;
    snap.powerups.push_back(u1);

    currentSnapshot = std::move(snap);
    std::cout << "[FakeSnapshot] tick=" << currentSnapshot.tick
              << " players=" << currentSnapshot.players.size()
              << " enemies=" << currentSnapshot.enemies.size()
              << " projectiles=" << currentSnapshot.projectiles.size()
              << " powerups=" << currentSnapshot.powerups.size() << std::endl;
}

void GuiApp::run()
{
    sf::Clock clock;
    while (running && window.isOpen()) {
    float dt = clock.restart().asSeconds();
        if (simulateSnapshots) {
            updateFakeSimulation(dt);
        }
        window.pollEvents();
        audio.update();
        rtype::manageViewMap(mapSprite, mapPos, mapSpeed, dt);

        {
            static const std::size_t RECV_BUF_SIZE = 64 * 1024;
            static std::vector<char> recvBuf(RECV_BUF_SIZE);
            std::size_t received = 0;
            sf::IpAddress sender;
            unsigned short senderPort = 0;
            sf::Socket::Status status = socket.receive(recvBuf.data(), recvBuf.size(), received, sender, senderPort);
            if (status == sf::Socket::Done && received > 0) {
                try {
                    SnapshotParser parser(reinterpret_cast<const uint8_t*>(recvBuf.data()), received);
                    currentSnapshot = parser.parse();
                    onReceiveSnapshot(reinterpret_cast<const uint8_t*>(recvBuf.data()), received);
                } catch (const std::exception &e) {
                    std::cerr << "Error parsing incoming snapshot: " << e.what() << std::endl;
                }
            }
        }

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

            // Créer un message INPUT au format serveur (MessageType::INPUT = 0x03)
            std::vector<uint8_t> inputMsg;
            inputMsg.push_back(0x03); // MessageType::INPUT
            inputMsg.push_back(1);    // playerId (fixe pour l'instant)
            
            // Convertir actions en dx/dy/shoot
            int8_t dx = 0, dy = 0;
            uint8_t shoot = 0;
            for (auto& action : actions) {
                switch (action) {
                    case InputType::LEFT: dx = -1; break;
                    case InputType::RIGHT: dx = 1; break;
                    case InputType::UP: dy = -1; break;
                    case InputType::DOWN: dy = 1; break;
                    case InputType::SHOOT: shoot = 1; break;
                }
            }
            
            inputMsg.push_back(shoot);
            inputMsg.push_back(static_cast<uint8_t>(dx));
            inputMsg.push_back(static_cast<uint8_t>(dy));
            
            if (socket.send(inputMsg.data(), inputMsg.size(), serverIp, serverPort) != sf::Socket::Done) {
                // Erreur d'envoi
            }
        }
     //   tentacleAnim.update(dt);
    bool k1 = sf::Keyboard::isKeyPressed(sf::Keyboard::Num1);
    bool k2 = sf::Keyboard::isKeyPressed(sf::Keyboard::Num2);
    bool k3 = sf::Keyboard::isKeyPressed(sf::Keyboard::Num3);
    bool k4 = sf::Keyboard::isKeyPressed(sf::Keyboard::Num4);
    bool kSpace = sf::Keyboard::isKeyPressed(sf::Keyboard::Space);
    if (k1 && !prevKey1) showPlayers = !showPlayers;
    if (k2 && !prevKey2) showEnemies = !showEnemies;
    if (k3 && !prevKey3) showProjectiles = !showProjectiles;
    if (k4 && !prevKey4) showPowerups = !showPowerups;
    if (kSpace && !prevKeySpace) {
        injectFakeSnapshot();
    }
    prevKeySpace = kSpace;
    prevKey1 = k1; prevKey2 = k2; prevKey3 = k3; prevKey4 = k4;
        window.clear();
        window.Handle().draw(mapSprite);
       // tentacleAnim.draw(window.Handle());

        if (showPlayers) {
            for (const auto &p : currentSnapshot.players) {
                sf::CircleShape s(12.f);
                s.setFillColor(sf::Color::Green);
                s.setPosition(p.x, p.y);
                window.Handle().draw(s);
            }
        }
        if (showEnemies) {
            for (const auto &e : currentSnapshot.enemies) {
                sf::RectangleShape r(sf::Vector2f(20.f, 20.f));
                r.setFillColor(sf::Color::Red);
                r.setPosition(e.x, e.y);
                window.Handle().draw(r);
            }
        }
        if (showProjectiles) {
            for (const auto &b : currentSnapshot.projectiles) {
                sf::CircleShape c(4.f);
                c.setFillColor(sf::Color::Yellow);
                c.setPosition(b.x, b.y);
                window.Handle().draw(c);
            }
        }
        if (showPowerups) {
            for (const auto &u : currentSnapshot.powerups) {
                sf::CircleShape c(8.f);
                c.setFillColor(sf::Color::Cyan);
                c.setPosition(u.x, u.y);
                window.Handle().draw(c);
            }
        }
        window.display();
        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }
    audio.stopAllMusic();
}

void GuiApp::updateFakeSimulation(float dt)
{
    for (auto &b : currentSnapshot.projectiles) {
        b.x += b.vx * dt;
        b.y += b.vy * dt;
    }

    static float accumulator = 0.f;
    accumulator += dt;
    float phase = std::sin(accumulator * 2.0f) * 10.f;
    for (size_t i = 0; i < currentSnapshot.enemies.size(); ++i) {
        currentSnapshot.enemies[i].x += ((i % 2 == 0) ? 1.f : -1.f) * phase * dt;
    }
    currentSnapshot.tick++;
}
