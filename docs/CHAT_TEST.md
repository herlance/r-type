# Test du Chat In-Game

## Fonctionnalités Actuelles

### Interface Graphique
- ✅ **Touche 'M'** : Ouvre/ferme la fenêtre de chat
- ✅ **Fenêtre de chat** : Overlay semi-transparent en bas à gauche
- ✅ **Historique** : Affiche les 10 derniers messages
- ✅ **Input box** : Zone de saisie pour écrire un message
- ✅ **Curseur clignotant** : Indicateur de position lors de la frappe

### Contrôles
- **M** : Toggle le chat (ouvre/ferme)
- **Enter** : 
  - Focus l'input si le chat est visible mais pas focus
  - Envoie le message si un message est écrit
- **Escape** : Retire le focus du chat (mais ne ferme pas le jeu si le chat est focus)
- **Backspace** : Efface le dernier caractère
- **Clic souris** : Focus/défocus l'input box

### État Actuel
🟡 **Phase 1 complète** : Interface graphique fonctionnelle
🔴 **Phase 2 à faire** : Connexion réseau pour envoyer/recevoir messages

## Test de l'Interface

1. **Lancer le client** :
   ```bash
   ./build/bin/r-type_client
   ```

2. **Toggle le chat** :
   - Appuyer sur **M** → La fenêtre de chat apparaît en bas à gauche
   - Appuyer à nouveau sur **M** → Le chat disparaît

3. **Écrire un message** :
   - Appuyer sur **M** pour ouvrir le chat
   - Appuyer sur **Enter** pour focus l'input
   - Taper un message (ex: "Hello world!")
   - Appuyer sur **Enter** pour envoyer

4. **Vérifier la console** :
   ```
   [ChatUI] Sending message: Hello world!
   ```

## Prochaines Étapes

### Phase 2 : Intégration Réseau

#### A. Ajouter les includes réseau dans GuiApp.cpp
```cpp
#include "../../engine/include/network/ChatMessage.hpp"
#include "../../engine/include/network/ChatSerializer.hpp"
```

#### B. Modifier le callback d'envoi
Dans `GuiApp.cpp`, remplacer le TODO dans le constructeur :
```cpp
chatUI.setOnSendMessage([this](const std::string& message) {
    // Créer le ChatMessage
    ChatMessage chatMsg;
    chatMsg.type = ChatMessageType::ROOM;  // Messages de room par défaut
    chatMsg.sender = "Player" + std::to_string(playerId);
    chatMsg.content = message;
    chatMsg.roomId = 0;  // Room par défaut (à adapter selon votre logique)
    chatMsg.timestamp = std::chrono::system_clock::now().time_since_epoch().count();
    
    // Sérialiser
    std::vector<uint8_t> serialized = ChatSerializer::serialize(chatMsg);
    
    // Créer le paquet réseau
    std::vector<uint8_t> packet;
    packet.push_back(static_cast<uint8_t>(MessageType::CHAT));
    packet.insert(packet.end(), serialized.begin(), serialized.end());
    
    // Envoyer au serveur
    socket.send(packet.data(), packet.size(), serverIp, serverPort);
    
    // Afficher localement (feedback immédiat)
    chatUI.addMessage("You", message, sf::Color::Cyan);
});
```

#### C. Recevoir les messages du serveur
Dans la boucle de réception (où on traite SNAPSHOT, HELLO_ACK, etc), ajouter :
```cpp
case MessageType::CHAT: {
    // Désérialiser le message
    std::vector<uint8_t> chatData(
        static_cast<const uint8_t*>(packetData) + 1,
        static_cast<const uint8_t*>(packetData) + packetSize
    );
    
    ChatMessage msg = ChatSerializer::deserialize(chatData);
    
    // Afficher dans l'UI
    sf::Color msgColor = sf::Color::White;
    if (msg.type == ChatMessageType::SYSTEM) {
        msgColor = sf::Color::Yellow;
    } else if (msg.type == ChatMessageType::PRIVATE) {
        msgColor = sf::Color::Magenta;
    }
    
    chatUI.addMessage(msg.sender, msg.content, msgColor);
    break;
}
```

### Phase 3 : Serveur
Intégrer le `MessageService` comme documenté dans `CHAT_IMPLEMENTATION.md`

## Commandes Futures

Une fois le réseau intégré, les joueurs pourront utiliser :
- `/help` - Afficher l'aide
- `/rooms` - Lister les rooms disponibles
- `/whisper <player> <message>` - Message privé
- `/leave` - Quitter la room actuelle

## Architecture Visuelle

```
┌─────────────────────────────────────────┐
│          Écran de jeu (1024x768)        │
│                                         │
│   [Vaisseaux, ennemis, projectiles]    │
│                                         │
│                                         │
│  ┌────────────────────────────────┐    │
│  │ [SYSTEM]: Player 1 joined      │    │
│  │ Player 1: Hello!               │    │
│  │ Player 2: Hi there             │    │
│  │ You: How are you?              │    │
│  ├────────────────────────────────┤    │
│  │ Type message...           [|]  │    │
│  └────────────────────────────────┘    │
│         Chat (400x300px)                │
└─────────────────────────────────────────┘
```

## Logs Attendus

### Lors de l'ouverture du chat
```
[Chat] Toggled, visible=1
```

### Lors de l'envoi d'un message
```
[ChatUI] Sending message: Hello everyone!
```

### Lors de la réception (futur)
```
[Client] Received CHAT message from Player 2: Welcome!
```
