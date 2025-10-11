# R-Type Network Protocol Specification

**Version:** 1.0  
**Date:** October 2025  
**Authors:** R-Type Development Team  

## Table of Contents

1. [Introduction](#introduction)
2. [Protocol Overview](#protocol-overview)
3. [Message Format](#message-format)
4. [Message Types](#message-types)
5. [Connection Management](#connection-management)
6. [Game State Synchronization](#game-state-synchronization)
7. [Error Handling](#error-handling)
8. [Security Considerations](#security-considerations)
9. [Implementation Guidelines](#implementation-guidelines)

---

## Introduction

The R-Type Network Protocol is a custom UDP-based protocol designed for real-time multiplayer space shooter games. This document provides a complete specification that enables independent client implementations.

### Design Goals

- **Low Latency**: Minimize network delay for responsive gameplay
- **Reliability**: Ensure critical messages are delivered
- **Efficiency**: Optimize bandwidth usage
- **Security**: Prevent cheating and unauthorized access
- **Scalability**: Support multiple concurrent players

### Protocol Characteristics

- **Transport Layer**: UDP (User Datagram Protocol)
- **Port**: 4242 (default)
- **Endianness**: Network byte order (big-endian)
- **Character Encoding**: UTF-8 for text data

---

## Protocol Overview

### Communication Model

```
Client 1 ←→ Server ←→ Client 2
            ↕
       Game State
```

The protocol follows a client-server architecture where:
- **Server** maintains authoritative game state
- **Clients** send input commands and receive state updates
- **All game logic** is processed server-side

### Reliability Layers

The protocol implements selective reliability:

| Message Category | Delivery | Ordering |
|------------------|----------|----------|
| Input Commands | Best Effort | No |
| State Updates | Best Effort | No |
| Critical Events | Reliable | Yes |
| Connection Control | Reliable | Yes |

---

## Message Format

### Packet Structure

All packets follow this format:

```
 0                   1                   2                   3
 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|     Type      |     Flags     |           Sequence            |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                           Timestamp                           |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|           Length              |          Checksum             |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                                                               |
~                            Payload                            ~
|                                                               |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
```

### Header Fields

| Field | Size | Description |
|-------|------|-------------|
| Type | 1 byte | Message type identifier |
| Flags | 1 byte | Protocol flags (reliability, etc.) |
| Sequence | 2 bytes | Sequence number for ordering |
| Timestamp | 4 bytes | Client timestamp (milliseconds) |
| Length | 2 bytes | Payload length in bytes |
| Checksum | 2 bytes | CRC16 checksum of payload |

### Flag Bits

```
Bit 0: RELIABLE - Requires acknowledgment
Bit 1: ORDERED - Must be processed in sequence
Bit 2: COMPRESSED - Payload is compressed
Bit 3-7: Reserved (must be 0)
```

---

## Message Types

### Connection Messages

#### HELLO (0x01)
Client → Server: Initial connection request

**Payload:**
```cpp
struct HelloMessage {
    uint8_t protocolVersion;    // Protocol version (1)
    uint32_t clientId;          // Unique client identifier
    char playerName[32];        // Player name (null-terminated)
    uint32_t gameVersion;       // Client game version
};
```

**Example:**
```
Type: 0x01
Flags: 0x01 (RELIABLE)
Payload: {
    protocolVersion: 1,
    clientId: 0x12345678,
    playerName: "Player1",
    gameVersion: 0x01000000
}
```

#### WELCOME (0x02)
Server → Client: Connection accepted

**Payload:**
```cpp
struct WelcomeMessage {
    uint8_t playerId;           // Assigned player ID (1-255)
    uint32_t sessionId;         // Game session identifier
    float worldWidth;           // Game world dimensions
    float worldHeight;
    uint32_t gameSettings;      // Bit flags for game settings
};
```

#### GOODBYE (0x03)
Bidirectional: Connection termination

**Payload:**
```cpp
struct GoodbyeMessage {
    uint8_t reason;             // Disconnection reason
    char message[64];           // Optional message
};
```

**Reason Codes:**
- 0x00: Normal disconnect
- 0x01: Timeout
- 0x02: Kicked by server
- 0x03: Protocol error

### Game Input Messages

#### INPUT (0x10)
Client → Server: Player input state

**Payload:**
```cpp
struct InputMessage {
    uint8_t playerId;           // Player identifier
    uint16_t inputState;        // Bitfield of input states
    float mouseX;               // Mouse/aim X coordinate
    float mouseY;               // Mouse/aim Y coordinate
    uint32_t frameNumber;       // Client frame number
};
```

**Input State Bits:**
```
Bit 0: MOVE_LEFT
Bit 1: MOVE_RIGHT  
Bit 2: MOVE_UP
Bit 3: MOVE_DOWN
Bit 4: SHOOT_PRIMARY
Bit 5: SHOOT_SECONDARY
Bit 6-15: Reserved
```

### Game State Messages

#### GAME_STATE (0x20)
Server → Client: World state snapshot

**Payload:**
```cpp
struct GameStateMessage {
    uint32_t frameNumber;       // Server frame number
    uint16_t entityCount;       // Number of entities
    Entity entities[];          // Array of entity data
};

struct Entity {
    uint32_t entityId;          // Unique entity identifier
    uint8_t entityType;         // Entity type (player, enemy, etc.)
    float posX, posY;           // Position coordinates
    float velX, velY;           // Velocity vector
    uint16_t health;            // Health points
    uint16_t flags;             // Entity state flags
};
```

**Entity Types:**
- 0x01: Player
- 0x02: Enemy
- 0x03: Player Projectile
- 0x04: Enemy Projectile
- 0x05: Power-up
- 0x06: Obstacle

#### ENTITY_UPDATE (0x21)
Server → Client: Delta update for specific entities

**Payload:**
```cpp
struct EntityUpdateMessage {
    uint16_t updateCount;       // Number of updates
    EntityUpdate updates[];     // Array of entity updates
};

struct EntityUpdate {
    uint32_t entityId;          // Entity to update
    uint8_t updateMask;         // Which fields to update
    // Variable fields based on updateMask
};
```

**Update Mask Bits:**
```
Bit 0: POSITION
Bit 1: VELOCITY
Bit 2: HEALTH
Bit 3: FLAGS
Bit 4-7: Reserved
```

### Game Event Messages

#### ENTITY_SPAWN (0x30)
Server → Client: New entity created

**Payload:**
```cpp
struct EntitySpawnMessage {
    uint32_t entityId;          // New entity ID
    uint8_t entityType;         // Entity type
    float posX, posY;           // Initial position
    float velX, velY;           // Initial velocity
    uint16_t health;            // Initial health
    uint16_t flags;             // Initial flags
};
```

#### ENTITY_DESTROY (0x31)
Server → Client: Entity destroyed

**Payload:**
```cpp
struct EntityDestroyMessage {
    uint32_t entityId;          // Destroyed entity ID
    uint8_t reason;             // Destruction reason
    float posX, posY;           // Final position (for effects)
};
```

**Destruction Reasons:**
- 0x00: Hit by projectile
- 0x01: Out of bounds
- 0x02: Time limit
- 0x03: Player quit

#### SCORE_UPDATE (0x32)
Server → Client: Player score changed

**Payload:**
```cpp
struct ScoreUpdateMessage {
    uint8_t playerId;           // Player whose score changed
    uint32_t newScore;          // New score value
    uint16_t scoreReason;       // Reason for score change
};
```

### Control Messages

#### PING (0x40)
Bidirectional: Latency measurement

**Payload:**
```cpp
struct PingMessage {
    uint32_t timestamp;         // Sender timestamp
    uint32_t sequence;          // Ping sequence number
};
```

#### PONG (0x41)
Response to PING

**Payload:**
```cpp
struct PongMessage {
    uint32_t originalTimestamp; // From PING message
    uint32_t sequence;          // From PING message
    uint32_t responseTimestamp; // Responder timestamp
};
```

#### ACK (0x42)
Acknowledgment for reliable messages

**Payload:**
```cpp
struct AckMessage {
    uint16_t sequenceNumber;    // Acknowledged sequence
    uint8_t messageType;        // Original message type
};
```

---

## Connection Management

### Connection Establishment

```mermaid
sequenceDiagram
    Client->>Server: HELLO
    Server->>Client: WELCOME
    Note over Client,Server: Connection established
    Client->>Server: Input messages
    Server->>Client: Game state updates
```

1. **Client** sends HELLO with player information
2. **Server** validates and responds with WELCOME
3. **Both** parties begin exchanging game messages

### Heartbeat Mechanism

- **PING** messages sent every 5 seconds
- **Connection timeout** after 30 seconds without response
- **PONG** responses maintain connection

### Graceful Disconnection

```mermaid
sequenceDiagram
    Client->>Server: GOODBYE
    Server->>Client: GOODBYE (ACK)
    Note over Client,Server: Connection closed
```

---

## Game State Synchronization

### Client-Side Prediction

1. **Client** sends input and applies it locally
2. **Server** validates and responds with authoritative state
3. **Client** reconciles differences

### Server Authority

- **All game logic** executed on server
- **Client inputs** are suggestions, not commands
- **Server state** is always authoritative

### Delta Compression

Only changed data is transmitted:

```cpp
// Instead of full entity state
struct Entity { float x, y, vx, vy; uint16_t health; };

// Send only changes
struct EntityDelta {
    uint32_t id;
    uint8_t mask;  // Which fields changed
    // Only changed fields follow
};
```

---

## Error Handling

### Packet Validation

```cpp
bool validatePacket(const Packet& packet) {
    // Size validation
    if (packet.length > MAX_PACKET_SIZE) return false;
    
    // Checksum validation
    if (calculateChecksum(packet.payload) != packet.checksum) return false;
    
    // Sequence validation (for ordered messages)
    if (packet.flags & ORDERED && packet.sequence <= lastSequence) return false;
    
    return true;
}
```

### Error Codes

| Code | Name | Description |
|------|------|-------------|
| 0x00 | SUCCESS | No error |
| 0x01 | INVALID_PACKET | Malformed packet |
| 0x02 | UNSUPPORTED_VERSION | Protocol version mismatch |
| 0x03 | SERVER_FULL | Server at capacity |
| 0x04 | AUTHENTICATION_FAILED | Invalid credentials |
| 0x05 | RATE_LIMITED | Too many packets |

### Timeout Handling

- **Acknowledgment timeout**: 1 second
- **Retransmission limit**: 3 attempts
- **Connection timeout**: 30 seconds

---

## Security Considerations

### Anti-Cheat Measures

1. **Server-side validation** of all game actions
2. **Rate limiting** to prevent packet flooding
3. **Sequence number tracking** to prevent replay attacks
4. **Checksum validation** to detect packet corruption

### Input Validation

```cpp
bool validateInput(const InputMessage& input) {
    // Check for impossible input combinations
    if ((input.inputState & MOVE_LEFT) && (input.inputState & MOVE_RIGHT)) {
        return false;  // Can't move left and right simultaneously
    }
    
    // Validate mouse coordinates
    if (input.mouseX < 0 || input.mouseX > WORLD_WIDTH) return false;
    if (input.mouseY < 0 || input.mouseY > WORLD_HEIGHT) return false;
    
    return true;
}
```

### DoS Protection

- **Rate limiting**: Maximum 60 packets per second per client
- **Connection limits**: Maximum connections per IP address
- **Packet size limits**: Maximum 1KB per packet

---

## Implementation Guidelines

### Client Implementation

```cpp
class RTypeClient {
    UDPSocket socket;
    uint16_t nextSequence = 1;
    
public:
    bool connect(const std::string& serverIP, uint16_t port);
    void sendInput(const InputState& input);
    void processServerMessage(const Packet& packet);
    void update(float deltaTime);
};
```

### Server Implementation

```cpp
class RTypeServer {
    UDPSocket socket;
    std::vector<ConnectedClient> clients;
    GameState gameState;
    
public:
    bool start(uint16_t port);
    void processClientMessage(const Packet& packet, const Address& sender);
    void updateGameState(float deltaTime);
    void broadcastGameState();
};
```

### Message Serialization

```cpp
class MessageSerializer {
public:
    static std::vector<uint8_t> serialize(const Message& msg);
    static Message deserialize(const std::vector<uint8_t>& data);
    
private:
    static void writeFloat(std::vector<uint8_t>& buffer, float value);
    static float readFloat(const uint8_t* buffer, size_t& offset);
};
```

### Threading Considerations

- **Network I/O**: Separate thread for socket operations
- **Game Logic**: Main thread for deterministic updates
- **Message Queues**: Thread-safe queues for inter-thread communication

### Performance Optimization

1. **Object Pooling**: Reuse message objects
2. **Batch Processing**: Process multiple messages per frame
3. **Delta Compression**: Only send changed data
4. **Priority Queues**: Critical messages first

---

## Example Implementation

### Basic Client

```cpp
#include "rtype_protocol.h"

int main() {
    RTypeClient client;
    
    // Connect to server
    if (!client.connect("127.0.0.1", 4242)) {
        std::cerr << "Failed to connect to server\n";
        return 1;
    }
    
    // Game loop
    while (client.isConnected()) {
        // Process input
        InputState input = getInputState();
        client.sendInput(input);
        
        // Process network messages
        client.update(16.67f);  // 60 FPS
        
        // Render game state
        render(client.getGameState());
        
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
    
    client.disconnect();
    return 0;
}
```

### Message Handling

```cpp
void RTypeClient::processMessage(const Packet& packet) {
    switch (packet.type) {
        case MSG_WELCOME:
            handleWelcome(packet);
            break;
            
        case MSG_GAME_STATE:
            handleGameState(packet);
            break;
            
        case MSG_ENTITY_SPAWN:
            handleEntitySpawn(packet);
            break;
            
        case MSG_ENTITY_DESTROY:
            handleEntityDestroy(packet);
            break;
            
        default:
            std::cerr << "Unknown message type: " << packet.type << std::endl;
    }
}
```

---

## Conclusion

This protocol specification provides a complete foundation for implementing R-Type compatible clients and servers. The design prioritizes real-time performance while maintaining reliability for critical game events.

For questions or clarifications regarding this specification, please contact the R-Type development team.

**Document Version**: 1.0  
**Last Updated**: October 2025  
**Next Review**: December 2025