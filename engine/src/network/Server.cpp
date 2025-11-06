/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Server.cpp
*/

#include "../../include/network/Server.hpp"
#include "../../include/network/NetMessage.hpp"


/**
 * @file Server.cpp
 * @brief Implémentation du serveur UDP pour le projet R-Type.
 *
 * Ce serveur gère les connexions clients, reçoit leurs messages (HELLO, INPUT, DISCONNECT)
 * et envoie des réponses ou des snapshots selon le protocole défini.
 */

// --- Gestion multiplateforme du socket ---
#ifdef _WIN32
    #ifndef _WIN32_WINNT
    #  define _WIN32_WINNT 0x0601
    #endif
    #ifndef WIN32_LEAN_AND_MEAN
    #  define WIN32_LEAN_AND_MEAN
    #endif
    #include <winsock2.h>
    #include <mstcpip.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    #define close_socket closesocket
    typedef int socklen_t;
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #define close_socket close
#endif

    #include <cerrno>
    #include <cstring>

/**
 * @brief Constructeur du serveur.
 *
 * Initialise un socket UDP et le lie au port spécifié.
 * Configure également un timeout pour éviter que le serveur reste bloqué sur `recvfrom`.
 *
 * @param po Port sur lequel le serveur écoute.
 */
Server::Server(int po) : port(po)
{
#ifdef _WIN32
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed" << std::endl;
        exit(EXIT_FAILURE);
    }
#endif

    // Création du socket UDP
    sock = socket(AF_INET, SOCK_DGRAM, 0);
#ifdef _WIN32
    if (sock == INVALID_SOCKET) {
        std::cerr << "socket failed: " << WSAGetLastError() << std::endl;
        exit(EXIT_FAILURE);
    }
#else
    if (sock == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
#endif

    // Configuration de l’adresse du serveur
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(static_cast<u_short>(port));

    // Liaison du socket à l’adresse
    if (bind(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
#ifdef _WIN32
        std::cerr << "bind failed: " << WSAGetLastError() << std::endl;
#else
        perror("bind failed");
#endif
        exit(EXIT_FAILURE);
    }

    // Configuration du timeout pour recvfrom()
#ifdef _WIN32
    DWORD timeout = 1000; // 1 seconde en millisecondes pour Windows
    if (setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout)) < 0) {
        throw std::runtime_error("Erreur: setsockopt timeout échoué");
    }
#else
    struct timeval timeout;
    timeout.tv_sec = 1;
    timeout.tv_usec = 0;
    if (setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0) {
        throw std::runtime_error("Erreur: setsockopt timeout échoué");
    }
#endif

    std::cout << "Server started on port " << port << std::endl;
}

/**
 * @brief Destructeur du serveur.
 *
 * Ferme le socket ouvert et libère les ressources réseau.
 */
Server::~Server() {
#ifdef _WIN32
    if (sock != INVALID_SOCKET) {
        close_socket(sock);
    }
    WSACleanup();
#else
    if (sock != -1) {
        close_socket(sock);
    }
#endif
}

/**
 * @brief Arrête proprement le serveur.
 *
 * Ferme le socket si celui-ci est encore ouvert.
 */
void Server::stop()
{
    const bool wasRunning = _running.exchange(false);

#ifdef _WIN32
    if (sock != INVALID_SOCKET) {
        shutdown(sock, SD_BOTH);
        close_socket(sock);
        sock = INVALID_SOCKET;
    }
#else
    if (sock != -1) {
        shutdown(sock, SHUT_RDWR);
        close_socket(sock);
        sock = -1;
    }
#endif

    if (!wasRunning) {
        return;
    }
}

/**
 * @brief Boucle principale du serveur.
 *
 * Écoute en permanence les messages entrants des clients et réagit
 * selon le type de message reçu (HELLO, INPUT, DISCONNECT...).
 */
void Server::run()
{
    if (_running.exchange(true)) {
        std::cerr << "Server::run() called while already running" << std::endl;
        return;
    }

    while (_running.load(std::memory_order_acquire)) {
        sockaddr_in client_addr{};
        socklen_t addr_len = sizeof(client_addr);
        char buffer[1024];

        // Réception d’un message UDP
        int bytes_received = recvfrom(sock, buffer, sizeof(buffer), 0,
                                        (struct sockaddr*)&client_addr, &addr_len);

        // Si le délai d’attente est dépassé, on recommence la boucle
        if (bytes_received < 0) {
            if (!_running.load(std::memory_order_acquire)) {
                break;
            }
            continue;
        }

        if (bytes_received > 0) {
            // Récupération du type de message
            MessageType type = static_cast<MessageType>(buffer[0]);

            switch(type) {
                case MessageType::HELLO:
                    /**
                     * Appelle le callback `_onClientHello` si défini.
                     * Le callback reçoit aussi le HelloMsg désérialisé (nom, version).
                     */
                    if (_onClientHello) {
                        try {
                            std::vector<uint8_t> payload(buffer, buffer + bytes_received);
                            HelloMsg hello = Serializer::deserializeHello(payload);
                            _onClientHello(client_addr, addr_len, hello);
                        } catch (const std::exception& e) {
                            std::cerr << "Erreur de désérialisation HELLO: " << e.what() << std::endl;
                        }
                    }
                    break;

                case MessageType::DISCONNECT:
                    /**
                     * Notification de déconnexion du client.
                     */
                    std::cout << "Client déconnecté" << std::endl;
                    if (_onClientDisconnect) {
                        _onClientDisconnect(client_addr, addr_len);
                    }
                    break;

                case MessageType::INPUT:
                    /**
                     * Message d'entrée du joueur (déplacements, tir, etc.).
                     * On désérialise le message pour obtenir les données de commande.
                     */
                    if (_onClientInput) {
                        try {
                            std::cout << "INPUT reçu" << std::endl;
                            std::vector<uint8_t> payload(buffer, buffer + bytes_received);
                            InputMsg msg = Serializer::deserializeInput(payload);
                            _onClientInput(client_addr, addr_len, msg);
                        } catch (const std::exception& e) {
                            std::cerr << "Erreur de désérialisation INPUT: " << e.what() << std::endl;
                        }
                    }
                    break;

                case MessageType::CHAT:
                    /**
                     * Message de chat envoyé par un joueur.
                     * Les données brutes sont passées au callback pour traitement.
                     */
                    if (_onClientChat) {
                        // Passer les données brutes (sans le premier byte du type de message)
                        std::vector<uint8_t> chatData(buffer + 1, buffer + bytes_received);
                        _onClientChat(client_addr, addr_len, chatData);
                    }
                    break;

                case MessageType::VOICE:
                    /**
                     * Paquet vocal (Opus frames) envoyé par un joueur.
                     * Le serveur ne décode pas : il relaie simplement le payload brut.
                     */
                    if (_onClientVoice) {
                        std::vector<uint8_t> voiceData(buffer + 1, buffer + bytes_received);
                        _onClientVoice(client_addr, addr_len, voiceData);
                    }
                    break;

                default:
                    std::cout << "Message inconnu reçu" << std::endl;
            }
        }
    }

    _running.store(false, std::memory_order_release);
}

/**
 * @brief Envoie une réponse HELLO_ACK à un client.
 *
 * Sert à valider la connexion initiale (handshake).
 *
 * @param client_addr Adresse du client.
 * @param addr_len Taille de la structure d’adresse.
 */
void Server::sendWelcome(sockaddr_in& client_addr, socklen_t addr_len, int clientId) {
    // Message format: [HELLO_ACK (1 byte)][clientId (4 bytes)]
    char response[5];
    response[0] = static_cast<char>(MessageType::HELLO_ACK);
    // Copier clientId en little-endian
    std::memcpy(&response[1], &clientId, sizeof(clientId));
    
#ifdef _WIN32
    int result = sendto(sock, response, 5, 0, (struct sockaddr*)&client_addr, addr_len);
    if (result == SOCKET_ERROR) {
        std::cerr << "sendto failed: " << WSAGetLastError() << std::endl;
    }
#else
    ssize_t result = sendto(sock, response, 5, 0, (struct sockaddr*)&client_addr, addr_len);
    if (result < 0) {
        std::perror("sendto failed");
    }
#endif
    std::cout << "HELLO_ACK envoyé avec clientId=" << clientId << std::endl;
}

/**
 * @brief Envoie un snapshot complet de l’état du jeu au client.
 *
 * Sérialise la structure `SnapshotMsg` en un vecteur d’octets
 * et l’envoie au client via UDP.
 *
 * @param client_addr Adresse du client.
 * @param addr_len Taille de la structure d’adresse.
 * @param snapshot Structure contenant l’état du jeu à envoyer.
 */
void Server::sendSnapshot(sockaddr_in& client_addr, socklen_t addr_len, const SnapshotMsg& snapshot)
{
    // 1. Sérialisation du snapshot
    std::vector<uint8_t> payload = Serializer::serializeSnapshot(snapshot);

    // 2. Ajout du type SNAPSHOT en tête du buffer
    if (payload.empty()) {
        payload.push_back(static_cast<uint8_t>(MessageType::SNAPSHOT));
    } else {
        payload.insert(payload.begin(), static_cast<uint8_t>(MessageType::SNAPSHOT));
    }

    // 3. Envoi via UDP
#if !defined(_WIN32)
    // Debug: log destination before send
    {
        char ip_debug[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client_addr.sin_addr, ip_debug, INET_ADDRSTRLEN);
        std::cout << "Sending SNAPSHOT to " << ip_debug << ":" << ntohs(client_addr.sin_port)
                  << " (" << payload.size() << " bytes)" << std::endl;
    }
#endif
#ifdef _WIN32
    int sent = sendto(sock, reinterpret_cast<const char*>(payload.data()), static_cast<int>(payload.size()), 0,
                      (struct sockaddr*)&client_addr, addr_len);
#else
    ssize_t sent = sendto(sock, reinterpret_cast<const char*>(payload.data()), static_cast<int>(payload.size()), 0,
                          (struct sockaddr*)&client_addr, addr_len);
#endif

    // 4. Vérification
    if (sent < 0) {
#ifdef _WIN32
        std::cerr << "sendto snapshot failed (winapi): " << WSAGetLastError() << std::endl;
#else
        char ip_err[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client_addr.sin_addr, ip_err, INET_ADDRSTRLEN);
        std::cerr << "sendto snapshot failed to " << ip_err << ":" << ntohs(client_addr.sin_port)
                  << " errno=" << errno << " (" << std::strerror(errno) << ")" << std::endl;
#endif
    } else {
        std::cout << "SNAPSHOT envoyé (" << sent << " bytes, entities="
                  << static_cast<int>(snapshot.entityCount) << ")" << std::endl;
    }
}

/**
 * @brief Envoie des données brutes à un client
 * @param data Pointeur vers les données
 * @param size Taille des données
 * @param addr Adresse du client
 */
void Server::sendRaw(const void* data, size_t size, const sockaddr_in& addr) {
    socklen_t addr_len = sizeof(sockaddr_in);
    
#ifdef _WIN32
    int sent = sendto(sock, reinterpret_cast<const char*>(data), static_cast<int>(size), 0,
                      (struct sockaddr*)&addr, addr_len);
#else
    ssize_t sent = sendto(sock, data, size, 0,
                          (struct sockaddr*)&addr, addr_len);
#endif

    if (sent < 0) {
#ifdef _WIN32
        std::cerr << "[Server] sendRaw failed: " << WSAGetLastError() << std::endl;
#else
        std::cerr << "[Server] sendRaw failed: " << std::strerror(errno) << std::endl;
#endif
    }
}
