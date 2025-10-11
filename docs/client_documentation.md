# Documentation Client R-Type

## Présentation

Le client R-Type est l'interface utilisateur du jeu R-Type, un shoot'em up spatial classique. Développé en C++ avec SFML, il gère l'affichage graphique, les entrées utilisateur, les animations et la communication réseau avec le serveur. Cette documentation détaille l'architecture, l'implémentation et l'utilisation du client.

## Structure du dossier client

```
client/
├── CMakeLists.txt        # Configuration de build pour le client
├── README.md             # Documentation rapide du client
├── include/              # Fichiers d'en-tête (.hpp)
│   ├── AudioManager.hpp  # Gestion des sons et musiques
│   ├── Error.hpp         # Gestion des erreurs et exceptions
│   ├── GuiApp.hpp        # Application principale avec SFML
│   ├── HUD.hpp           # Interface utilisateur en jeu (score, vie, etc.)
│   ├── InputManager.hpp  # Gestion des entrées utilisateur
│   ├── Network.hpp       # Communication réseau UDP
│   ├── SnapshotParser.hpp# Analyse des données reçues
│   ├── SnapshotStruct.hpp# Structures de données pour les snapshots
│   ├── SpriteAnimation.hpp# Animation des sprites
│   └── Window.hpp        # Gestion de la fenêtre SFML
└── src/                  # Fichiers source (.cpp)
    ├── AudioManager.cpp  # Implémentation de la gestion audio
    ├── GuiApp.cpp        # Boucle principale du jeu
    ├── HUD.cpp           # Affichage des informations en jeu
    ├── InputManager.cpp  # Traitement des entrées
    ├── Network.cpp       # Implémentation réseau
    ├── SnapshotParser.cpp# Analyse des données reçues du serveur
    ├── SpriteAnimation.cpp# Gestion des animations
    ├── Window.cpp        # Gestion de la fenêtre
    └── main.cpp          # Point d'entrée du programme
```

## Fonctionnalités principales

### Rendu graphique
- Moteur de rendu basé sur SFML Graphics
- Support des spritesheets et animations
- Gestion des calques de rendu (arrière-plan, entités, HUD)
- Effets visuels (explosions, particules, etc.)
- Optimisation du rendu avec view culling

### Audio
- Système audio complet avec SFML Audio
- Gestion des effets sonores (tirs, explosions, power-ups)
- Musiques de fond avec transitions
- Mixage audio et contrôle du volume

### Réseau
- Communication UDP non bloquante avec le serveur
- Protocole binaire optimisé pour les jeux temps réel
- Gestion des pertes de paquets et latence
- Synchronisation d'état via snapshots

### Entrées
- Capture et traitement des entrées clavier/souris
- Configuration des contrôles
- Gestion des événements SFML
- Envoi des inputs au serveur

### Snapshots
- Réception et désérialisation des snapshots
- Interpolation entre états pour fluidité visuelle
- Structures de données optimisées pour le jeu
- Gestion des entités (joueurs, ennemis, projectiles, power-ups)

### Simulation locale
- Mode de développement sans serveur
- Génération de snapshots fictifs
- Animation automatique des entités
- Outils de débogage visuel

## Compilation et exécution

### Prérequis
- CMake ≥ 3.22
- Conan v2
- Compilateur C++20 compatible (gcc 11+, clang 12+, MSVC 2022)
- Dépendances : SFML, asio, spdlog (gérées par Conan)

### Installation des dépendances
```bash
# Depuis la racine du projet
conan install . --output-folder=build --build=missing -s compiler.cppstd=20
```

### Compilation
```bash
# Configuration
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Release

# Compilation du client uniquement
cmake --build build --target r-type_client --config Release -j
```

### Exécution
```bash
./build/bin/r-type_client 8080
```
Le client se connectera au serveur sur le port spécifié (ici 8080).

## Contrôles en jeu

### Contrôles de base
- **Flèches directionnelles** : Déplacement du vaisseau
- **Espace** : Tir
- **Échap** : Quitter le jeu

### Contrôles de développement
- **1** : Afficher/masquer les joueurs
- **2** : Afficher/masquer les ennemis
- **3** : Afficher/masquer les projectiles
- **4** : Afficher/masquer les power-ups
- **F1** : Afficher/masquer les informations de débogage
- **F2** : Activer/désactiver la simulation locale
- **F3** : Réinjecter un snapshot fictif

## Architecture technique

### Flux d'exécution
1. **Initialisation** (`main.cpp`)
   - Parsing des arguments de ligne de commande
   - Création de l'instance GuiApp
   - Configuration de la connexion réseau

2. **Boucle principale** (`GuiApp::run()`)
   - Gestion des événements SFML
   - Mise à jour de l'état du jeu
   - Réception et traitement des snapshots
   - Rendu des entités et de l'interface
   - Gestion audio

3. **Communication réseau** (`Network::update()`)
   - Envoi des inputs du joueur au serveur
   - Réception des snapshots du serveur
   - Gestion des timeouts et reconnexions

4. **Traitement des snapshots** (`SnapshotParser::parse()`)
   - Désérialisation des données binaires
   - Mise à jour des entités du jeu
   - Déclenchement des événements associés

### Composants principaux

#### GuiApp
La classe principale qui gère la boucle de jeu, le rendu et la logique client.
```cpp
class GuiApp {
public:
    GuiApp(const std::string& serverPort);
    ~GuiApp();
    
    void run();
    
private:
    void processEvents();
    void update(float deltaTime);
    void render();
    void processSnapshot(const GameSnapshot& snapshot);
    void injectFakeSnapshot();
    void updateFakeSimulation(float deltaTime);
    
    // Membres...
};
```

Responsabilités :
- Initialisation de la fenêtre SFML et des ressources
- Gestion de la boucle principale (events, update, render)
- Traitement des snapshots reçus du serveur
- Coordination des différents systèmes (audio, input, réseau)

#### Network
Gère la communication réseau avec le serveur.
```cpp
class Network {
public:
    Network(const std::string& serverPort);
    ~Network();
    
    void update();
    void sendInput(const PlayerInput& input);
    bool hasNewSnapshot() const;
    GameSnapshot getLatestSnapshot();
    
private:
    void receiveSnapshots();
    void handleTimeout();
    
    // Membres...
};
```

Responsabilités :
- Établissement et maintien de la connexion UDP
- Envoi des inputs du joueur
- Réception des snapshots du serveur
- Gestion des timeouts et reconnexions

#### SnapshotParser
Analyse les données binaires reçues du serveur.
```cpp
class SnapshotParser {
public:
    static GameSnapshot parse(const std::vector<uint8_t>& buffer);
    static std::vector<uint8_t> serialize(const GameSnapshot& snapshot);
    
private:
    static PlayerSnapshot parsePlayer(const uint8_t* data, size_t& offset);
    static EnemySnapshot parseEnemy(const uint8_t* data, size_t& offset);
    static ProjectileSnapshot parseProjectile(const uint8_t* data, size_t& offset);
    static PowerUpSnapshot parsePowerUp(const uint8_t* data, size_t& offset);
};
```

Responsabilités :
- Désérialisation des snapshots binaires
- Conversion des données en structures utilisables
- Vérification de l'intégrité des données

#### SpriteAnimation
Gère l'animation des sprites dans le jeu.
```cpp
class SpriteAnimation {
public:
    SpriteAnimation(const std::string& texturePath, int frameWidth, int frameHeight);
    
    void update(float deltaTime);
    void setAnimation(int row, int frameCount, float frameDuration);
    void draw(sf::RenderWindow& window, float x, float y, float rotation = 0.0f);
    
private:
    sf::Texture texture;
    sf::Sprite sprite;
    int currentFrame;
    int frameCount;
    int frameWidth;
    int frameHeight;
    int row;
    float frameDuration;
    float elapsedTime;
};
```

Responsabilités :
- Chargement et gestion des spritesheets
- Animation des sprites selon leur état
- Optimisation du rendu des animations

## Mode simulation

Le client intègre un mode de simulation locale pour faciliter le développement sans serveur :

```cpp
// Dans GuiApp.cpp
void GuiApp::injectFakeSnapshot() {
    GameSnapshot snapshot;
    
    // Création d'un joueur fictif
    PlayerSnapshot player;
    player.id = 1;
    player.x = 100.0f;
    player.y = 300.0f;
    player.rotation = 0.0f;
    player.health = 100;
    player.score = 0;
    player.state = 0;
    snapshot.players.push_back(player);
    
    // Création d'ennemis fictifs
    for (int i = 0; i < 5; ++i) {
        EnemySnapshot enemy;
        enemy.id = 100 + i;
        enemy.x = 600.0f + i * 100.0f;
        enemy.y = 200.0f + (i % 3) * 100.0f;
        enemy.rotation = 180.0f;
        enemy.health = 50;
        enemy.type = i % 3;
        enemy.state = 0;
        snapshot.enemies.push_back(enemy);
    }
    
    // Création de projectiles fictifs
    for (int i = 0; i < 3; ++i) {
        ProjectileSnapshot projectile;
        projectile.id = 200 + i;
        projectile.x = 200.0f + i * 150.0f;
        projectile.y = 300.0f;
        projectile.rotation = 0.0f;
        projectile.type = 0;
        projectile.ownerId = 1;
        snapshot.projectiles.push_back(projectile);
    }
    
    // Création d'un power-up fictif
    PowerUpSnapshot powerUp;
    powerUp.id = 300;
    powerUp.x = 400.0f;
    powerUp.y = 400.0f;
    powerUp.type = 0;
    snapshot.powerUps.push_back(powerUp);
    
    // Traitement du snapshot
    processSnapshot(snapshot);
}
```

Pour activer la simulation automatique :
```cpp
// Dans GuiApp.cpp
bool simulateSnapshots = true; // Active l'animation automatique des entités

void GuiApp::updateFakeSimulation(float deltaTime) {
    if (!simulateSnapshots) return;
    
    // Animation des entités
    for (auto& enemy : currentSnapshot.enemies) {
        enemy.x -= 100.0f * deltaTime; // Déplacement vers la gauche
    }
    
    for (auto& projectile : currentSnapshot.projectiles) {
        projectile.x += 300.0f * deltaTime; // Déplacement vers la droite
    }
    
    // Suppression des entités hors écran
    // ...
    
    // Ajout aléatoire de nouveaux ennemis
    // ...
}
```

## Outils de développement

### send_snapshot
Un utilitaire pour tester le client sans serveur :
```bash
# Compilation
g++ -std=c++17 tools/send_snapshot.cpp -o build/send_snapshot

# Envoi d'un snapshot de test
./build/send_snapshot 127.0.0.1 8080
```

Code source simplifié :
```cpp
// tools/send_snapshot.cpp
#include <iostream>
#include <vector>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <ip> <port>\n";
        return 1;
    }
    
    // Création du socket UDP
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        std::cerr << "Erreur création socket\n";
        return 1;
    }
    
    // Configuration de l'adresse de destination
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(std::stoi(argv[2]));
    inet_pton(AF_INET, argv[1], &servaddr.sin_addr);
    
    // Création d'un snapshot de test
    std::vector<uint8_t> buffer;
    
    // En-tête (tick, timestamp, scroll_position, wave)
    uint32_t tick = 1234;
    uint64_t timestamp = 123456789;
    float scroll = 0.5f;
    uint32_t wave = 3;
    
    // Ajout des données à la buffer
    buffer.resize(sizeof(tick) + sizeof(timestamp) + sizeof(scroll) + sizeof(wave));
    memcpy(buffer.data(), &tick, sizeof(tick));
    memcpy(buffer.data() + sizeof(tick), &timestamp, sizeof(timestamp));
    memcpy(buffer.data() + sizeof(tick) + sizeof(timestamp), &scroll, sizeof(scroll));
    memcpy(buffer.data() + sizeof(tick) + sizeof(timestamp) + sizeof(scroll), &wave, sizeof(wave));
    
    // Envoi du snapshot
    sendto(sockfd, buffer.data(), buffer.size(), 0, 
           (struct sockaddr*)&servaddr, sizeof(servaddr));
    
    std::cout << "Snapshot envoyé à " << argv[1] << ":" << argv[2] << "\n";
    
    close(sockfd);
    return 0;
}
```

## Format des snapshots

Les snapshots utilisent un format binaire structuré pour optimiser la taille des paquets réseau :

### En-tête
- **tick** (uint32_t) : Numéro de séquence du snapshot
- **timestamp** (uint64_t) : Horodatage du snapshot
- **scroll_position** (float) : Position de défilement du niveau
- **current_wave** (uint32_t) : Vague d'ennemis actuelle

### Corps
Chaque section commence par un compteur (uint32_t) suivi des structures POD :

#### PlayerSnapshot
```cpp
struct PlayerSnapshot {
    uint32_t id;        // Identifiant unique du joueur
    float x;            // Position X
    float y;            // Position Y
    float rotation;     // Rotation en degrés
    uint32_t health;    // Points de vie
    uint32_t score;     // Score du joueur
    uint32_t state;     // État (0=normal, 1=invincible, 2=mort)
};
```

#### EnemySnapshot
```cpp
struct EnemySnapshot {
    uint32_t id;        // Identifiant unique de l'ennemi
    float x;            // Position X
    float y;            // Position Y
    float rotation;     // Rotation en degrés
    uint32_t health;    // Points de vie
    uint32_t type;      // Type d'ennemi (0=normal, 1=boss, etc.)
    uint32_t state;     // État (0=normal, 1=attaque, 2=mort)
};
```

#### ProjectileSnapshot
```cpp
struct ProjectileSnapshot {
    uint32_t id;        // Identifiant unique du projectile
    float x;            // Position X
    float y;            // Position Y
    float rotation;     // Rotation en degrés
    uint32_t type;      // Type de projectile (0=normal, 1=laser, etc.)
    uint32_t ownerId;   // ID du propriétaire (joueur ou ennemi)
};
```

#### PowerUpSnapshot
```cpp
struct PowerUpSnapshot {
    uint32_t id;        // Identifiant unique du power-up
    float x;            // Position X
    float y;            // Position Y
    uint32_t type;      // Type de power-up (0=vie, 1=bouclier, etc.)
};
```

### Exemple de désérialisation
```cpp
GameSnapshot SnapshotParser::parse(const std::vector<uint8_t>& buffer) {
    GameSnapshot snapshot;
    size_t offset = 0;
    
    // Lecture de l'en-tête
    memcpy(&snapshot.tick, buffer.data() + offset, sizeof(uint32_t));
    offset += sizeof(uint32_t);
    
    memcpy(&snapshot.timestamp, buffer.data() + offset, sizeof(uint64_t));
    offset += sizeof(uint64_t);
    
    memcpy(&snapshot.scrollPosition, buffer.data() + offset, sizeof(float));
    offset += sizeof(float);
    
    memcpy(&snapshot.currentWave, buffer.data() + offset, sizeof(uint32_t));
    offset += sizeof(uint32_t);
    
    // Lecture des joueurs
    uint32_t playerCount;
    memcpy(&playerCount, buffer.data() + offset, sizeof(uint32_t));
    offset += sizeof(uint32_t);
    
    for (uint32_t i = 0; i < playerCount; ++i) {
        snapshot.players.push_back(parsePlayer(buffer.data(), offset));
    }
    
    // Lecture des ennemis, projectiles et power-ups...
    // ...
    
    return snapshot;
}
```

## Dépannage

### Problèmes courants

#### Erreurs de compilation
- **SFML/*.hpp file not found** :
  - Vérifier que Conan a bien installé les dépendances
  - Exécuter `conan install . --output-folder=build --build=missing` depuis la racine
  - Reconfigurer CMake avec le bon build_type

- **CMake cherchant xorg / libudev sur macOS** :
  - Le CMakeLists principal est conditionnel et ne cherche ces paquets que sur Linux
  - Vérifier que CMake a bien été relancé après modification

#### Erreurs d'exécution
- **Impossible de se connecter au serveur** :
  - Vérifier que le serveur est en cours d'exécution
  - Vérifier que le port spécifié est correct et disponible
  - Vérifier les règles de pare-feu

- **Textures ou sons manquants** :
  - Vérifier que les assets sont présents dans le répertoire correct
  - Vérifier les chemins d'accès dans le code

- **Performances faibles** :
  - Activer les optimisations de compilation (Release)
  - Réduire la résolution ou les effets visuels
  - Vérifier la présence de fuites mémoire

### Solutions avancées

#### Débogage réseau
Pour déboguer les problèmes réseau, utilisez l'outil Wireshark pour capturer et analyser les paquets UDP :
```bash
# Capture des paquets sur le port 8080
sudo tcpdump -i any -n udp port 8080 -X
```

#### Profilage des performances
Pour identifier les goulots d'étranglement :
```bash
# Compilation avec symboles de débogage
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=RelWithDebInfo

# Profilage avec perf (Linux)
perf record -g ./build/bin/r-type_client 8080
perf report
```

## Contribuer au développement

### Modifier la simulation
- Pour changer le snapshot initial, éditer `injectFakeSnapshot()` dans `client/src/GuiApp.cpp`
- Pour animer davantage (ex: ennemis qui tirent), modifier `updateFakeSimulation(dt)`

### Ajouter de nouveaux types d'entités
1. Définir la structure dans `SnapshotStruct.hpp`
2. Mettre à jour le parser dans `SnapshotParser.cpp`
3. Ajouter le rendu dans `GuiApp.cpp`
4. Créer les sprites et animations nécessaires

### Bonnes pratiques
- Suivre le style de code existant
- Documenter les nouvelles fonctionnalités
- Écrire des tests unitaires
- Optimiser les performances critiques

## Ressources additionnelles

### Documentation SFML
- [Site officiel SFML](https://www.sfml-dev.org/documentation/2.5.1/)
- [Tutoriels SFML](https://www.sfml-dev.org/tutorials/2.5/)

### Outils recommandés
- Visual Studio Code avec extensions C++
- CMake Tools
- Valgrind (Linux) pour la détection de fuites mémoire
- GDB/LLDB pour le débogage

### Références
- [Protocole réseau pour jeux temps réel](https://gafferongames.com/post/udp_vs_tcp/)
- [Techniques d'interpolation pour jeux en ligne](https://www.gabrielgambetta.com/client-server-game-architecture.html)