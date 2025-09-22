R-Type 

Description 

Clone réseau du jeu R-Type, développé en C++. Le projet comporte : 

    Un serveur multithreadé qui gère la logique du jeu. 

    Un client graphique qui se connecte via UDP. 

Dépendances 

    CMake ≥ 3.16 

    g++ ou clang (Linux) / MSVC (Windows) 

    (optionnel) SFML ou Raylib pour le rendu 

Compilation 

mkdir build && cd build 
cmake .. 
cmake --build . 

./r-type_server [port] 

./r-type_client [ip] [port] 

R-Type/ 

├─ src/ 

├─ include/ 

├─ docs/ 

│   ├─ protocol.md 

│   └─ server_architecture.md 

└─ CMakeLists.txt 