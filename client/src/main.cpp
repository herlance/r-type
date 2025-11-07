/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** main.cpp
*/

#include "../include/Network.hpp"
#include "../include/Window.hpp"
#include <iostream>
#include <thread>
#include <chrono>
#include <string>
#include "../include/GuiApp.hpp"
#include "../include/Error.hpp"
#include "../include/Menu.hpp"


// int main(int ac, char* av[])
// {
//     try {
//         if (ac != 3) {
//             std::cerr << "Usage: " << av[0] << " <server_ip> <server_port>" << std::endl;
//             return 84;
//         }
//         std::string serverIp = av[1];
//         int serverPort = 0;
//         try {
//             serverPort = std::stoi(std::string(av[2]));
//         } catch (...) {
//             std::cerr << "Invalid port: " << av[2] << std::endl;
//             return 84;
//         }
//         std::cout << "Connexion au serveur " << serverIp << ":" << serverPort << "..." << std::endl;

//         if (serverPort > 65532) {
//             std::cerr << "Server port " << serverPort << " is too high to derive hub port" << std::endl;
//             return 84;
//         }

//         Network net(serverIp, serverPort);

//             if (!net.handler()) {
//                 std::cerr << "Impossible de contacter le serveur, arrêt du client." << std::endl;
//                 return 84;
//             }
//         unsigned short gamePort = static_cast<unsigned short>(serverPort);
//         unsigned short hubPort = static_cast<unsigned short>(serverPort + 3);

//     // Show client-side menu before starting networking/game loop
//     sf::RenderWindow menuWindow(sf::VideoMode(800, 600), "R-Type - Menu");
//         Menu menu;
//         menu.loadFont("ressources/font.ttf");

//         while (menuWindow.isOpen() && menu.getAction() == MenuAction::NONE) {
//             sf::Event event;
//             while (menuWindow.pollEvent(event)) {
//                 if (event.type == sf::Event::Closed) {
//                     menuWindow.close();
//                     return 0;
//                 }
//                 menu.handleEvent(event);
//             }
//             menuWindow.clear(sf::Color::Black);
//             menu.draw(menuWindow);
//             menuWindow.display();
//             sf::sleep(sf::milliseconds(10));
//         }

//         if (menu.getAction() == MenuAction::QUIT) {
//             return 0;
//         }

//         std::string playerName = menu.getPlayerName();
//         if (playerName.empty()) playerName = "Player";

//         GuiApp app(2560, 1600, "R-Type - Client", serverIp, gamePort, hubPort);
//         app.startMatchmaking(playerName);
//         app.run();
//         return 0;
//     } catch (const std::exception &e) {
//         std::cerr << "Exception: " << e.what() << std::endl;
//         return 84;
//     } catch (...) {
//         std::cerr << "Erreur inconnue" << std::endl;
//         return 84;
//     }
// }


int main(int ac, char* av[])
{
    try {
        if (ac < 3) {
            std::cerr << "Usage: " << av[0] << " <server_ip> <server_port> [--reconnect <playerId>]" << std::endl;
            return 84;
        }

        std::string serverIp = av[1];
        int serverPort = 0;
        try {
            serverPort = std::stoi(av[2]);
        } catch (...) {
            std::cerr << "Invalid port: " << av[2] << std::endl;
            return 84;
        }

        std::cout << "Connexion au serveur " << serverIp << ":" << serverPort << "..." << std::endl;

        if (serverPort > 65532) {
            std::cerr << "Server port " << serverPort << " is too high to derive hub port" << std::endl;
            return 84;
        }

        Network net(serverIp, serverPort);
        if (!net.handler()) {
            std::cerr << "Impossible de contacter le serveur, arrêt du client." << std::endl;
            return 84;
        }

        unsigned short gamePort = static_cast<unsigned short>(serverPort);
        unsigned short hubPort = static_cast<unsigned short>(serverPort + 3);

        bool doReconnect = false;
        int reconnectPlayerId = -1;

        if (ac == 5 && std::string(av[3]) == "--reconnect") {
            doReconnect = true;
            try {
                reconnectPlayerId = std::stoi(av[4]);
            } catch (...) {
                std::cerr << "Invalid playerId for reconnect: " << av[4] << std::endl;
                return 84;
            }
        }

        // Affichage menu client
        sf::RenderWindow menuWindow(sf::VideoMode(800, 600), "R-Type - Menu");
        Menu menu;
        menu.loadFont("ressources/Font/PressStart2P-Regular.ttf");

        while (menuWindow.isOpen() && menu.getAction() == MenuAction::NONE) {
            sf::Event event;
            while (menuWindow.pollEvent(event)) {
                if (event.type == sf::Event::Closed) {
                    menuWindow.close();
                    return 0;
                }
                menu.handleEvent(event, menuWindow);
            }
            menuWindow.clear(sf::Color::Black);
            menu.draw(menuWindow);
            menuWindow.display();
            sf::sleep(sf::milliseconds(10));
        }

        if (menu.getAction() == MenuAction::QUIT) {
            menuWindow.close();
            return 0;
        }

        std::string playerName = menu.getPlayerName();
        if (playerName.empty()) playerName = "Player";

        // Fermer la fenêtre du menu avant de démarrer le jeu
        menuWindow.close();

        GuiApp app(2560, 1600, "R-Type - Client", serverIp, gamePort, hubPort);

        if (doReconnect) {
            std::cout << "Tentative de reconnexion avec playerId=" << reconnectPlayerId << std::endl;
            app.reconnect(reconnectPlayerId);
        } else {
            app.startMatchmaking(playerName);
        }

        app.run();
        return 0;
    }
    catch (const std::exception &e) {
        std::cerr << "Exception: " << e.what() << std::endl;
        return 84;
    }
    catch (...) {
        std::cerr << "Erreur inconnue" << std::endl;
        return 84;
    }
}
