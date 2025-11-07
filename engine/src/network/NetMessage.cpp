/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** NetMessage.cpp
*/

#include "../../include/network/NetMessage.hpp"
#include <stdexcept>
#include <vector>

// Constructeur de la classe Protocol : initialise la table des types de messages réseau
Protocol::Protocol() {
    // Message envoyé par le client pour se présenter au serveur
    // Nom : "HELLO" | Taille : 17 octets
    _messages[MessageType::HELLO] = {"HELLO", 17};

    // Réponse du serveur confirmant la réception du message HELLO
    // Nom : "HELLO_ACK" | Taille : 2 octets
    _messages[MessageType::HELLO_ACK] = {"HELLO_ACK", 2};

    // Message contenant les actions du joueur (touches, mouvements, tirs…)
    // Nom : "INPUT" | Taille : 4 octets
    _messages[MessageType::INPUT] = {"INPUT", 4};

    // Message représentant l’état global du jeu (positions, entités, etc.)
    // Taille : 0 car le contenu varie selon le nombre d’éléments
    _messages[MessageType::SNAPSHOT] = {"SNAPSHOT", 0};

    // Message signalant la déconnexion d’un joueur ou la fin de session
    // Nom : "DISCONNECT" | Taille : 1 octet
    _messages[MessageType::DISCONNECT] = {"DISCONNECT", 1};
}

// Fonction qui retourne la spécification (nom + taille) d’un type de message donné
const MessageSpec& Protocol::getSpec(MessageType type) const
{
    // Recherche du type dans la table _messages
    auto it = _messages.find(type);

    // Si le type n’est pas trouvé, on lève une erreur
    if (it == _messages.end())
        throw std::runtime_error("Type de message inconnu");

    // Si trouvé, on retourne la structure MessageSpec correspondante
    return it->second;
}
