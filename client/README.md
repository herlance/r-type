# Client — Documentation minimale

Ce document explique comment construire, lancer et tester uniquement la partie *client* du projet R‑Type présent dans `client/`.

Il est fait pour les devs qui veulent rapidement itérer sur l'affichage, l'animation et le parsing des snapshots sans toucher au serveur.

## Prérequis
- CMake (≥ 3.22)
- Conan (v2 recommandé)
- Un compilateur C++20 (clang/gcc/msvc compatible)
- Les dépendances sont gérées par Conan (SFML, asio, spdlog, ...)

> Si tu as déjà exécuté l'installation globale des dépendances depuis la racine du repo (commande `conan install . --output-folder=build --build=missing`), tu peux sauter l'étape "Conan" ci‑dessous.

## Installer les dépendances (si nécessaire)
Depuis la racine du projet :

```bash
# depuis la racine du repo
conan install . --output-folder=build --build=missing -s compiler.cppstd=20
```

Cela génère `build/conan_toolchain.cmake` et les fichiers CMakeDeps dans `build/`.

## Configurer & builder le client seulement
Tu peux configurer le projet entier mais compiler uniquement le client :

```bash
# configurer (exemple Release — utile car les CMakeDeps ont été générés en Release par défaut)
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Release

# compiler uniquement le client
cmake --build build --target r-type_client --config Release -j
```

Pour un build complet (server + client) :

```bash
cmake --build build --config Release -j
```

Si tu veux du Debug :
- re-génère les CMakeDeps pour Debug en appelant `conan install` avec `-s build_type=Debug` ou l'équivalent selon ton profil, puis reconfigures CMake en Debug.

## Lancer le client
Les binaires sont dans `build/bin/` :

```bash
# exemple : client écoutant sur le port 8080 (le port est demandé au client pour l'adresse du serveur)
./build/bin/r-type_client 8080
```

Le client ouvre une fenêtre SFML et écoute en UDP (socket non bloquante). Il imprime aussi le port UDP local lié à la console :
```
Client UDP bound to local port: 58545
```

### Commandes clavier utiles dans le client
- `1` : toggle affichage joueurs
- `2` : toggle affichage ennemis
- `3` : toggle affichage projectiles
- `4` : toggle affichage powerups
- `Space` : ré-injecte un snapshot fictif (utile pour tests rapides)

## Tests réseau rapides (outil fourni)
Un petit utilitaire se trouve dans `tools/send_snapshot.cpp` qui sérialise un `GameSnapshot` compatible avec `SnapshotParser` et l'envoie en UDP.

Compiler l'outil :

```bash
# compile rapide (depuis la racine)
g++ -std=c++17 tools/send_snapshot.cpp -o build/send_snapshot
```

Envoyer un snapshot de test :

```bash
./build/send_snapshot 127.0.0.1 8080
```

Le client (s'il écoute sur 8080 ou si le serveur relaie) devrait logguer et afficher la snapshot.

> Note : l'outil utilise POSIX sockets. Sur Windows, adapte la compilation ou utilise le binaire fourni.

## Simulation intégrée (pratique pour debug visuel)
Le client contient une simulation locale :
- `injectFakeSnapshot()` : crée et injecte un `GameSnapshot` fictif (appelé au démarrage).
- `simulateSnapshots = true` : si activé, le client appelle `updateFakeSimulation(dt)` chaque frame pour animer projectiles/ennemis.

Tu peux modifier ces fonctions dans `client/src/GuiApp.cpp` pour ajuster la position/quantité d'entités à afficher.

## Fichiers importants côté client
- `client/src/GuiApp.cpp` / `client/include/GuiApp.hpp` : boucle principale, réception UDP, injection/simulation de snapshots, dessin.
- `client/include/SnapshotStruct.hpp` : structures POD des snapshots (PlayerSnapshot, EnemySnapshot, ProjectileSnapshot, PowerUpSnapshot, GameSnapshot).
- `client/src/SnapshotParser.cpp` / `client/include/SnapshotParser.hpp` : parseur binaire qui reconstruit un `GameSnapshot` depuis un buffer reçu.
- `client/include/SpriteAnimation.hpp` : utilitaire d'animation de spritesheet (ex. spritesheet 36 chargé par défaut).
- `client/src/AudioManager.cpp` : gestion audio (SFML audio)
- `tools/send_snapshot.cpp` : utilitaire local pour envoyer des snapshots UDP (tests rapides)

## Dépannage fréquent
- Erreur `SFML/*.hpp file not found` :
  - Assure‑toi d'avoir exécuté `conan install . --output-folder=build --build=missing` depuis la racine.
  - Reconfigurer CMake en même build_type que celui utilisé par Conan (ex: `-DCMAKE_BUILD_TYPE=Release`) ou regénérer CMakeDeps pour Debug.

- CMake cherchant `xorg` / `libudev` sur macOS : le CMakeLists principal a été rendu conditionnel et ne cherche ces paquets que sur Linux. Si tu vois encore cette erreur, vérifie que CMake a bien été relancé après modification.

## Ajouter la target CMake pour `tools/send_snapshot` (optionnel)
Si tu veux que `cmake --build` produise automatiquement `send_snapshot`, ajoute dans `tools/CMakeLists.txt` (ou `CMakeLists.txt` racine) un petit target :

```cmake
add_executable(send_snapshot tools/send_snapshot.cpp)
install(TARGETS send_snapshot RUNTIME DESTINATION bin)
```

Ensuite `cmake --build build --target send_snapshot` générera le binaire.

## Contribuer / modifier la simulation
- Pour changer le snapshot initial, édite `injectFakeSnapshot()` dans `client/src/GuiApp.cpp`.
- Pour animer davantage (ex: ennemis qui tirent), modifie `updateFakeSimulation(dt)`.

## Notes supplémentaires
- Le parser attend un format binaire strict : tick (uint32), timestamp (uint64), scroll_position (float), current_wave (uint32), puis vecteurs encodés comme `uint32 count` suivi des éléments POD.
- Pour automatiser des tests réseau, on peut transformer `tools/send_snapshot` en 'streamer' qui envoie N snapshots / seconde.

---

Si tu veux, je peux :
- générer automatiquement une target CMake `send_snapshot` ;
- ajouter un exemple de snapshot stream dans `tools/send_snapshot.cpp` (ex: envoie 20 snapshots sur 3s) ;
- ou écrire une doc plus complète (WIKI ou `docs/client.md`) avec captures d'écran.

Dis-moi lequel tu veux — je l'implémente ensuite. 
