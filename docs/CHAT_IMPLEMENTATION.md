# 💬 Système de Messagerie R-Type - Guide d'Implémentation

## 📦 Architecture

### Composants créés

1. **`ChatMessage.hpp`** - Structures de base
   - `ChatMessageType` : Types de messages (GLOBAL, ROOM, PRIVATE, SYSTEM, COMMAND)
   - `ChatMessage` : Structure complète d'un message
   - `SystemNotification` : Helpers pour créer des notifications système

2. **`ChatSerializer.hpp`** - Sérialisation réseau
   - `serialize()` : ChatMessage → bytes
   - `deserialize()` : bytes → ChatMessage

3. **`MessageService.hpp`** - Service serveur
   - Routing des messages
   - Anti-spam et validation
   - Gestion des commandes
   - Historique par scope (global/room)
   - Broadcast intelligent

4. **`NetMessage.hpp`** - Ajout du type `CHAT`
   - Nouveau MessageType::CHAT (0x06)

## 🔧 Intégration dans le Serveur

### Étape 1: Ajouter MessageService au serveur principal

Dans `server/src/main.cpp` :

```cpp
#include "../include/MessageService.hpp"

// Dans runServer()
MessageService messageService;

// Lors de la connexion d'un client
gameServer.setOnClientHello([&messageService, &gameState, ...](const sockaddr_in& addr, socklen_t addrLen) {
    // ... code existant ...
    
    // Enregistrer le joueur dans le MessageService
    messageService.registerPlayer(assignedClientId, "Player" + std::to_string(assignedClientId));
    
    // Notifier les autres joueurs
    auto recipients = messageService.broadcastSystemNotification(
        SystemNotification::playerJoined("Player" + std::to_string(assignedClientId))
    );
    
    // Envoyer les notifications
    for (int recipientId : recipients) {
        // Trouver l'adresse du client et envoyer le message
        // (voir Étape 2)
    }
});
```

### Étape 2: Gérer les messages CHAT entrants

Dans `engine/src/network/Server.cpp`, ajouter un cas dans `run()` :

```cpp
case MessageType::CHAT: {
    if (_onClientChat) {
        try {
            std::vector<uint8_t> payload(buffer + 1, buffer + bytes_received);
            ChatMessage msg = ChatSerializer::deserialize(payload);
            _onClientChat(client_addr, addr_len, msg);
        } catch (const std::exception& e) {
            std::cerr << "Erreur désérialisation CHAT: " << e.what() << std::endl;
        }
    }
    break;
}
```

Et ajouter le callback dans `Server.hpp` :

```cpp
using OnClientChatCallback = std::function<void(const sockaddr_in&, socklen_t, const ChatMessage&)>;

void setOnClientChat(OnClientChatCallback cb) {
    _onClientChat = cb;
}

private:
OnClientChatCallback _onClientChat;
```

### Étape 3: Traiter les messages dans main.cpp

```cpp
gameServer.setOnClientChat([&messageService, &gameServer, &endpointMap, &endpointKey](
    const sockaddr_in& addr, socklen_t addrLen, ChatMessage msg) {
    
    auto key = endpointKey(addr);
    auto it = endpointMap.find(key);
    if (it == endpointMap.end()) return;
    
    int clientId = it->second.clientId;
    msg.senderId = clientId;
    
    // Traiter le message et obtenir les destinataires
    std::vector<int> recipients = messageService.processMessage(msg);
    
    // Sérialiser une seule fois
    std::vector<uint8_t> payload = ChatSerializer::serialize(msg);
    std::vector<uint8_t> packet;
    packet.push_back(static_cast<uint8_t>(MessageType::CHAT));
    packet.insert(packet.end(), payload.begin(), payload.end());
    
    // Envoyer à tous les destinataires
    for (int recipientId : recipients) {
        // Trouver l'adresse du destinataire
        for (const auto& [epKey, info] : endpointMap) {
            if (info.clientId == recipientId) {
                gameServer.sendRaw(const_cast<sockaddr_in&>(info.addr), 
                                  addrLen, 
                                  packet.data(), 
                                  packet.size());
                break;
            }
        }
    }
});
```

### Étape 4: Ajouter sendRaw() dans Server

Dans `engine/include/network/Server.hpp` :

```cpp
void sendRaw(sockaddr_in& client_addr, socklen_t addr_len, 
             const void* data, size_t size);
```

Dans `engine/src/network/Server.cpp` :

```cpp
void Server::sendRaw(sockaddr_in& client_addr, socklen_t addr_len,
                     const void* data, size_t size) {
#ifdef _WIN32
    sendto(sock, reinterpret_cast<const char*>(data), 
           static_cast<int>(size), 0, 
           (struct sockaddr*)&client_addr, addr_len);
#else
    sendto(sock, data, size, 0, 
           (struct sockaddr*)&client_addr, addr_len);
#endif
}
```

## 🎮 Intégration Côté Client

### Étape 1: Créer l'interface de chat

Dans `client/include/ChatUI.hpp` :

```cpp
class ChatUI {
private:
    sf::Font font;
    std::deque<ChatMessage> messages;
    std::string inputBuffer;
    sf::Text inputText;
    std::vector<sf::Text> displayedMessages;
    bool chatVisible;
    
public:
    ChatUI();
    void addMessage(const ChatMessage& msg);
    void render(sf::RenderWindow& window);
    void handleInput(sf::Event& event);
    std::string getInputAndClear();
};
```

### Étape 2: Gérer la réception dans GuiApp

Dans `client/src/GuiApp.cpp`, ajouter un cas CHAT :

```cpp
case MessageType::CHAT: {
    std::vector<uint8_t> payload(
        static_cast<const uint8_t*>(packet.getData()) + 1,
        static_cast<const uint8_t*>(packet.getData()) + packet.getDataSize()
    );
    
    ChatMessage msg = ChatSerializer::deserialize(payload);
    chatUI.addMessage(msg);
    break;
}
```

### Étape 3: Envoyer des messages

```cpp
void GuiApp::sendChatMessage(const std::string& text) {
    ChatMessage msg;
    msg.type = ChatMessageType::GLOBAL;
    msg.senderId = playerId;
    msg.content = text;
    
    auto payload = ChatSerializer::serialize(msg);
    std::vector<uint8_t> packet;
    packet.push_back(static_cast<uint8_t>(MessageType::CHAT));
    packet.insert(packet.end(), payload.begin(), payload.end());
    
    socket.send(packet.data(), packet.size(), serverIp, serverPort);
}
```

## 📝 Commandes de Chat Supportées

| Commande | Description | Exemple |
|----------|-------------|---------|
| `/help` | Affiche l'aide | `/help` |
| `/rooms` | Liste les rooms actives | `/rooms` |
| `/whisper <pseudo> <msg>` | Message privé | `/whisper Player1 Salut!` |
| `/w <pseudo> <msg>` | Alias pour whisper | `/w Player1 Salut!` |
| `/leave` | Quitter la room actuelle | `/leave` |

## 🎯 Fonctionnalités Implémentées

- [x] **Chat global** : Tous les joueurs reçoivent les messages
- [x] **Chat de room** : Messages limités à une room
- [x] **Messages privés** : Communication 1-to-1
- [x] **Messages système** : Notifications automatiques
- [x] **Commandes** : /help, /rooms, /whisper, /leave
- [x] **Anti-spam** : Validation et rate limiting
- [x] **Historique** : Conservation des derniers messages
- [x] **Broadcast intelligent** : Routing optimisé

## 🔍 Tests

### Test 1: Chat global

```bash
# Terminal 1 : Serveur
./build/bin/r-type_server 8080

# Terminal 2 : Client 1
./build/bin/r-type_client 127.0.0.1 8080
# Taper : Bonjour tout le monde!

# Terminal 3 : Client 2
./build/bin/r-type_client 127.0.0.1 8080
# Devrait voir : [Player1]: Bonjour tout le monde!
```

### Test 2: Message privé

```bash
# Client 1 tape : /whisper Player2 Message secret
# Seul Client 2 devrait voir le message
```

### Test 3: Notification système

```bash
# Lorsqu'un client se connecte, tous devraient voir :
# [SYSTEM] Player3 a rejoint le serveur
```

## 🚀 Améliorations Futures

- [ ] Filtre de contenu (mots interdits)
- [ ] Commandes admin (/kick, /mute)
- [ ] Émojis et markdown
- [ ] Historique persistant (sauvegarde fichier)
- [ ] Channels multiples
- [ ] Statut (AFK, Busy, etc.)
- [ ] Réactions aux messages

## 📊 Structure des Fichiers

```
engine/include/network/
├── ChatMessage.hpp          # Structures de base
├── ChatSerializer.hpp       # Sérialisation
├── NetMessage.hpp          # Type CHAT ajouté

server/include/
├── MessageService.hpp      # Service serveur

client/include/
└── ChatUI.hpp              # Interface client (à créer)

client/src/
└── GuiApp.cpp              # Intégration (à modifier)
```

## 🎨 Exemple de Rendu Client

```
┌─────────────────────────────────────┐
│ [SYSTEM] Player1 a rejoint         │
│ [Player1]: Salut !                 │
│ [Player2]: Bien joué !             │
│ [SYSTEM] Partie terminée           │
│                                     │
│ > _                                │
└─────────────────────────────────────┘
```
