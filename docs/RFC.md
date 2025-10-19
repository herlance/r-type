<Esc>
:wq# RFC – Protocole réseau R-Type

## 1. Introduction
Ce document décrit le protocole de communication entre le client et le serveur du jeu R-Type. Il définit les types de messages, le format des paquets, et les séquences d’échange.

## 2. Types de messages

```cpp
enum class MessageType : uint8_t {
	CONNECT,        // Demande de connexion d’un client
	ACK,            // Accusé de réception
	DISCONNECT,     // Déconnexion
	SNAPSHOT,       // État du jeu (envoyé régulièrement)
	ACTION,         // Action du joueur (tir, déplacement, etc.)
	ERROR           // Message d’erreur
	// ... autres types selon le projet
};
```

## 3. Format des paquets

Chaque message est structuré ainsi :

```cpp
struct Message {
	MessageType type;      // Type du message
	uint16_t length;       // Taille du payload
	uint8_t payload[];     // Données spécifiques au type
};
```

- Le champ `type` indique la nature du message.
- Le champ `length` précise la taille des données.
- Le champ `payload` contient les données (ex : positions, actions, etc.).

## 4. Spécification des principaux messages

### CONNECT
- Envoyé par le client au serveur pour demander une connexion.
- Payload : identifiant du joueur, version du protocole.

### ACK
- Réponse du serveur à une demande de connexion ou d’action.
- Payload : code de succès ou d’erreur.

### SNAPSHOT
- Envoyé par le serveur à tous les clients pour synchroniser l’état du jeu.
- Payload : liste des entités, positions, états.

### ACTION
- Envoyé par le client pour indiquer une action (tir, déplacement).
- Payload : type d’action, paramètres.

### ERROR
- Indique une erreur de protocole ou d’exécution.
- Payload : code d’erreur, message.

## 5. Séquence d’échange typique

1. Le client envoie un message CONNECT.
2. Le serveur répond par ACK.
3. Le serveur envoie régulièrement des SNAPSHOT.
4. Le client envoie des ACTION selon les entrées utilisateur.
5. Le serveur peut envoyer ERROR en cas de problème.

## 6. Gestion des erreurs

- Tout message mal formé ou non reconnu doit entraîner l’envoi d’un message ERROR.
- Les codes d’erreur sont définis dans une table (à compléter selon le projet).

## 7. Évolutions

Toute modification du protocole doit être documentée dans ce fichier RFC et synchronisée avec le code source.
