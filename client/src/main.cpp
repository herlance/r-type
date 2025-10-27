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


int main(int ac, char* av[])
{
    try {
        // Par défaut, on se connecte à localhost. Pour se connecter à un autre PC,
        // modifiez cette adresse avec l'IP du serveur (ex: "192.168.1.X")
        std::string serverIp = "127.0.0.1";
        if (ac != 2) {
            std::cerr << "Usage: " << av[0] << " <server_port>" << std::endl;
            return 84;
        }
        int serverPort = 0;
        try {
            serverPort = std::stoi(std::string(av[1]));
        } catch (...) {
            std::cerr << "Invalid port: " << av[1] << std::endl;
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
    GuiApp app(2560, 1600, "R-Type - Client", serverIp, gamePort, hubPort);
        app.run();
        return 0;
    } catch (const std::exception &e) {
        std::cerr << "Exception: " << e.what() << std::endl;
        return 84;
    } catch (...) {
        std::cerr << "Erreur inconnue" << std::endl;
        return 84;
    }
}