Parfait 🔥 je vais te faire un **README.md minimaliste** avec toutes les commandes utiles pour build & run ton projet R-Type avec Conan + CMake. Tu pourras le mettre à la racine du repo (`r-type/README.md`).

---

# 📘 README.md (exemple)

````markdown
# R-Type

Projet R-Type (C++20) – Client & Serveur avec ECS, SFML, Asio.  
Build et dépendances gérées via **Conan** + **CMake**.

---

## ⚙️ Prérequis
- CMake ≥ 3.22
- Conan ≥ 2.x
- Un compilateur C++20 (g++ 11+, clang 12+, MSVC 2022)

---

## 📦 Installation des dépendances (Conan)

Depuis la racine du projet (`r-type/`) :

```bash
# Installer dépendances listées dans conanfile.txt
conan install . --output-folder=build --build=missing -s compiler.cppstd=20
````

Cela crée un fichier `build/conan_toolchain.cmake` que l’on passera à CMake.

---

## 🔨 Configuration & Build (CMake)

```bash
# Générer les fichiers CMake
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Debug

# Compiler (Debug ou Release)
cmake --build build --config Debug -j
```

Les binaires sont générés dans :

```
build/bin/r-type_server
build/bin/r-type_client
```

---

## ▶️ Exécution

```bash
# Lancer le serveur
./build/bin/r-type_server

# Lancer le client
./build/bin/r-type_client
```

---

## 🧪 Lancer les tests (optionnel)

```bash
cd build
ctest --output-on-failure
```

---

## 📦 Générer un package (.zip)

```bash
cmake --build build --target package
```

Le fichier `.zip` est généré dans `build/` et contient les binaires du projet.

---

## 📂 Arborescence du projet

```
r-type/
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
├── tests/
├── assets/
└── docs/
```

```

---

