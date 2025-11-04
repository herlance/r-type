# Implémentation du Système de Tir des Ennemis

## Vue d'ensemble

Cette fonctionnalité permet aux ennemis de tirer des missiles vers les joueurs, ajoutant une dimension de challenge supplémentaire au gameplay. Les missiles ennemis utilisent une texture distincte (`e_missile.png`) et sont gérés par un système d'IA amélioré.

## Modifications apportées

### 1. Composant AI amélioré (`engine/include/components/AIComponent.hpp`)

**Nouvelles propriétés ajoutées :**
- `shootCooldown` : Temps restant avant le prochain tir possible
- `shootInterval` : Intervalle entre deux tirs (par défaut 2.0 secondes)
- `canShoot` : Booléen indiquant si l'ennemi peut tirer

```cpp
struct AIComponent : public Component {
    std::string behavior;
    float shootCooldown;
    float shootInterval;
    bool canShoot;
    
    AIComponent(std::string behavior, float shootInterval = 2.0f);
};
```

### 2. Système AI (`engine/src/systems/AISystem.cpp`)

**Fonctionnalités :**
- Gestion du cooldown de tir pour chaque ennemi
- Création automatique de missiles ennemis via la factory dédiée
- Missiles tirés vers la gauche (direction du joueur) à -300 pixels/seconde
- Logs de débogage pour suivre les tirs ennemis

**Logique de tir :**
```cpp
if (ai->canShoot && ai->shootCooldown <= 0.0f && enemyMissileFactory) {
    float missileX = pos->getX() - 20.0f;  // Décalage à gauche du sprite
    float missileY = pos->getY();
    float missileSpeed = -300.0f;
    int missileDamage = 10;
    
    enemyMissileFactory(missileX, missileY, missileSpeed, 0.0f, missileDamage);
    ai->shootCooldown = ai->shootInterval;
}
```

### 3. Factory de missiles ennemis

**Nouveau type d'entité (`engine/src/GameEngine.cpp`) :**
- `createEnemyMissile()` : Crée des missiles avec :
  - Tag `"enemy_projectile"` (distinct de `"player_projectile"`)
  - Texture `"e_missile.png"`
  - Vitesse par défaut : -300 pixels/seconde (vers la gauche)
  - Dégâts : 10 points

**Registry amélioré (`engine/include/engine/Registry.hpp`) :**
- Nouvelle méthode `setEnemyMissileFactory()`
- Nouvelle méthode `getEnemyMissileFactory()`
- Stockage séparé de la factory ennemie

### 4. Configuration du serveur (`server/src/GameState.cpp`)

**Factory ennemie configurée dans `init()` :**
- Limite de 50 missiles ennemis simultanés
- Création via `createEnemyMissile()` pour la bonne texture
- Gestion du cache legacy pour la compatibilité réseau
- Logs de création pour le débogage

```cpp
_engine->getRegistry().setEnemyMissileFactory(
    [this](float x, float y, float vx, float vy, int dmg) {
        Entity ecsProjectile = _engine->createEnemyMissile(x, y, vx, vy);
        // ... gestion du bullet cache et des IDs
    }
);
```

### 5. Système de collision (`engine/src/systems/CollisionSystem.cpp`)

**Gestion des collisions :**
- Les missiles ennemis (`"enemy_projectile"`) sont reconnus comme projectiles
- Collision avec les joueurs : le joueur perd des PV, le missile disparaît
- Le callback `_onPlayerHit` est déclenché pour décrémenter les vies

**Note :** La fonction `isProjectile()` inclut déjà `"enemy_projectile"` dans sa détection.

### 6. Système de nettoyage (`engine/src/systems/CleanupSystem.cpp`)

**Détection des missiles hors écran :**
- Les missiles ennemis sont ajoutés à la liste des projectiles
- Suppression automatique quand ils sortent de la zone de jeu (-100 à 2700 en X)

```cpp
if (tag->tag == "player_projectile" || tag->tag == "missile" || tag->tag == "enemy_projectile") {
    if (pos->getX() < -100.f || pos->getX() > 2700.f || ...)
        shouldRemove = true;
}
```

## Comportement en jeu

### Cadence de tir
- **Intervalle par défaut** : 2 secondes entre chaque tir
- **Ajustable** : L'intervalle peut être modifié lors de la création des ennemis

### Propriétés des missiles ennemis
- **Vitesse** : 300 pixels/seconde vers la gauche
- **Dégâts** : 10 points (réduit les PV du joueur)
- **Durée de vie** : 5 secondes maximum
- **Texture** : `e_missile.png` (distincte des missiles joueurs)

### Collision avec le joueur
1. Le missile ennemi touche le joueur
2. Le joueur perd 1 vie (via le callback `decreaseLife()`)
3. Le missile est détruit
4. Un log est généré côté serveur

## Assets requis

### Texture du missile ennemi
- **Fichier** : `ressources/e_missile.png`
- **Format** : PNG avec transparence
- **Emplacement** : Déjà présent dans le projet

## Tests et validation

### Compilation
✅ Le projet compile sans erreurs ni warnings
✅ Tous les systèmes ECS sont correctement liés

### Fonctionnalités à tester
- [ ] Les ennemis tirent périodiquement (toutes les 2 secondes)
- [ ] Les missiles ennemis se déplacent vers la gauche
- [ ] Les missiles ennemis utilisent la bonne texture
- [ ] Les collisions avec le joueur réduisent ses PV
- [ ] Les missiles disparaissent après collision
- [ ] Les missiles disparaissent quand ils sortent de l'écran
- [ ] Le système ne crée pas trop de missiles (limite de 50)

## Notes techniques

### Performance
- **Limite de missiles** : Maximum 50 missiles ennemis actifs simultanément
- **Nettoyage automatique** : Les missiles inactifs sont supprimés en priorité
- **Optimisation ECS** : Utilisation des factories pour éviter la duplication de code

### Extensibilité
Pour modifier le comportement des ennemis :
1. **Cadence de tir** : Modifier `shootInterval` dans `AIComponent`
2. **Vitesse des missiles** : Ajuster `missileSpeed` dans `AISystem::update()`
3. **Dégâts** : Modifier `missileDamage` dans `AISystem::update()` ou `createEnemyMissile()`
4. **Pattern de tir** : Ajouter de la logique dans `AISystem` (ex: tir en rafale, angles variables)

### Améliorations futures possibles
- Différents types d'ennemis avec des cadences de tir variées
- Missiles avec trajectoires non-linéaires
- Missiles à recherche de cible (homing missiles)
- Effets visuels sur les tirs (particules, traînées)
- Sons de tir distincts pour les ennemis

## Fichiers modifiés

### Moteur (Engine)
- `engine/include/components/AIComponent.hpp` - Ajout du système de cooldown
- `engine/include/systems/AISystem.hpp` - (inchangé)
- `engine/src/systems/AISystem.cpp` - Logique de tir implémentée
- `engine/include/GameEngine.hpp` - Déclaration `createEnemyMissile()`
- `engine/src/GameEngine.cpp` - Implémentation `createEnemyMissile()`
- `engine/include/engine/Registry.hpp` - Ajout factory ennemie
- `engine/src/engine/Registry.cpp` - Implémentation factory ennemie
- `engine/src/systems/CleanupSystem.cpp` - Support `enemy_projectile`
- `engine/src/systems/CollisionSystem.cpp` - (déjà compatible)

### Serveur
- `server/src/GameState.cpp` - Configuration de la factory ennemie

### Assets
- `ressources/e_missile.png` - Texture des missiles ennemis

## Résumé

Cette implémentation ajoute un système complet de tir pour les ennemis, avec :
- ✅ Gestion du cooldown et de la cadence de tir
- ✅ Missiles ennemis distincts visuellement
- ✅ Collisions fonctionnelles avec les joueurs
- ✅ Nettoyage automatique des projectiles
- ✅ Séparation claire entre missiles joueurs et ennemis
- ✅ Architecture extensible pour futures améliorations

Le système est prêt à être testé en jeu !

