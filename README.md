# R-Type

Jeu de tir multijoueur de référence inspiré du classique R-Type. Le code source est divisé entre un moteur réutilisable (ECS, réseau, aides à la sérialisation) et des couches de gameplay pour le serveur et les clients.
---

## Aperçu

- Langage : C++20
- Système de compilation : CMake
- Gestionnaire de paquets : Conan 2.x
- Graphiques : SFML (client)
- Réseau : Pile UDP basée sur ASIO avec protocole personnalisé
- Architecture principale : Entity Component System (ECS)

---

## Fonctionnalités

- Serveur officiel** simulant le jeu avec un pas de temps fixe et diffusant des instantanés du monde.
- Plateforme de matchmaking** pour le suivi des salles/sessions et la découverte des joueurs.
- Client graphique** restituant l'état du jeu et transmettant les commandes des joueurs.
- Moteur réutilisable** fournissant le registre ECS, les systèmes (mouvements, collisions, IA, audio, etc.) et les utilitaires réseau.
- Chaîne d'outils multiplateforme** via Conan + CMake avec prise en charge du packaging via CPack.

---

## Prérequis

- CMake 3.22+
- Conan 2.x
- Compilateur C++20 (GCC ≥ 11, Clang ≥ 12 ou MSVC 2022)
- Git et Python (recommandés pour les scripts pratiques)
---

## Installer les dépendances (Conan)

Depuis la racine du dépôt :
```bash
conan install . --output-folder=build --build=missing -s compiler.cppstd=20
```

Cela génère `build/conan_toolchain.cmake`, qui est requis lors de l'étape de configuration de CMake.

---

## Configurer et construire (CMake)

```bash
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug -j
```
Les exécutables sont créés dans :

```
build/bin/r-type_server
build/bin/r-type_client
```

Passez `-DCMAKE_BUILD_TYPE=Release` pour produire une version optimisée.

---

## Run

```bash
# Start the authoritative UDP server
./build/bin/r-type_server <udp_port>

# Launch the graphical client (connects to localhost by default)
./build/bin/r-type_client
```

Ajustez les variables de configuration ou d’environnement si vous devez cibler un autre hôte ou port.

---

## Tests

```bash
cd build
ctest --output-on-failure
```

---

## Conditionnement

```bash
cmake --build build --target package
```

L'archive résultante dans «build/» regroupe les exécutables à l'aide de la configuration CPack.

---

## Présentation de l'architecture

- `engine/` fournit le registre, les composants et les systèmes ECS. Le code de jeu interagit avec le moteur via des abstractions telles que `GameEngine` et `EntitySnapshot`.
- `server/` héberge le `GameState` faisant autorité, le hub de matchmaking, la sérialisation du protocole et les rappels réseau.
- `client/` contient le client graphique SFML et la gestion des entrées.
- `docs/` stocke les spécifications du protocole et les notes de conception.

La logique de jeu est découplée des problèmes de réseau et de rendu de bas niveau en s'appuyant sur le module moteur. Le serveur utilise les systèmes ECS pour simuler les entités, tandis que le hub coordonne les sessions et les salles.

---

## Disposition du référentiel

```
.
├── CMakeLists.txt
├── conanfile.txt
├── engine/
│   ├── include/
│   └── src/
├── server/
│   ├── include/
│   └── src/
├── client/
│   ├── include/
│   └── src/
├── docs/
├── build/            # Arbre de construction généré
└── ressources/       # Ressources du jeu (sprites, sons, etc.)
```

Pour plus de détails, consultez la documentation sous « docs/ » et les commentaires en ligne dans les fichiers sources.
---
