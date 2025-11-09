 R-Type

Authoritative multiplayer shoot'em up inspired by the classic R-Type. The codebase is split between a reusable engine (ECS, networking, serialization helpers) and gameplay layers for the server and clients.

 Overview

- Language: C++20
- Build system: CMake
- Package manager: Conan 2.x
- Graphics: SFML (client) 
- Networking: Asio-based UDP stack with custom protocol
- Core architecture: Entity Component System (ECS)


 Features

- Authoritative server: that simulates gameplay with a fixed timestep and broadcasts world snapshots.
- Matchmaking hub: for room/session tracking and player discovery.
- Graphical client: rendering the game state and forwarding player inputs.
- Reusable engine: providing ECS registry, systems (movement, collision, AI, audio, etc.), and networking utilities.
- Cross-platform toolchain : via Conan + CMake with packaging support through CPack.


 Prerequisites

- CMake 3.22+
- Conan 2.x
- C++20 compiler (GCC ≥ 11, Clang ≥ 12, or MSVC 2022)
- Git and Python (recommended for convenience scripts)

 Install Dependencies (Conan)

From the repository root:
  conan install . --output-folder=build --build=missing -s compiler.cppstd=20
  This generates `build/conan_toolchain.cmake`, which is required during the CMake configuration step.

Configure & Build (CMake)
   cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Debug
   cmake --build build --config Debug -j

Executables are created in: 
  build/bin/r-type_server
  build/bin/r-type_client


Pass `-DCMAKE_BUILD_TYPE=Release` to produce an optimized build.

   Run
 *Start the authoritative UDP server
   ./build/bin/r-type_server <udp_port>
 *Launch the graphical client (connects to localhost by default)
   ./build/bin/r-type_client

Adjust configuration or environment variables if you need to target another host or port.

Tests

Le projet R-Type inclut une suite complète de tests unitaires utilisant pour valider le moteur ECS, les systèmes de jeu, et la sérialisation réseau.

Manual Game Testing

 1. Testing the Server
 Terminal 1: Launch the server on port 4240
./build/bin/r-type_server 4240

The server should display:
[Server] Listening on UDP port 4240
[GameState] Initializing game...

2. Testing the Client

Local Testing (Same Machine)

 Terminal 2: Launch the client locally
./build/bin/r-type_client 127.0.0.1 4240

 Network Testing (Different Machines)

On the server machine:
1. Find your local IP address:

 Linux/macOS
   ip addr show  # or: ifconfig
   
 Windows
   ipconfig

   Look for your local IP (e.g., `192.168.1.10`)

2. Ensure port 4240 is open in your firewall

On client machines:**

Replace SERVER_IP with the server's actual IP address
./build/bin/r-type_client 192.168.1.10 4240


Gameplay tests to perform:
- Spaceship movement (arrow keys)
- Projectile firing (Space bar)
- Enemy collisions
- Power-up collection
- Score and lives display
- Game Over screen after losing all lives

Restart functionality: Resets score to 0, restores initial number of lives (3 lives), returns spaceship to starting position (left edge of screen), resets player weapons (removes collected power-ups), clears the game screen (removes enemies, projectiles, and visual effects), restarts the level from the beginning, resumes automatic background scrolling, reactivates enemy wave spawn system, automatically closes Game Over screen and restarts the game immediately

3. Testing Multiplayer

Local Multiplayer (Same Machine)

Launch multiple clients simultaneously:
Terminal 3: Client 2
./build/bin/r-type_client 127.0.0.1 4240
Terminal 4: Client 3
./build/bin/r-type_client 127.0.0.1 4240

Network Multiplayer (Different Machines)

From each client machine, connect using the server's IP:
 On Client Machine 1
./build/bin/r-type_client 192.168.1.10 4240

 On Client Machine 2
./build/bin/r-type_client 192.168.1.10 4240

 On Client Machine 3
./build/bin/r-type_client 192.168.1.10 4240

Multiplayer tests:
- Player synchronization (mutual visibility)
- Movement consistency across clients
- Individual score display for each player
- Independent Game Over handling (one player can lose while others continue)
- Individual restart: each player can restart their own game without affecting other connected players
- Network latency handling: verify smooth gameplay over LAN connection
- Connection stability: test with clients on different machines simultaneously

Network shooting:
- Ensure all machines are on the same network (LAN)
- Verify firewall allows UDP traffic on port 4240
- Check that the server IP address is correct and reachable (`ping SERVER_IP`)
- Confirm the server is running before launching clients