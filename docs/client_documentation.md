# Documentation Client R-Type

## Présentation

Le client R-Type est l'interface utilisateur du jeu, développée en C++ avec SFML. Il gère l'affichage graphique, les entrées utilisateur et la communication réseau avec le serveur.

## Structure du dossier client

client/
├── CMakeLists.txt        # Configuration de build pour le client
├── README.md             # Documentation du client
├── include/              # Fichiers d'en-tête (.hpp)
│   ├── AudioManager.hpp  # Gestion des sons et musiques
│   ├── Error.hpp         # Gestion des erreurs
│   ├── GuiApp.hpp        # Application principale avec SFML
│   ├── HUD.hpp           # Interface utilisateur en jeu
│   ├── InputManager.hpp  # Gestion des entrées utilisateur
│   ├── Network.hpp       # Communication réseau UDP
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

- **Rendu graphique** : Affichage des sprites, animations et effets visuels via SFML
- **Audio** : Gestion des effets sonores et musiques de fond
- **Réseau** : Communication UDP avec le serveur pour recevoir l'état du jeu
- **Entrées** : Capture et traitement des entrées clavier/souris
- **Snapshots** : Réception et interprétation des données de jeu (positions, états)
- **Simulation locale** : Mode de test sans serveur pour le développement

## Compilation et exécution

### Prérequis
- CMake ≥ 3.22
- Conan v2
- Compilateur C++ compatible

### Installation des dépendances
bash
conan install . --output-folder=build --build=missing -s compiler.cppstd=20
```

### Compilation
```bash
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build --target r-type_client --config Release -j
```

### Exécution
```bash
./build/bin/r-type_client 8080
```

## Contrôles en jeu

- **Q,D,Z,S,Space** : Déplacement du vaisseau
- **T** : Tir
- **1** : Afficher/masquer les joueurs
- **2** : Afficher/masquer les ennemis
- **3** : Afficher/masquer les projectiles
- **4** : Afficher/masquer les power-ups
- **Échap** : Quitter le jeu

## Architecture technique

### Composants principaux

#### GuiApp
La classe principale qui gère la boucle de jeu, le rendu et la logique client.
- Initialise la fenêtre SFML et les ressources
- Gère la boucle principale (events, update, render)
- Traite les snapshots reçus du serveur
- Coordonne les différents systèmes (audio, input, réseau)

#### Network
Gère la communication réseau avec le serveur.
- Établit et maintient la connexion UDP
- Envoie les inputs du joueur
- Reçoit les snapshots du serveur
- Gère les timeouts et reconnexions

#### SnapshotParser
Analyse les données binaires reçues du serveur.
- Désérialise les snapshots binaires
- Convertit les données en structures utilisables
- Vérifie l'intégrité des données

#### SpriteAnimation
Gère l'animation des sprites dans le jeu.
- Charge et gère les spritesheets
- Anime les sprites selon leur état
- Optimise le rendu des animations

## Mode simulation

Le client intègre un mode de simulation locale pour faciliter le développement :

```cpp
// Dans GuiApp.cpp
void GuiApp::injectFakeSnapshot() {
    // Crée un snapshot fictif avec des entités de test
    GameSnapshot snapshot;
    // ... configuration du snapshot ...
    processSnapshot(snapshot);
}
```

Pour activer la simulation automatique :
```cpp
// Dans GuiApp.cpp
bool simulateSnapshots = true; // Active l'animation automatique
```

## Outils de développement

### send_snapshot
Un utilitaire pour tester le client sans serveur :
```bash
g++ -std=c++17 tools/send_snapshot.cpp -o build/send_snapshot
./build/send_snapshot 127.0.0.1 8080
```

Cet outil envoie un snapshot prédéfini au client pour tester l'affichage et le parsing.

## Format des snapshots

Les snapshots utilisent un format binaire structuré :
- **En-tête** : tick (uint32), timestamp (uint64), scroll_position (float), current_wave (uint32)
- **Entités** : Chaque type d'entité est précédé par un compteur (uint32) suivi des structures POD

Exemple de structure pour un joueur :
```cpp
struct PlayerSnapshot {
    uint32_t id;
    float x;
    float y;
    float rotation;
    uint32_t health;
    uint32_t score;
    uint32_t state;
};
```

## Dépannage

### Problèmes courants

- **Erreurs SFML** : Vérifier l'installation des dépendances via Conan
- **Problèmes de build** : S'assurer que le build_type CMake correspond à celui de Conan
- **Erreurs réseau** : Vérifier que le port spécifié est disponible

### Solutions

- **SFML/*.hpp file not found** :
  - Exécuter `conan install . --output-folder=build --build=missing` depuis la racine
  - Reconfigurer CMake avec le bon build_type

- **CMake cherchant xorg / libudev sur macOS** :
  - Le CMakeLists principal est conditionnel et ne cherche ces paquets que sur Linux
  - Vérifier que CMake a bien été relancé après modification

## Contribuer au développement

### Modifier la simulation
- Pour changer le snapshot initial, éditer `injectFakeSnapshot()` dans `client/src/GuiApp.cpp`
- Pour animer davantage (ex: ennemis qui tirent), modifier `updateFakeSimulation(dt)`

### Ajouter de nouveaux types d'entités
1. Définir la structure dans `SnapshotStruct.hpp`
2. Mettre à jour le parser dans `SnapshotParser.cpp`
3. Ajouter le rendu dans `GuiApp.cpp`
4. Créer les sprites et animations nécessaires


Pour plus d'informations, consultez la documentation complète du projet dans le dossier `docs/`.