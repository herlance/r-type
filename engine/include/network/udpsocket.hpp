/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** udpsocket.hpp
*/


// include/network/UdpSocket.hpp

#include <string>    ///< Pour std::string utilisé pour les adresses IP
#include <vector>    ///< Pour std::vector utilisé pour les buffers de données
#include <stdexcept> ///< Pour lancer des exceptions en cas d'erreur
#include <cstdint>   ///< Pour uint16_t

// Gestion multiplateforme des headers réseau
#ifdef _WIN32
    #ifndef _WIN32_WINNT
    #  define _WIN32_WINNT 0x0601
    #endif
    #ifndef WIN32_LEAN_AND_MEAN
    #  define WIN32_LEAN_AND_MEAN
    #endif
    #include <winsock2.h>
    #include <ws2tcpip.h>
    typedef int socklen_t;
    typedef SSIZE_T ssize_t;  // Définir ssize_t pour Windows
#else
    #include <arpa/inet.h> ///< Pour les fonctions de conversion IP et les structures sockaddr_in
    #include <unistd.h>    ///< Pour close() sur Linux/Unix
    #include <sys/socket.h>
    #include <netinet/in.h>
    typedef uint16_t u_short; // Définir u_short pour Unix/Linux
#endif

/**
 * @class UdpSocket
 * @brief Classe représentant un socket UDP non bloquant.
 *
 * Fournit des fonctionnalités pour :
 * - Créer un socket UDP
 * - Binder le socket à un port
 * - Envoyer et recevoir des messages
 * - Fermer le socket proprement
 */
class UdpSocket {
public:
    /**
     * @brief Constructeur
     *
     * Initialise le socket UDP et le met en mode non bloquant.
     * @throws std::runtime_error si la création du socket échoue
     */
    UdpSocket();

    /**
     * @brief Destructeur
     *
     * Ferme le socket si nécessaire.
     */
    ~UdpSocket();

    /**
     * @brief Lie le socket à un port spécifique
     * @param port Port sur lequel le socket écoute
     * @throws std::runtime_error si le bind échoue
     */
    void bindSocket(int port);

    /**
     * @brief Envoie des données à un client spécifique
     * @param data Buffer de données à envoyer
     * @param host Adresse IP du destinataire
     * @param port Port du destinataire
     * @throws std::runtime_error si l'envoi échoue
     */
    void sendTo(const std::vector<uint8_t>& data, const std::string& host, int port);

    /**
     * @brief Reçoit des données depuis n'importe quel client
     * @param buffer Buffer pour stocker les données reçues
     * @param senderHost Adresse IP du client émetteur
     * @param senderPort Port du client émetteur
     * @return Nombre d'octets reçus (-1 si aucune donnée disponible)
     * @throws std::runtime_error si le socket n'est pas initialisé
     */
    ssize_t receiveFrom(std::vector<uint8_t>& buffer, std::string& senderHost, int& senderPort);

    /**
     * @brief Ferme le socket UDP
     *
     * Libère les ressources associées au socket.
     */
    void closeSocket();

private:
#ifdef _WIN32
    SOCKET sockfd;    ///< Descripteur du socket UDP (Windows)
#else
    int sockfd;       ///< Descripteur du socket UDP (Unix/Linux)
#endif
    bool isbounded;   ///< Indique si le socket a été bindé sur un port
};

