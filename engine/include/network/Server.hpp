/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Server.hpp
*/
/**
 * @file Server.hpp
 * @brief Définition de la classe Server pour R-Type.
 *
 * Cette classe gère le serveur UDP, la réception des messages clients
 * (HELLO, INPUT, DISCONNECT) et l'envoi des snapshots aux clients.
 */

#pragma once
#ifndef SERVER_HPP
#define SERVER_HPP

#include <iostream>
#include <cstdlib>
#include <cstddef>
#include <cassert>
#include <cstring>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdarg>
#include <cstdint>
#include <functional>
#include <atomic>

/**
 * @brief Includes pour sockets cross-platform
 */
#ifdef _WIN32
    #ifndef _WIN32_WINNT
    #  define _WIN32_WINNT 0x0601
    #endif
    #ifndef WIN32_LEAN_AND_MEAN
    #  define WIN32_LEAN_AND_MEAN
    #endif
    #include <winsock2.h>
    #include <mstcpip.h>  ///< Nécessaire pour certains types de filtres multicast
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    typedef SOCKET socket_t; ///< Type pour les sockets Windows
    typedef int socklen_t;   ///< Type pour la longueur des adresses sur Windows
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    typedef int socket_t; ///< Type pour les sockets Linux/Unix
    typedef uint16_t u_short; ///< Type pour les ports sur Unix/Linux
#endif

#include "NetMessage.hpp"       ///< Définition du protocole réseau
#include "serialisation.hpp"  ///< Messages sérialisés Hello/Input/Snapshot

/**
 * @class Server
 * @brief Serveur UDP pour R-Type
 *
 * Le serveur gère :
 * - Les clients connectés
 * - La réception de messages HELLO/INPUT/DISCONNECT
 * - L'envoi de snapshots sérialisés à chaque client
 * - Les callbacks pour traiter les messages
 */
class Server {
private:
    socket_t sock;             ///< Socket UDP
    Protocol protocol;         ///< Protocole pour gérer les types de messages
    int port;                  ///< Port sur lequel le serveur écoute
    std::atomic<bool> _running {false}; ///< Indique si la boucle réseau est active

    // Callbacks pour les événements clients
    std::function<void(const sockaddr_in&, socklen_t, const HelloMsg&)> _onClientHello;       ///< Callback HELLO
    std::function<void(const sockaddr_in&, socklen_t)> _onClientDisconnect;  ///< Callback DISCONNECT
    std::function<void(const sockaddr_in&, socklen_t, const InputMsg&)> _onClientInput; ///< Callback INPUT
    std::function<void(const sockaddr_in&, socklen_t, const std::vector<uint8_t>&)> _onClientChat; ///< Callback CHAT
    std::function<void(const sockaddr_in&, socklen_t, const std::vector<uint8_t>&)> _onClientVoice; ///< Callback VOICE

public:
    /**
     * @brief Constructeur du serveur
     * @param po Port sur lequel le serveur écoutera
     */
    Server(int po);

    /**
     * @brief Destructeur du serveur
     */
    ~Server();

    /**
     * @brief Démarre la boucle principale du serveur pour recevoir les messages
     */
    void run();

    /**
     * @brief Stoppe le serveur et ferme le socket
     */
    void stop();

    /**
     * @brief Envoie un message de bienvenue à un client spécifique avec son clientId assigné
     * @param client_addr Adresse du client
     * @param addr_len Taille de la structure sockaddr_in
     * @param clientId ID unique assigné au client par le serveur
     */
    void sendWelcome(sockaddr_in& client_addr, socklen_t addr_len, int clientId);

    /**
     * @brief Envoie un snapshot sérialisé à un client spécifique (UDP)
     * @param client_addr Adresse du client
     * @param addr_len Taille de la structure sockaddr_in
     * @param snapshot Snapshot du jeu à envoyer
     */
    void sendSnapshot(sockaddr_in& client_addr, socklen_t addr_len, const SnapshotMsg& snapshot);

    /**
     * @brief Définit le callback à appeler lorsqu'un client envoie HELLO
     * @param callback Fonction à exécuter
     */
    void setOnClientHello(std::function<void(const sockaddr_in&, socklen_t, const HelloMsg&)> callback) { _onClientHello = std::move(callback); }

    /**
     * @brief Définit le callback à appeler lorsqu'un client se déconnecte
     * @param callback Fonction à exécuter
     */
    void setOnClientDisconnect(std::function<void(const sockaddr_in&, socklen_t)> callback) { _onClientDisconnect = std::move(callback); }

    /**
     * @brief Définit le callback à appeler lorsqu'un client envoie un INPUT
     * @param callback Fonction à exécuter
     */
    void setOnClientInput(std::function<void(const sockaddr_in&, socklen_t, const InputMsg&)> callback) { _onClientInput = std::move(callback); }

    /**
     * @brief Définit le callback à appeler lorsqu'un client envoie un message CHAT
     * @param callback Fonction à exécuter avec les données brutes du message
     */
    void setOnClientChat(std::function<void(const sockaddr_in&, socklen_t, const std::vector<uint8_t>&)> callback) { _onClientChat = std::move(callback); }

    /**
     * @brief Définit le callback à appeler lorsqu'un client envoie un paquet VOICE
     * @param callback Fonction à exécuter avec les données brutes du paquet (opus payload)
     */
    void setOnClientVoice(std::function<void(const sockaddr_in&, socklen_t, const std::vector<uint8_t>&)> callback) { _onClientVoice = std::move(callback); }

    /**
     * @brief Envoie des données brutes à un client
     * @param data Pointeur vers les données
     * @param size Taille des données
     * @param addr Adresse du client
     */
    void sendRaw(const void* data, size_t size, const sockaddr_in& addr);
};

#endif /* SERVER_HPP */

