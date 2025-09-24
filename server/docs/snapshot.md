# Game Snapshot System Documentation

## Overview

Le système de snapshot est un mécanisme de synchronisation réseau qui permet au serveur de transmettre l'état complet du jeu aux clients connectés. Ce système est essentiel pour maintenir la cohérence entre le serveur (autorité) et les clients dans un environnement réseau.

## Architecture

### GameSnapshot Structure

La structure `GameSnapshot` représente l'état complet du jeu à un instant donné :

```cpp
struct GameSnapshot {
    std::vector<EntitySnapshot> entities;           // Toutes les entités actives
    std::unordered_map<int, int> playerScores;      // Scores des joueurs par client ID
    std::unordered_map<int, int> playerLives;       // Vies des joueurs par client ID
    int gameState;                                  // État du jeu (0=running, 1=game_over, 2=victory)
    float gameTime;                                 // Temps de jeu écoulé
};
```

### EntitySnapshot Structure

La structure `EntitySnapshot` contient toutes les données nécessaires pour synchroniser une entité :

```cpp
struct EntitySnapshot {
    int id;         // Identifiant unique de l'entité
    int type;       // Type d'entité (0=player, 1=enemy, 2=bullet, 3=bonus)
    float x, y;     // Position de l'entité
    int health;     // Santé actuelle
    int spriteId;   // Identifiant du sprite pour le rendu
    bool visible;   // Visibilité de l'entité
};
```

## Types d'entités

### 0 - Player (Joueur)
- **Position** : Contrôlée par les inputs du joueur
- **Santé** : Représentée par les vies restantes
- **Sprite** : ID 1 (vaisseau du joueur)
- **Comportement** : Réagit aux inputs réseau

### 1 - Enemy (Ennemi)
- **Position** : Mouvement automatique (gauche vers droite)
- **Santé** : Points de vie (généralement 1)
- **Sprite** : ID 2 (ennemi)
- **Comportement** : Mouvement horizontal constant

### 2 - Bullet (Projectile)
- **Position** : Trajectoire rectiligne
- **Santé** : Toujours 1 (détruit à l'impact)
- **Sprite** : ID 3 (projectile)
- **Comportement** : Durée de vie limitée (5 secondes)

### 3 - Bonus (Power-up)
- **Position** : Mouvement vertical descendant
- **Santé** : Toujours 1 (collecté par le joueur)
- **Sprite** : ID 4+ (dépend du type de bonus)
- **Comportement** : Effets spéciaux sur le joueur

## Cycle de vie du snapshot

### 1. Construction
```cpp
GameSnapshot GameState::buildSnapshot() const {
    // Création d'un nouveau snapshot
    GameSnapshot snapshot;

    // Ajout du temps et état du jeu
    snapshot.gameTime = gameTime;
    snapshot.gameState = gameState;

    // Ajout de toutes les entités actives
    for each entity in entities:
        if entity.active:
            EntitySnapshot entitySnap = createEntitySnapshot(entity);
            snapshot.entities.push_back(entitySnap);

    // Ajout des scores et vies des joueurs
    for each player in players:
        snapshot.playerScores[player.clientId] = player.score;
        snapshot.playerLives[player.clientId] = player.lives;

    return snapshot;
}
```

### 2. Sérialisation
Le snapshot est converti en format réseau pour l'envoi aux clients :
- **Entités** : Liste séquentielle des entités actives
- **Scores** : Map clientId → score
- **Vies** : Map clientId → vies
- **État** : Entier représentant l'état global
- **Temps** : Flottant pour la synchronisation temporelle

### 3. Transmission
```cpp
void GameState::sendSnapshotToClients() {
    GameSnapshot snapshot = buildSnapshot();

    // Log pour debugging
    std::cout << "[GameState] Sending snapshot: "
              << snapshot.entities.size() << " entities, "
              << snapshot.playerScores.size() << " players" << std::endl;

    // TODO: Implémentation réseau
    // serialize(snapshot);
    // send_to_all_clients(snapshot_data);
}
```

## Optimisations

### Compression des données
- **Entités inactives** : Exclues du snapshot (gain de bande passante)
- **Données redondantes** : Éliminées par la structure optimisée
- **Différentiation** : Seules les entités modifiées sont envoyées (futur)

### Fréquence d'envoi
- **60 FPS** : Snapshots envoyés à chaque frame (16.67ms)
- **Delta encoding** : Uniquement les changements (planifié)
- **Priorisation** : Entités critiques envoyées en premier

## Gestion des erreurs

### Perte de paquets
- **Reconstruction** : Le client peut interpoler entre snapshots
- **Validation** : Vérification de l'intégrité des données reçues
- **Re-synchronisation** : Demande de snapshot complet si dérive détectée

### Latence réseau
- **Compensation** : Prédiction côté client
- **Correction** : Reconciliation avec l'état serveur
- **Bufferisation** : Lissage des transitions

## États du jeu

### 0 - Running (En cours)
```cpp
// Jeu normal en cours d'exécution
gameState = 0;
- Entités actives
- Scores mis à jour
- Collisions traitées
- Inputs acceptés
```

### 1 - Game Over
```cpp
// Tous les joueurs ont perdu leurs vies
gameState = 1;
- Plus d'entités joueur actives
- Affichage du score final
- Possibilité de recommencer
```

### 2 - Victory
```cpp
// Tous les ennemis ont été détruits
gameState = 2;
- Niveau terminé
- Progression vers le niveau suivant
- Bonus de score
```

## Considérations de sécurité

### Validation des données
- **Bornes** : Vérification des positions (0 à SCREEN_SIZE)
- **Types** : Validation des types d'entités
- **Intégrité** : Checksums pour détecter la corruption

### Rate limiting
- **Fréquence** : Limitation des snapshots par seconde
- **Taille** : Limitation de la taille des paquets
- **Clients** : Gestion des clients malveillants

## Extensions futures

### Snapshot différentiel
```cpp
// Envoi uniquement des entités modifiées
struct DeltaSnapshot {
    std::vector<EntityUpdate> updates;    // Entités modifiées
    std::vector<int> removed;             // Entités supprimées
    std::vector<EntitySnapshot> added;    // Nouvelles entités
};
```

### Compression
- **LZ4** : Compression rapide des snapshots
- **Quantization** : Réduction de la précision des flottants
- **Deduplication** : Élimination des données redondantes

### Historique
- **Buffer circulaire** : Conservation des snapshots récents
- **Rewind** : Possibilité de revenir en arrière
- **Replay** : Système de rediffusion

## Exemple d'utilisation

### Côté serveur
```cpp
// Dans la boucle principale
void Server::run() {
    while (running) {
        // 1. Traiter les inputs réseau
        processNetworkMessages();

        // 2. Mettre à jour le monde
        gameState.update(deltaTime);

        // 3. Envoyer l'état aux clients
        gameState.sendSnapshotToClients();

        // 4. Petite pause
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}
```

### Côté client
```cpp
// Réception et traitement du snapshot
void Client::onSnapshotReceived(const GameSnapshot& snapshot) {
    // 1. Mettre à jour les entités locales
    for (const auto& entitySnap : snapshot.entities) {
        updateLocalEntity(entitySnap);
    }

    // 2. Mettre à jour l'interface utilisateur
    updateUI(snapshot.playerScores, snapshot.playerLives);

    // 3. Gérer l'état du jeu
    if (snapshot.gameState == 1) {
        showGameOverScreen();
    }
}
```

## Métriques de performance

### Taille moyenne d'un snapshot
- **Entités** : 50-200 entités × 24 bytes = 1.2-4.8 KB
- **Scores** : 4 joueurs × 8 bytes = 32 bytes
- **Vies** : 4 joueurs × 8 bytes = 32 bytes
- **État** : 4 bytes
- **Temps** : 4 bytes
- **Total** : ~1.3-5 KB par snapshot

### Bande passante
- **60 FPS** : 78-300 KB/s par client
- **10 clients** : 780 KB/s - 3 MB/s
- **Optimisé** : 50-100 KB/s par client avec compression

## Conclusion

Le système de snapshot constitue l'épine dorsale de la synchronisation réseau du jeu R-Type. Il garantit que tous les clients voient le même état du jeu malgré les latences et les pertes de paquets réseau. Sa conception modulaire permet des extensions futures comme la compression, les snapshots différentiels, et l'historique pour les replays.