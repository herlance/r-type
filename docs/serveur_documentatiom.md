                                Documentation du Serveur R-Type

1. Vue d'ensemble

    Architecture générale

Le serveur R-Type est composé de deux composants principaux qui travaillent ensemble : le Hub Server qui gère le matchmaking et l'attribution des parties, et le Game Server qui exécute la logique de jeu en temps réel. Cette architecture à deux niveaux permet de séparer clairement la gestion des joueurs et l'exécution du gameplay.
Le Hub Server écoute sur le port 4243 par défaut et gère la file d'attente des joueurs, la création des rooms et l'attribution des joueurs aux parties. Le Game Server écoute sur un port configurable et gère toute la logique de jeu, les collisions, l'IA des ennemis et la synchronisation réseau.

* Flux de connexion

Quand un joueur démarre le client, il se connecte d'abord au Hub Server avec un message HELLO contenant son nom de joueur souhaité. Le Hub lui assigne un ID unique et le place dans la file d'attente de matchmaking. Quand suffisamment de joueurs sont en attente (minimum 2), le Hub crée une nouvelle room et envoie à chaque joueur les informations de connexion au Game Server via un message ROOM_ASSIGNMENT. Les joueurs se connectent ensuite au Game Server avec un message HELLO contenant leur nom. Le Game Server leur assigne un clientId et crée leur entité de joueur dans le monde de jeu. À partir de ce moment, le Game Server commence à envoyer des snapshots réguliers contenant l'état complet du jeu.

* Responsabilités

Le Hub Server gère uniquement l'aspect matchmaking et ne touche jamais à la logique de jeu. Il maintient une liste des joueurs connectés, gère les timeouts de connexion, et orchestre la création des parties. Le Game Server est l'autorité absolue sur tout ce qui concerne le gameplay. Il exécute toute la simulation physique, gère les collisions, fait spawner les ennemis, traite les inputs des joueurs et envoie les mises à jour d'état. Les clients affichent simplement ce que le serveur leur dit.

2. Hub Server

* Initialisation et démarrage

Le Hub Server est créé avec un port spécifique. Au démarrage, il bind un socket UDP sur ce port et démarre un thread worker qui tourne en boucle pour traiter les messages entrants et exécuter la logique de matchmaking. Le socket est configuré en mode non-bloquant pour ne jamais bloquer sur les opérations réseau. Le thread worker s'exécute tant que le serveur est actif. Il appelle processIncoming pour lire les paquets UDP, puis toutes les 50 millisecondes il vérifie les timeouts des joueurs avec checkTimeouts et exécute le matchmaking avec dispatchMatchmaking. Entre chaque itération, le thread dort 5 millisecondes pour ne pas monopoliser le CPU.

* Gestion des connexions

Quand un message HELLO arrive, le Hub crée une nouvelle structure PlayerInfo avec un ID unique incrémental. Cette structure contient l'ID du joueur, son nom, son adresse IP, son port, un flag isConnected et un timestamp lastHeartbeat. Le joueur est ajouté à la map des joueurs indexée par ID et est placé dans la file d'attente du matchmaker. Le Hub répond immédiatement avec HELLO_ACK contenant l'ID assigné et le nom accepté. Il envoie ensuite QUEUE_UPDATE pour informer le joueur de sa position dans la file d'attente. Ces messages sont envoyés en UDP à l'adresse et au port d'où provenait le HELLO.

* Système de heartbeat

Pour détecter les déconnexions, les clients doivent envoyer périodiquement un message HEARTBEAT contenant leur player ID. Quand le Hub reçoit un heartbeat, il met à jour le champ lastHeartbeat du joueur dans la map. Toutes les 50 millisecondes, le Hub appelle checkTimeouts qui parcourt tous les joueurs. Si plus de 5 secondes se sont écoulées depuis le dernier heartbeat, le joueur est marqué comme déconnecté en mettant isConnected à false. Ces joueurs déconnectés sont ensuite retirés du matchmaking et de leurs rooms éventuelles.

* Matchmaking

Le matchmaker maintient une queue de player IDs et un set pour vérifier rapidement si un joueur est déjà en file. Quand un joueur arrive, il est ajouté à la queue avec enqueue. Quand il part, il est retiré avec remove. La méthode update du matchmaker est appelée périodiquement par le Hub. Elle vérifie si au moins MIN_PLAYERS_PER_ROOM joueurs sont en attente (configuré à 2). Si oui, elle retire les premiers joueurs de la queue, crée une nouvelle room via le RoomManager, et ajoute ces joueurs à la room. La fonction onAssignment est appelée pour chaque room créée avec la liste des joueurs assignés. Le Hub utilise ce callback pour configurer l'hôte de la room (le premier joueur de la liste) et notifier tous les joueurs de leur assignment.

* RoomManager

Le RoomManager maintient une map de rooms indexées par ID. Chaque room a un ID unique, une adresse IP d'hôte, un port, une liste de joueurs, et un état (Waiting, InGame, Ended). La méthode createRoom génère un nouvel ID, crée la room et la stocke dans la map. La méthode findRoom permet de récupérer une room par son ID. La méthode removeRoom supprime une room de la map quand elle est vide ou terminée. Le RoomManager ne gère pas directement la logique de jeu, seulement la structure organisationnelle des parties.

* Rooms

Une Room représente une instance de partie. Elle contient la liste des PlayerInfo assignés, l'adresse et le port de l'hôte de jeu, et son état actuel. Quand le Hub crée une room, il appelle setHostEndpoint pour définir l'adresse du Game Server où les joueurs doivent se connecter. Par défaut, c'est l'adresse IP du premier joueur assigné et le port configuré du Game Server. La méthode addPlayer ajoute un joueur à la room. Si le nombre de joueurs atteint MIN_PLAYERS_PER_ROOM, l'état passe automatiquement à InGame. La méthode removePlayer retire un joueur. Si la room devient vide, l'état passe à Ended et le Hub peut la supprimer.

* Notification des players

Quand une room est créée et les joueurs assignés, le Hub envoie ROOM_ASSIGNMENT à chaque joueur. Ce message contient l'ID de la room, l'adresse IP du Game Server et le port. Le client peut alors se connecter au Game Server pour commencer à jouer. Le Hub envoie aussi régulièrement QUEUE_UPDATE aux joueurs en attente pour les informer de leur position dans la file. Ces messages sont informatifs et permettent au client d'afficher une interface d'attente.

* Arrêt propre

Quand le Hub reçoit un signal d'arrêt, il met le flag running à false. Le thread worker termine sa boucle et se termine proprement. Le socket UDP est unbind et toutes les ressources sont libérées. Les joueurs connectés perdent leur connexion au Hub mais peuvent continuer à jouer si leur partie a déjà commencé sur le Game Server.

3. Game Server

* Architecture réseau

Le Game Server utilise UDP pour toutes les communications. Il bind un socket sur le port configuré en mode non-bloquant. Un thread dédié tourne en boucle pour recevoir les paquets entrants avec recvfrom. Les paquets reçus sont parsés selon le protocole binaire et déclenchent des callbacks enregistrés. Les callbacks principaux sont onClientHello quand un client se connecte, onClientInput quand un client envoie des commandes, et onClientDisconnect quand un client se déconnecte. Ces callbacks sont définis dans le main et accèdent au GameState pour modifier l'état du jeu.

* GameState

Le GameState est le cœur de la logique de jeu. Il contient toutes les entités du jeu dans des vecteurs : players pour les joueurs, enemies pour les ennemis, bullets pour les projectiles, bonuses pour les power-ups. Il maintient aussi des maps pour tracker les scores et les vies de chaque joueur par clientId. Le GameState gère aussi l'intégration avec le moteur ECS. Il maintient des maps qui associent les IDs des entités legacy (player.id, enemy.id, bullet.id) aux entités ECS correspondantes. Cette double représentation permet une migration progressive vers l'ECS.

* Initialisation du jeu

La méthode init du GameState vide toutes les collections, réinitialise les compteurs d'ID et configure le moteur ECS. Elle enregistre tous les systèmes nécessaires : MovementSystem, PhysicsSystem, CollisionSystem, HealthSystem, WeaponSystem, AISystem, etc. Contrairement à avant, init ne spawn plus d'entités automatiquement. Le jeu reste en attente jusqu'à ce qu'au moins un joueur se connecte. Cela évite de gaspiller des ressources quand le serveur tourne vide.

* Création de joueurs

Quand un client envoie HELLO, le callback onClientHello est appelé. Le serveur génère un clientId unique et appelle gameState.createPlayer avec le clientId et le nom du joueur. Cette méthode crée une structure Player avec des valeurs par défaut : position de spawn, 3 vies, score à zéro. La méthode crée aussi l'entité ECS correspondante via engine.createPlayer et stocke le mapping dans playerEntities indexé par clientId. Les composants PositionComponent, HealthComponent, WeaponComponent et autres sont automatiquement ajoutés par le moteur.
Le serveur enregistre le client pour la diffusion de snapshots avec gameState.registerClient. Il stocke l'adresse IP et le port dans une liste interne. Le serveur répond au client avec HELLO_ACK contenant le clientId assigné.

* Traitement des inputs

Quand un client envoie INPUT, le callback onClientInput est appelé. Le message contient le playerId, les déplacements dx et dy, et un flag shoot. Le serveur appelle gameState.processInput avec le clientId et le type d'input correspondant.
Pour les mouvements, processInput modifie directement les coordonnées x et y du joueur dans la structure legacy en appliquant PLAYER_SPEED fois le deltaTime. Les limites de l'écran sont vérifiées pour empêcher le joueur de sortir du viewport. La nouvelle position est ensuite synchronisée dans le PositionComponent de l'entité ECS.
Pour le tir, processInput trouve l'entité ECS du joueur dans la map playerEntities et récupère son WeaponComponent. Il met le flag trigger à true. Le WeaponSystem de l'ECS vérifiera le cooldown et créera le projectile si possible.

* Boucle de jeu

Le main contient la boucle principale qui tourne tant que le signal d'arrêt n'est pas reçu. Elle utilise un accumulateur de temps pour garantir une simulation à fréquence fixe de 60 FPS. À chaque frame, le deltaTime réel est ajouté à l'accumulateur. Tant que l'accumulateur dépasse 1/60 de seconde, on exécute un tick de simulation et on décrémente l'accumulateur. À chaque tick, gameState.update est appelé avec le deltaTime fixe. Cette méthode met à jour tous les systèmes ECS dans l'ordre défini, synchronise les structures legacy, et exécute les hooks de gameplay. La méthode tick du GameState est aussi appelée périodiquement pour gérer les spawns d'ennemis et autres événements récurrents.
Tous les 3 ticks (environ 20 Hz), le serveur appelle gameState.broadcastSnapshot pour envoyer l'état du jeu à tous les clients connectés. Cette fréquence réduite par rapport aux 60 FPS de simulation optimise la bande passante tout en gardant un gameplay fluide côté client grâce à l'interpolation.

* Systèmes ECS

Le GameState initialise tous les systèmes ECS dans setupEngineSystems. L'ordre d'exécution est critique pour garantir une simulation cohérente. MovementSystem s'exécute en premier. Il parcourt toutes les entités ayant PositionComponent et VelocityComponent, et met à jour la position en fonction de la vélocité et du deltaTime. C'est le système le plus basique qui déplace physiquement les entités.PhysicsSystem gère la physique avancée comme la gravité ou les forces si nécessaire. Dans R-Type il est principalement utilisé pour appliquer des contraintes sur les mouvements.

CollisionSystem détecte les collisions entre entités ayant un ColliderComponent. Il parcourt toutes les paires d'entités et teste si leurs bounding boxes se chevauchent. Quand une collision est détectée, il appelle les callbacks appropriés.

Le CollisionSystem a deux callbacks configurés dans setupEngineSystems. Le callback enemyKilledCallback est appelé quand un missile touche un ennemi. Il appelle gameState.addScoreToActivePlayer pour donner des points à tous les joueurs actifs.

Le callback playerHitCallback est appelé quand un joueur touche un ennemi. Il cherche le clientId correspondant à l'entité joueur dans la map playerEntities et appelle gameState.decreaseLife pour retirer une vie à ce joueur spécifique.

HealthSystem vérifie la santé de toutes les entités avec HealthComponent. Si la santé tombe à zéro ou moins, l'entité est marquée pour destruction. Le système a un callback playerDeathCallback qui est appelé quand un joueur meurt, pour retirer une vie supplémentaire et gérer le respawn.

WeaponSystem gère le tir des armes. Il parcourt toutes les entités avec WeaponComponent. Si le flag trigger est à true et que le cooldown a expiré, il crée un nouveau projectile via la factory de missiles enregistrée dans le Registry. Le cooldown est réinitialisé et le trigger remis à false.

AISystem exécute les comportements d'intelligence artificielle des ennemis. Chaque ennemi avec AIComponent a un pattern de mouvement défini. Le système met à jour la vélocité de l'ennemi selon son pattern, par exemple mouvement sinusoïdal ou poursuite du joueur.

CleanupSystem retire les entités mortes ou hors de l'écran. Il parcourt toutes les entités et supprime celles marquées pour destruction ou dont la position est trop loin du viewport.

* Synchronisation ECS vers legacy

Le GameState maintient des structures legacy pour compatibilité avec le code existant et pour faciliter la génération de snapshots. Après chaque mise à jour ECS, les méthodes de synchronisation sont appelées.

syncPlayersFromECS parcourt la map playerEntities et pour chaque paire clientId/Entity, récupère le PositionComponent de l'entité ECS et met à jour les champs x et y de la structure Player correspondante dans le vecteur players.

syncEnemiesFromECS fait la même chose pour les ennemis. Elle met à jour les positions et désactive les ennemis qui sont sortis de l'écran à gauche. Cette vérification permet de nettoyer les ennemis qui ne sont plus visibles.

syncProjectilesFromECS synchronise les bullets. Elle marque aussi comme inactifs les bullets legacy qui n'ont plus d'entité ECS correspondante, ce qui signifie qu'ils ont été détruits par le CleanupSystem.

* Factory de missiles

Le Registry du moteur ECS expose une méthode setMissileFactory qui permet d'enregistrer une lambda pour créer des missiles. Cette factory est appelée par le WeaponSystem quand un joueur tire.

La factory enregistrée dans gameState.init limite le nombre de bullets actives à 20 pour éviter un flood de projectiles. Si la limite est atteinte, elle supprime les plus anciens bullets inactifs, puis si nécessaire les plus anciens bullets actifs.

Elle crée ensuite l'entité missile via engine.createMissile avec la position, la vélocité et les dégâts spécifiés. Le mapping entre l'ID bullet legacy et l'entité ECS est stocké dans projectileEntities. Une structure Bullet legacy est aussi créée pour la compatibilité avec le système de snapshot.

Cette architecture permet au système ECS de créer des projectiles sans connaître les détails de la gestion legacy, tout en permettant une transition progressive.

* Spawn des ennemis

La méthode tick du GameState gère le spawn périodique des ennemis. Elle utilise un compteur de ticks statique qui s'incrémente à chaque appel. Différentes conditions déclenchent différents types de spawns.

Au tick 30 (après 0.5 seconde), une première vague de 2 ennemis est créée près du viewport pour que les joueurs voient rapidement de l'action. Au tick 90 (après 1.5 seconde), un ennemi supplémentaire apparaît.

Ensuite, toutes les 120 ticks (2 secondes), une vague de 2 à 4 ennemis aléatoires est générée. Les ennemis sont positionnés à x=1350 environ avec un espacement vertical aléatoire entre y=200 et y=1000.

La méthode spawnEnemy crée une structure Enemy avec un ID unique, la position spécifiée, une vitesse de -35 pixels/seconde (vers la gauche) et 1 point de vie. L'entité ECS correspondante est créée via engine.createEnemy et le mapping est stocké.

Le VelocityComponent de l'entité ECS est configuré avec la vitesse négative pour que le MovementSystem déplace l'ennemi vers la gauche automatiquement.

* Difficulté progressive

La méthode tick gère aussi l'augmentation de difficulté. Un timer statique accumule le temps. Toutes les 30 secondes, la vitesse de tous les ennemis actifs est augmentée de 10 pixels/seconde. Cette augmentation ne touche que les structures legacy ; pour une vraie progression, il faudrait modifier les VelocityComponent des entités ECS.

Cette mécanique simple garantit que le jeu devient progressivement plus difficile et évite que les joueurs puissent survivre indéfiniment.

* Événements spéciaux

Toutes les 2 minutes de jeu (120 secondes), un événement boss est déclenché. La méthode tick spawn 10 ennemis simultanément formant une vague compacte. Cette mécanique simule l'apparition d'un boss en attendant une vraie implémentation.

Le jeu se termine en victoire si les joueurs survivent 120 secondes. Le champ gameState passe à 2 et ce statut est inclus dans les snapshots pour que les clients affichent l'écran de victoire.

Le jeu se termine en défaite si tous les joueurs n'ont plus de vies. Le champ gameState passe à 1 et les clients affichent l'écran de game over.

* Gestion des scores et vies

Le GameState maintient deux maps indexées par clientId : scores et lives. Ces maps sont la source de vérité pour le score et les vies de chaque joueur.

La méthode addScore ajoute des points au score d'un joueur. Elle est appelée par le callback du CollisionSystem quand un ennemi est détruit. Actuellement, tous les joueurs actifs reçoivent les points, mais on pourrait modifier pour donner les points uniquement au joueur qui a tiré le missile.

La méthode decreaseLife retire une vie à un joueur spécifique. Elle est appelée par les callbacks du CollisionSystem et du HealthSystem. Si les vies tombent à zéro, gameState passe à 1 pour signaler le game over.

Les méthodes getScore et getLives permettent de consulter les valeurs actuelles. Ces méthodes sont utilisées lors de la génération du snapshot pour envoyer les scores et vies aux clients.

* Construction des snapshots

La méthode buildSnapshot génère une structure GameSnapshot contenant l'état complet du jeu. Cette structure est ensuite convertie en SnapshotMsg pour l'envoi réseau.

Le snapshot commence par parcourir toutes les entités vivantes du Registry ECS. Pour chaque entité, il récupère PositionComponent, TagComponent et HealthComponent. Selon le tag de l'entité, il détermine le type (0=joueur, 1=ennemi, 2=projectile) et le sprite ID correspondant.

Pour les joueurs, le snapshot cherche le clientId dans la map playerEntities pour associer l'entité ECS au joueur réseau. Pour les ennemis et projectiles, l'ID de l'entité ECS est utilisé directement.

Le snapshot inclut aussi les maps playerScores, playerLives et playerNames indexées par clientId. Ces informations sont essentielles pour que les clients affichent les HUD corrects.

Pour optimiser la bande passante, si le snapshot contient plus de 200 entités, le système limite les projectiles à 100 maximum en gardant les plus récents. Les joueurs et ennemis sont toujours inclus en priorité.

* Envoi des snapshots

La méthode sendSnapshotToClients diffuse le snapshot à tous les clients enregistrés dans la liste interne. Elle construit le SnapshotMsg à partir du GameSnapshot et appelle server.sendSnapshot pour chaque client.

Le snapshot est envoyé en UDP à l'adresse IP et au port de chaque client. UDP ne garantit pas la livraison, mais grâce à la haute fréquence d'envoi (20 Hz), un paquet perdu est rapidement compensé par le suivant.

Le snapshot contient des logs détaillés pour debugging : nombre d'entités, gameState, premiers scores et vies, et détails des 5 premières entités. Ces logs permettent de vérifier que le serveur envoie bien les bonnes données.

* Gestion des déconnexions

Quand un client envoie DISCONNECT, le callback onClientDisconnect est appelé. Le serveur appelle gameState.removeClient pour retirer le client de la liste des destinataires de snapshots.

Le serveur trouve le clientId correspondant à l'adresse IP et au port dans la map endpointMap. Il appelle gameState.removePlayer avec ce clientId pour supprimer le joueur du jeu. L'entité ECS du joueur est détruite via Registry.killEntity et le mapping est retiré de playerEntities.

Si c'était le dernier client connecté, le jeu est réinitialisé avec gameState.init pour repartir d'un état propre.

* Timeouts

Le système de timeout complète le mécanisme de heartbeat du Hub. Chaque fois qu'un message est reçu d'un client, gameState.touchClient est appelé pour mettre à jour le timestamp lastSeen de ce client.

La méthode pruneInactiveClients est appelée périodiquement dans la boucle principale. Elle parcourt tous les clients et retire ceux dont le lastSeen date de plus de 3 secondes. Ces clients sont considérés comme déconnectés et sont nettoyés comme si un DISCONNECT avait été reçu.

Ce mécanisme évite d'accumuler des clients fantômes qui ne jouent plus mais n'ont pas envoyé de DISCONNECT propre.

* Thread réseau

Le Game Server utilise un thread dédié pour les opérations réseau. Ce thread appelle gameServer.run qui boucle en recvfrom pour recevoir les paquets UDP. Quand un paquet arrive, il est parsé et le callback approprié est appelé de manière thread-safe.

Le thread principal s'occupe de la simulation de jeu et de l'envoi des snapshots. Cette séparation garantit que le réseau ne bloque jamais la simulation et vice-versa.

Les deux threads communiquent via les callbacks qui accèdent au GameState. Comme le GameState n'est pas thread-safe par défaut, il faut être vigilant sur les accès concurrents. Dans l'implémentation actuelle, les callbacks sont suffisamment simples pour éviter les races conditions.

* Arrêt propre

Quand le signal d'arrêt est reçu (SIGINT ou SIGTERM), le flag global shouldStop passe à true. La boucle principale se termine après avoir fini le tick en cours. Le serveur appelle gameServer.stop pour fermer le socket UDP et arrêter le thread réseau.

Le thread réseau se termine proprement et est joint avec netThread.join. Le Hub Server est aussi arrêté avec hub.stop. Toutes les ressources sont libérées et le programme se termine avec le code de retour 0.

Si une exception est levée pendant l'exécution, elle est capturée dans le try-catch du main et le programme retourne 84 comme code d'erreur Epitech standard.

4. Protocole réseau

* Format des messages

Tous les messages utilisent le protocole binaire défini dans NetMessage.hpp. Chaque message commence par un octet de type qui identifie le message, suivi des données spécifiques encodées avec les fonctions de sérialisation.

Les types de messages sont : HELLO pour la connexion client, HELLO_ACK pour la réponse serveur, INPUT pour les commandes joueur, SNAPSHOT pour l'état du jeu, DISCONNECT pour la déconnexion.

Les messages Hub ont leurs propres types : HELLO et HELLO_ACK pour la connexion au Hub, QUEUE_UPDATE pour la position en file, ROOM_ASSIGNMENT pour l'assignation de room, HEARTBEAT pour maintenir la connexion.

* Sérialisation

Les fonctions serialiseMsg et deserialiseMsg gèrent la conversion entre structures C++ et bytes réseau. Les entiers sont convertis en big-endian avec hton pour compatibilité réseau. Les strings sont envoyées avec leur longueur préfixée.

Les snapshots contiennent des tableaux d'EntitySnapshot. Chaque entité est sérialisée avec son ID, type, position, santé, sprite et visibilité. Les maps de scores et vies sont aussi incluses pour permettre l'affichage côté client.

* Fiabilité

Comme UDP ne garantit pas la livraison, le système compense par la redondance. Les snapshots sont envoyés 20 fois par seconde, donc un paquet perdu est rapidement remplacé. Les messages critiques comme HELLO ont un timeout côté client pour redemander une connexion si pas de réponse.

Les heartbeats périodiques permettent de détecter les déconnexions inopinées. Si un client ne répond plus pendant 5 secondes, il est considéré comme déconnecté et nettoyé automatiquement.

5. Flux complet d'une partie

Un joueur lance le client. Le client se connecte au Hub Server sur le port 4243 avec HELLO contenant son nom. Le Hub lui assigne un ID et répond HELLO_ACK. Le joueur est placé en file d'attente et reçoit des QUEUE_UPDATE réguliers.

Quand 2 joueurs sont en attente, le Hub crée une room et envoie ROOM_ASSIGNMENT aux deux joueurs avec l'adresse du Game Server. Les clients se déconnectent du Hub et se connectent au Game Server.

Chaque client envoie HELLO au Game Server avec son nom. Le Game Server assigne un clientId à chaque client et crée leur entité joueur. Le Game Server commence à envoyer des snapshots à 20 Hz contenant l'état du jeu.

Les joueurs envoient des messages INPUT avec leurs commandes. Le serveur traite ces inputs et met à jour les positions des joueurs. Les ennemis spawnent périodiquement et avancent vers la gauche. Les systèmes ECS gèrent les collisions et la santé.

Quand un missile touche un ennemi, l'ennemi est détruit et les joueurs gagnent des points. Quand un ennemi touche un joueur, le joueur perd une vie. Si un joueur n'a plus de vies, gameState passe à 1 et les clients affichent game over.

Si les joueurs survivent 120 secondes, gameState passe à 2 et les clients affichent victoire. Les joueurs peuvent alors se déconnecter avec DISCONNECT et le serveur nettoie leurs ressources.


6. Configuration et déploiement

* Ports

Le Hub Server écoute sur le port 4243 par défaut. Ce port peut être configuré en modifiant la constante HUB_DEFAULT_PORT dans main.cpp.

Le Game Server écoute sur un port spécifié en ligne de commande. La commande est `./r-type_server <port>`. Le port doit être différent de 4242 et entre 1024 et 65535.

* Lancement

Pour démarrer le serveur : `./r-type_server 12347`. Le serveur affiche des logs indiquant le démarrage du Hub puis du Game Server. Les messages entrants et sortants sont loggés pour debugging.

Le serveur tourne jusqu'à réception de SIGINT (Ctrl+C) ou SIGTERM. Il se termine alors proprement en nettoyant toutes les ressources.

 * Multi-instances

Pour lancer plusieurs Game Servers sur la même machine, utiliser des ports différents : `./r-type_server 12347` et `./r-type_server 12348`. Chaque instance est indépendante et gère ses propres parties.

Un seul Hub Server doit tourner pour coordonner le matchmaking entre toutes les instances Game Server. Le Hub peut être configuré pour distribuer les joueurs entre plusieurs Game Servers selon la charge.
