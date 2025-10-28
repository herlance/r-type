<<<<<<< HEAD
# RFC – R-Type Network Protocol
=======
<Esc>
:wq# RFC – Protocole réseau R-Type
>>>>>>> d34d0709a16383a4cc1fd4c147ebca96ee31a7ee

## 1. Introduction
This document describes the communication protocol between the R-Type game client and server. It defines the message types, packet formats, and exchange sequences.

## 2. Message Types

```cpp
enum class MessageType : uint8_t {
	HELLO, // Client connection request
	HELLO_ACK, // Acknowledgment
	DISCONNECT, // Disconnection
	SNAPSHOT, // Game state (sent regularly)
	INPUT, // Player action (shooting, movement, etc.)
};

## 3. Packet Format

Each message is structured as follows:

```cpp
struct Message {
	MessageType type; // Message type
	uint16_t length; // Payload size
	uint8_t payload[]; // Type-specific data
};

- The `type` field indicates the nature of the message.
- The `length` field specifies the size of the data.
- The `payload` field contains the data (e.g., positions, actions, etc.).

## 4. Specification of Main Messages

### HELLO
- Sent by the client to the server to request a connection.
- Payload: Player ID, protocol version.

### HELLO_ACK
- Server response to a connection or action request.
- Payload: Success or error code.

### SNAPSHOT
- Sent by the server to all clients to synchronize the game state.
- Payload: List of entities, positions, states.

### INPUT
- Sent by the client to indicate an action (shoot, move).
- Payload: Action type, parameters.

## 5. Typical Exchange Sequence

1. The client sends a HELLO message.
2. The server responds with HELLO_ACK.
3. The server periodically sends SNAPSHOTs.
4. The client sends INPUTs based on user input.

## 6. Error Handling

- Any malformed or unrecognized message should result in the sending of an error message. ERROR message.
- Error codes are defined in a table (to be completed according to the project).

## 7. Changes

Any changes to the protocol must be documented in this RFC file and synchronized with the source code.