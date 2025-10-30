<<<<<<< HEAD
<<<<<<< HEAD
# RFC – R-Type Network Protocol
=======
<Esc>
:wq# RFC – Protocole réseau R-Type
>>>>>>> d34d0709a16383a4cc1fd4c147ebca96ee31a7ee

## 1. Introduction
This document describes the communication protocol between the R-Type game client and server. It defines the message types, packet formats, and exchange sequences.

## 2. Message Types

```cpp
enum class MessageType : uint8_t {
	HELLO, // Client connection request
	HELLO_ACK, // Acknowledgment
	DISCONNECT, // Disconnection
	SNAPSHOT, // Game state (sent regularly)
	INPUT, // Player action (shooting, movement, etc.)
};

## 3. Packet Format

Each message is structured as follows:

```cpp
struct Message {
	MessageType type; // Message type
	uint16_t length; // Payload size
	uint8_t payload[]; // Type-specific data
};

- The `type` field indicates the nature of the message.
- The `length` field specifies the size of the data.
- The `payload` field contains the data (e.g., positions, actions, etc.).

## 4. Specification of Main Messages

### HELLO
- Sent by the client to the server to request a connection.
- Payload: Player ID, protocol version.

### HELLO_ACK
- Server response to a connection or action request.
- Payload: Success or error code.

### SNAPSHOT
- Sent by the server to all clients to synchronize the game state.
- Payload: List of entities, positions, states.

### INPUT
- Sent by the client to indicate an action (shoot, move).
- Payload: Action type, parameters.

## 5. Typical Exchange Sequence

1. The client sends a HELLO message.
2. The server responds with HELLO_ACK.
3. The server periodically sends SNAPSHOTs.
4. The client sends INPUTs based on user input.

## 6. Error Handling

- Any malformed or unrecognized message should result in the sending of an error message. ERROR message.
- Error codes are defined in a table (to be completed according to the project).

## 7. Changes

Any changes to the protocol must be documented in this RFC file and synchronized with the source code.
=======
Documentation du Protocole RFC 

1. Introduction 

Le protocole R-Type est un protocole de communication réseau binaire pour le jeu multijoueur R-Type. Il permet à plusieurs clients de jouer simultanément en se connectant à un serveur central qui gère toute la logique du jeu. 

Le serveur est l'autorité centrale. Les clients envoient leurs actions au serveur, qui calcule l'état du jeu et renvoie les mises à jour à tous les clients connectés. 

Choix techniques 

Le protocole utilise UDP sur le port 4242 par défaut. Le format est binaire pour optimiser la bande passante. Le serveur envoie 30 à 60 mises à jour par seconde. La taille maximale d'un paquet est de 1200 octets pour éviter la fragmentation IP. 

2. Types de messages 

Liste des messages 

0x01 CONNECT_REQUEST - Client vers Serveur - Demande de connexion au serveur 

0x02 CONNECT_RESPONSE - Serveur vers Client - Réponse à la demande de connexion 

0x03 DISCONNECT - Bidirectionnel - Notification de déconnexion 

0x04 PING - Bidirectionnel - Maintien de connexion et mesure de latence 

0x05 PONG - Bidirectionnel - Réponse au PING 

0x10 PLAYER_INPUT - Client vers Serveur - Actions du joueur (déplacement, tir) 

0x11 PLAYER_STATE - Serveur vers Client - État mis à jour d'un joueur 

0x20 ENTITY_SPAWN - Serveur vers Client - Création d'une nouvelle entité 

0x21 ENTITY_UPDATE - Serveur vers Client - Mise à jour de position/état d'entité 

0x22 ENTITY_DESTROY - Serveur vers Client - Destruction d'une entité 

0x30 GAME_EVENT - Serveur vers Client - Événement de jeu important 

0x40 WORLD_SNAPSHOT - Serveur vers Client - État complet du monde de jeu 

0xFF ERROR - Serveur vers Client - Message d'erreur 

 

3. Description détaillée des messages 

CONNECT_REQUEST (0x01) 

Le client envoie ce message pour rejoindre une partie. 

Payload de 40 octets : 

Octet 0 : Version du protocole supportée par le client Octet 1 : Flags de connexion (actuellement réservé, mettre à 0) Octets 2-3 : Version du client encodée (exemple : 0x0100 pour version 1.0) Octets 4-35 : Nom du joueur en UTF-8, 32 caractères maximum, complété avec des zéros Octets 36-39 : Token de session optionnel pour reconnexion, ou 0 si nouvelle connexion 

CONNECT_RESPONSE (0x02) 

Le serveur répond avec l'acceptation ou le refus de connexion. 

Payload de 12 octets : 

Octet 0 : Code de statut 

0x00 = Connexion acceptée 
0x01 = Serveur complet 
0x02 = Version incompatible 
0x03 = Nom de joueur déjà utilisé 
0xFF = Erreur inconnue 
Octet 1 : ID du joueur attribué (valeur entre 0 et 3) Octets 2-3 : Nombre de joueurs actuellement connectés Octets 4-7 : Token de session pour authentification future Octets 8-11 : ID de la partie en cours 

DISCONNECT (0x03) 

Message pour signaler une déconnexion propre. 

Payload de 4 octets : 

Octet 0 : Raison de la déconnexion 

0x00 = Déconnexion volontaire du joueur 
0x01 = Timeout de connexion 
0x02 = Kick par administrateur 
0x03 = Erreur fatale 
Octets 1-3 : Réservés pour usage futur 

PING (0x04) et PONG (0x05) 

Messages de maintien de connexion et mesure de latence. 

Payload de 8 octets : 

Octets 0-7 : Timestamp d'envoi en millisecondes 

Le client envoie un PING avec son timestamp. Le serveur répond immédiatement avec un PONG contenant le même timestamp. Le client calcule la latence en faisant la différence entre le temps actuel et le timestamp reçu. 

Fréquence recommandée : envoyer un PING toutes les 5 secondes s'il n'y a pas d'autre trafic. 

PLAYER_INPUT (0x10) 

Le client envoie les actions du joueur au serveur. 

Payload de 8 octets : 

Octets 0-1 : Flags d'action (champ de bits) 

Bit 0 : Tir principal activé 
Bit 1 : Tir secondaire activé 
Bit 2 : Attacher ou détacher le Force 
Bit 3 : Charge spéciale 
Bits 4-15 : Réservés 
Octets 2-3 : Mouvement horizontal (valeur signée de -100 à +100) Octets 4-5 : Mouvement vertical (valeur signée de -100 à +100) Octets 6-7 : Réservés 

PLAYER_STATE (0x11) 

Le serveur envoie l'état mis à jour d'un joueur. 

Payload de 20 octets : 

Octet 0 : ID du joueur concerné Octet 1 : État du joueur 

0 = Mort 
1 = Vivant 
2 = Invincible temporairement 
Octets 2-3 : Position X du joueur Octets 4-5 : Position Y du joueur Octets 6-7 : Vélocité X Octets 8-9 : Vélocité Y Octet 10 : Points de vie actuels Octet 11 : Points de vie maximum Octets 12-15 : Score actuel Octets 16-17 : ID de l'arme équipée Octets 18-19 : Réservés 

ENTITY_SPAWN (0x20) 

Le serveur notifie l'apparition d'une nouvelle entité dans le jeu. 

Payload de 24 octets : 

Octets 0-3 : ID unique de l'entité Octet 4 : Type d'entité 

0x01 = Joueur 
0x02 = Ennemi Bydos 
0x03 = Missile joueur 
0x04 = Missile ennemi 
0x05 = Power-up 
0x06 = Obstacle 
0x07 = Boss 
0x08 = Force (module détachable) 
Octet 5 : Sous-type ou ID du sprite Octets 6-7 : Position X initiale Octets 8-9 : Position Y initiale Octets 10-11 : Vélocité X Octets 12-13 : Vélocité Y Octet 14 : Points de vie Octet 15 : Direction (angle de 0 à 255 représentant 0 à 360 degrés) Octets 16-19 : Données spécifiques au type d'entité Octets 20-23 : Réservés 

ENTITY_UPDATE (0x21) 

Le serveur envoie une mise à jour partielle d'une entité existante. 

Payload de taille variable (minimum 16 octets) : 

Octets 0-3 : ID de l'entité à mettre à jour Octet 4 : Flags de mise à jour (champ de bits indiquant quels champs sont inclus) 

Bit 0 : Position changée 
Bit 1 : Vélocité changée 
Bit 2 : Santé changée 
Bit 3 : Animation changée 
Bit 4 : Rotation changée 
Bits 5-7 : Réservés 
Octets 5-6 : Position X (présent seulement si bit 0 est actif) Octets 7-8 : Position Y (présent seulement si bit 0 est actif) Octets 9-10 : Vélocité X (présent seulement si bit 1 est actif) Octets 11-12 : Vélocité Y (présent seulement si bit 1 est actif) Octet 13 : Santé (présent seulement si bit 2 est actif) Octet 14 : ID d'animation (présent seulement si bit 3 est actif) Octet 15 : Rotation (présent seulement si bit 4 est actif) 

Seuls les champs marqués par les flags sont transmis pour économiser la bande passante. 

ENTITY_DESTROY (0x22) 

Le serveur notifie la destruction d'une entité. 

Payload de 8 octets : 

Octets 0-3 : ID de l'entité détruite Octet 4 : Raison de la destruction 

0x00 = Sortie de l'écran de jeu 
0x01 = Détruite par un joueur 
0x02 = Détruite par un ennemi 
0x03 = Collision avec obstacle 
0x04 = Expiration d'un timer 
Octets 5-7 : Réservés 

GAME_EVENT (0x30) 

Le serveur notifie un événement important du jeu. 

Payload de taille variable (minimum 8 octets) : 

Octet 0 : Type d'événement 

0x01 = Mort d'un joueur 
0x02 = Ennemi tué 
0x03 = Boss apparu 
0x04 = Boss vaincu 
0x05 = Niveau complété 
0x06 = Score mis à jour 
0x07 = Power-up ramassé 
0x08 = Joueur réapparu 
0x09 = Collision critique 
0x0A = Objectif de mission atteint 
Octet 1 : Priorité de l'événement (0 = faible, 255 = critique) Octets 2-3 : Timestamp relatif de l'événement Octets 4-7 : Données principales de l'événement (structure dépend du type) Octets 8+ : Données additionnelles optionnelles selon le type d'événement 

WORLD_SNAPSHOT (0x40) 

Le serveur envoie l'état complet du monde de jeu. Ce message est envoyé périodiquement pour resynchroniser les clients, ou lors de la connexion d'un nouveau client. 

Payload de taille variable : 

Octets 0-3 : Numéro du tick serveur actuel Octets 4-5 : Nombre total d'entités actives Octets 6-7 : Nombre de joueurs connectés 

Ensuite, pour chaque joueur, les données au format PLAYER_STATE (sans l'en-tête de paquet). 

Puis, pour chaque entité, les données au format ENTITY_SPAWN (sans l'en-tête de paquet). 

Ce message peut être très volumineux et doit être envoyé toutes les 2 à 5 secondes. 

ERROR (0xFF) 

Le serveur envoie un message d'erreur au client. 

Payload de taille variable (maximum 256 octets) : 

Octet 0 : Code d'erreur 

0x01 = Commande invalide 
0x02 = Entité introuvable 
0x03 = Action non autorisée 
0x04 = Limite de débit dépassée (rate limit) 
0x05 = Données corrompues 
Octet 1 : Sévérité de l'erreur 

0 = Avertissement simple 
128 = Erreur moyenne 
255 = Erreur fatale nécessitant déconnexion 
Octets 2-255 : Message d'erreur lisible en UTF-8, terminé par un caractère nul 

 

4. Flux de communication typiques 

Connexion d'un nouveau client 

Le client envoie CONNECT_REQUEST avec son nom de joueur. Le serveur répond avec CONNECT_RESPONSE indiquant si la connexion est acceptée et attribuant un ID joueur. Si accepté, le serveur envoie immédiatement WORLD_SNAPSHOT pour que le client connaisse l'état complet du jeu. Le client peut alors commencer à envoyer PLAYER_INPUT. 

Boucle de jeu normale 

Le client envoie régulièrement PLAYER_INPUT avec les actions du joueur. Le serveur traite ces inputs, met à jour la physique du jeu, gère l'IA des ennemis, détecte les collisions. Le serveur envoie ensuite ENTITY_UPDATE pour toutes les entités qui ont changé, et PLAYER_STATE pour mettre à jour l'état de chaque joueur. 

Apparition d'un ennemi 

Le serveur décide de faire apparaître un nouvel ennemi. Il envoie ENTITY_SPAWN à tous les clients avec les caractéristiques de l'ennemi (position, type, santé). Les clients ajoutent l'entité à leur représentation locale du monde. 

Destruction d'une entité 

Quand une entité est détruite (par exemple un missile touche un ennemi), le serveur envoie ENTITY_DESTROY avec l'ID de l'entité et la raison. Les clients retirent l'entité de leur monde. Si c'est un événement important (comme la mort d'un boss), le serveur peut aussi envoyer GAME_EVENT. 

Maintien de connexion 

Si aucun message n'a été envoyé pendant 5 secondes, le client envoie PING. Le serveur répond avec PONG. Si un client ne répond pas pendant 30 secondes, le serveur le déconnecte automatiquement et envoie GAME_EVENT aux autres joueurs pour les informer. 

Déconnexion propre 

Le client envoie DISCONNECT avec la raison. Le serveur confirme avec DISCONNECT et nettoie les ressources. Le serveur envoie GAME_EVENT aux autres clients pour les informer qu'un joueur s'est déconnecté. 

 

5. Limites et contraintes 

Limites système 

Maximum 4 joueurs par partie. Maximum 1000 entités simultanées dans le monde. Taille maximale d'un paquet : 1200 octets. Fréquence de mise à jour serveur : 30 à 60 fois par seconde. Timeout de connexion : 30 secondes sans message. Intervalle de PING : 5 secondes en l'absence d'autre trafic. 

Ports réseau 

Port UDP principal : 4242 (configurable via fichier de configuration). Un port TCP optionnel 4243 peut être utilisé pour des fonctionnalités spécifiques (chat, lobby) mais doit être justifié.
>>>>>>> 12e6950783e15b61c804616b0cc2d902e296bb31
