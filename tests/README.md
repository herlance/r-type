# Tests Unitaires - R-Type

Ce dossier contient les tests unitaires pour le projet R-Type utilisant Google Test (GTest).

## Structure

- `test_registry.cpp` - Tests pour le système ECS Registry (création d'entités, gestion des composants)
- `test_components.cpp` - Tests pour les composants ECS (Position, Velocity, Health, Tag, Weapon)
- `test_systems.cpp` - Tests pour les systèmes ECS (MovementSystem principalement)
- `test_serialization.cpp` - Tests pour la sérialisation/désérialisation des messages réseau
- `test_gameengine.cpp` - Tests pour le GameEngine et les factories d'entités

## Compilation

Les tests sont automatiquement compilés si `BUILD_TESTS` est activé (par défaut ON).

```bash
# Depuis la racine du projet
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug -j
```

## Exécution

### Tous les tests

```bash
cd build
ctest --output-on-failure
```

### Un test spécifique

```bash
# Tests du Registry
./tests/test_registry

# Tests des composants
./tests/test_components

# Tests des systèmes
./tests/test_systems

# Tests de sérialisation
./tests/test_serialization

# Tests du GameEngine
./tests/test_gameengine
```

### Mode verbose

```bash
ctest --output-on-failure -V
```

## Couverture des tests

Les tests couvrent :

- ✅ Registry ECS (création, suppression, gestion des composants)
- ✅ Composants de base (Position, Velocity, Health, Tag, Weapon)
- ✅ Systèmes ECS (MovementSystem)
- ✅ Sérialisation réseau (Hello, Input, Snapshot)
- ✅ GameEngine (création de joueurs, ennemis, missiles, power-ups)

## Ajout de nouveaux tests

Pour ajouter de nouveaux tests :

1. Créer ou modifier un fichier `test_*.cpp`
2. Ajouter l'exécutable correspondant dans `CMakeLists.txt` si nouveau fichier
3. Compiler et exécuter avec `ctest`

Exemple de test :

```cpp
#include <gtest/gtest.h>
#include "engine/Registry.hpp"

TEST(MyTestSuite, MyTest) {
    Registry registry;
    // Votre test ici
    EXPECT_EQ(registry.getEntityCount(), 0);
}
```

