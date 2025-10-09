/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** udpsocket.hpp
*/

#include <string>
#include <vector>
#include <array>
#include <cstdint>
#include <stdexcept>
#include <netinet/in.h> // sockaddr_in
#include <arpa/inet.h>  // inet_addr
#include <unistd.h>     // close

// __define-ocg__: UdpSocket abstraction layer
class UdpSocket {
    private:
        int sockfd;
        bool isbounded;
    public:
        UdpSocket();
        ~UdpSocket();

        // Ouvre un socket UDP sur le port donné (pour le serveur)
        void bindSocket(int port);

        // Envoie un buffer vers une adresse et un port
        void sendTo(const std::vector<uint8_t>& data, const std::string& host, int port);

        // Reçoit un buffer depuis une adresse (remplit host et port)
        ssize_t receiveFrom(std::vector<uint8_t>& buffer, std::string& senderHost, int& senderPort);

        // Ferme le socket proprement
        void closeSocket();
};
