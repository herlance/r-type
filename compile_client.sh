#!/bin/bash

# Script pour compiler le client R-Type avec SFML correctement lié
# Ce script contourne les problèmes de liaison du CMakeLists.txt

echo "🔧 Compilation du client R-Type avec correction SFML..."

# Variables
PROJECT_ROOT="/home/fllrglitch_x/EPITECH/G-CPP-500-COT-5-1-rtype-4"
BUILD_DIR="$PROJECT_ROOT/build"
CLIENT_DIR="$BUILD_DIR/client"
SFML_LIB_DIR="/home/FeLLeRGLITCH_x/.conan2/p/b/sfml4f67164ed8063/p/lib"

# Vérifier que les répertoires existent
if [ ! -d "$CLIENT_DIR" ]; then
    echo "❌ Erreur: Répertoire client build non trouvé: $CLIENT_DIR"
    exit 1
fi

if [ ! -d "$SFML_LIB_DIR" ]; then
    echo "❌ Erreur: Répertoire SFML non trouvé: $SFML_LIB_DIR"
    exit 1
fi

# Aller dans le répertoire client
cd "$CLIENT_DIR"

# Vérifier que les fichiers objets existent
OBJECT_FILES=(
    "CMakeFiles/r-type_client.dir/src/AudioManager.cpp.o"
    "CMakeFiles/r-type_client.dir/src/GuiApp.cpp.o"
    "CMakeFiles/r-type_client.dir/src/InputManager.cpp.o"
    "CMakeFiles/r-type_client.dir/src/MapManager.cpp.o"
    "CMakeFiles/r-type_client.dir/src/Network.cpp.o"
    "CMakeFiles/r-type_client.dir/src/SpiteAnimation.cpp.o"
    "CMakeFiles/r-type_client.dir/src/Window.cpp.o"
    "CMakeFiles/r-type_client.dir/src/main.cpp.o"
)

for obj in "${OBJECT_FILES[@]}"; do
    if [ ! -f "$obj" ]; then
        echo "❌ Fichier objet manquant: $obj"
        echo "🔄 Compilation des sources d'abord..."
        cd "$PROJECT_ROOT"
        cmake --build build --config Debug --target r-type_client -- -k || true
        cd "$CLIENT_DIR"
        break
    fi
done

# Vérifier à nouveau que tous les fichiers objets sont présents
missing_files=0
for obj in "${OBJECT_FILES[@]}"; do
    if [ ! -f "$obj" ]; then
        echo "❌ Fichier objet toujours manquant: $obj"
        missing_files=1
    fi
done

if [ $missing_files -eq 1 ]; then
    echo "❌ Impossible de continuer sans tous les fichiers objets"
    exit 1
fi

echo "✅ Tous les fichiers objets trouvés"

# Créer le répertoire bin s'il n'existe pas
mkdir -p "$BUILD_DIR/bin"

# Commande de liaison avec SFML
echo "🔗 Liaison avec les bibliothèques SFML..."

/usr/bin/c++ -m64 -g -m64 \
    -Wl,--dependency-file=CMakeFiles/r-type_client.dir/link.d \
    "${OBJECT_FILES[@]}" \
    -o "../bin/r-type_client" \
    -L"$SFML_LIB_DIR" \
    -Wl,-rpath,"$SFML_LIB_DIR" \
    -lsfml-graphics \
    -lsfml-window \
    -lsfml-system \
    -lsfml-network \
    -lsfml-audio \
    -ldl \
    -lpthread \
    -lrt

# Vérifier le résultat
if [ $? -eq 0 ]; then
    echo "🎉 ✅ Compilation réussie !"
    echo "📁 Binaire généré: $BUILD_DIR/bin/r-type_client"
    
    # Afficher les informations du binaire
    echo ""
    echo "📊 Informations du binaire:"
    ls -lah "$BUILD_DIR/bin/r-type_client"
    
    echo ""
    echo "🔗 Dépendances SFML:"
    ldd "$BUILD_DIR/bin/r-type_client" | grep sfml
    
    echo ""
    echo "✅ Le client R-Type est prêt à être utilisé !"
else
    echo "❌ ❌ Erreur lors de la compilation"
    exit 1
fi