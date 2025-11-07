1. Network Protocol (Protocol / NetMessage)
General Description

The network protocol defines the message types used by R-Type and their specifications. It standardizes communication between the server and clients.

Message Types (MessageType)
MessageType Description Size
HELLO Greeting message sent by the client 17
HELLO_ACK HELLO acknowledgment 2
INPUT User input (movements, shooting, etc.) 4
SNAPSHOT Full snapshot of game entities Variable
DISCONNECT Disconnection notification 1

Message Specifications (MessageSpec)

Each message has:

name: Message name

size: Fixed message size in bytes (0 if variable)

Protocol Class

Provides:

A map of message types to their specifications.

The getSpec() method is used to retrieve information about a message.

The printDoc() method displays message documentation.

## 2. Serialization.hpp / serializer.cpp

**Description :**
Provides message structures and functions to serialize/deserialize:

**Message structures:**

* `HelloMsg`: `playerName`, `version`
* `InputMsg`: `playerId`, `shoot`, `dx`, `dy`
* `EntitySnapshot`: `id`, `type`, `x`, `y`, `health`, `spriteId`, `visible`
* `SnapshotMsg`: `entityCount`, `entities`

**Serializer class (static):**

* `serializeHello` / `deserializeHello`
* `serializeInput` / `deserializeInput`
* `serializeSnapshot` / `deserializeSnapshot`

Each function converts structures into binary buffers or vice versa.

## 3. Server.hpp / Server.cpp

**Description:**
UDP server for R-Type: receives client messages and sends responses or snapshots.

**Features:**

* Constructor: socket creation, port binding, timeout configuration.
* `run()`: main loop for receiving and processing messages.
* `stop()`: closes the socket.
* `sendWelcome()`: sends HELLO_ACK.
* `sendSnapshot()`: sends a serialized snapshot.
* Callbacks: `_onClientHello`, `_onClientInput`, `_onClientDisconnect`.

**Messages processed:**

* HELLO → HELLO_ACK
* INPUT → `_onClientInput` callback
* DISCONNECT → `_onClientDisconnect` callback

## 4. UdpSocket.hpp / UdpSocket.cpp

**Description:**
Class for managing a non-blocking UDP socket: creation, binding, sending, receiving, and closing.

**Features:**

* `UdpSocket()`: Constructor, creation, and non-blocking mode.
* `~UdpSocket()`: Destructor, closing the socket.
* `bindSocket(int port)`: Binds the socket to a port.
* `sendTo(buffer, host, port)`: Sends data to a client. * `receiveFrom(buffer, senderHost, senderPort)`: Receives data from a client.
* `closeSocket()`: Closes the socket.

**Attributes:**

* `sockfd`: Socket descriptor
* `isbounded`: Indicates whether the socket is bound.
