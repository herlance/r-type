/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** main.cpp
*/

#include "../include/Window.hpp"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <thread>
#include <chrono>
#include <string>
#include "../include/GuiApp.hpp"
#include "../include/Error.hpp"
#include "../include/Network.hpp"


int main(int ac, char* av[])
{
    try {
        std::string serverIp = "127.0.0.1";
        int serverPort = 4242;

        if (ac == 3) {
            serverIp = av[1];
            serverPort = std::stoi(av[2]);
        }
        else if (ac != 1) {
            std::cerr << "Usage: " << av[0] << " [server_ip server_port]" << std::endl;
            return 84;
        }
        std::cout << "Connexion au serveur " << serverIp << ":" << serverPort << "..." << std::endl;

        Network net(serverIp, serverPort);
        net.sendCommand();

        GuiApp app(1920, 1080, "R-Type - Client");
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