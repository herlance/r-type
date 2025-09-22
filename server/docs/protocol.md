### 0x01 - HELLO
- Émetteur : Client
- Récepteur : Serveur
- Utilité : Demander à rejoindre la partie.

Champs :
| Nom        | Type     | Taille |
|------------|----------|--------|
| playerName | string   | 16 o   |
| version    | uint8    | 1 o    |

### 0x02 - HELLO-ACK
- Émetteur : Serveur
- Réception : Client
- Utilité : Confirmer la connexion et attribuer un playerId

Champs:
| Nom        | Type     | Taille |
|------------|----------|--------|
| status     | uint8    | 1 o    |
| playerId   | uint8    | 1 o    |


### 0x03 - INPUT
- Émetteur : Client
- Réception : Serveur
- Utilité : Transmettre les actions du joueur(direction, tir, etc)

Champs:
| Nom        | Type     | Taille |
|------------|----------|--------|
| playerId   | uint8    | 1 o    |
| shoot      | uint8    | 1 o    |
| dx         | uint8    | 1 o    |
| dy         | uint8    | 1 o    |

### 0x04 - SNAPSHOT
- Émetteur : Serveur
- Réception : Clients
- Utilité : Envoyer l'état complet du monde(positions, scores, ennemis)

Champs :

| Nom	      | Type	| Taille |
|-------------|---------|--------|
| entityCount |	uint8	| 1 o    |
| entities[n] |	struct	| n×6 o  |

Structure d’une entité :

| Nom	    | Type	| Taille |
|-----------|-------|------- |
| entityId	| uint8	| 1 o    |
| x	        | int16	| 2 o    |
| y	        | int16	| 2 o    |
| state	    | uint8	| 1 o    |

### 0x05 - DISCONNECT
- Émetteur : Client
- Réception : Serveur
- Utilité : Annoncer qu'on quitte ou informer qu'un client est parti

Champs:
| Nom        | Type     | Taille |
|------------|----------|--------|
| playerId   | uint8    | 1 o    |