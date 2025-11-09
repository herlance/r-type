                              R-Type Client

 Présentation
Le client R-Type est l'interface utilisateur du jeu R-Type, un shoot'em up spatial classique. Développé en C++20 avec SFML, il gère l'affichage graphique, les entrées utilisateur et la communication réseau avec le serveur.

Prérequis
- CMake ≥ 3.22
- Conan v2
- Compilateur C++20 compatible (gcc 11+, clang 12+, MSVC 2022)
- Dépendances : SFML, asio, spdlog (gérées par Conan)

Installation

Dépendances

Depuis la racine du projet
conan install . --output-folder=build --build=missing -s compiler.cppstd=20

Compilation

cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build --target r-type_client --config Release -j


Exécution
./build/bin/r-type_client 8080

Le client se connectera au serveur sur le port spécifié.

Tests réseau
Un utilitaire est disponible pour tester le client sans serveur :

Compilation
g++ -std=c++17 tools/send_snapshot.cpp -o build/send_snapshot
 Envoi d'un snapshot de test
./build/send_snapshot 127.0.0.1 8080


Structure du code
- `src/main.cpp` : Point d'entrée du programme
- `src/GuiApp.cpp` : Boucle principale et logique du jeu
- `src/Network.cpp` : Communication réseau
- `src/SnapshotParser.cpp` : Analyse des données du serveur
- `include/*.hpp` : Fichiers d'en-tête correspondants

Dépannage
-Erreur SFML/*.hpp not found : Vérifiez l'installation des dépendances via Conan
-Problèmes de build_type : Assurez-vous que le build_type CMake correspond à celui de Conan
