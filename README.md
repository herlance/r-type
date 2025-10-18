# R-Type

Authoritative multiplayer shoot'em up inspired by the classic R-Type. The codebase is split between a reusable engine (ECS, networking, serialization helpers) and gameplay layers for the server and clients.

---

## Overview

- **Language:** C++20
- **Build system:** CMake
- **Package manager:** Conan 2.x
- **Graphics:** SFML (client) 
- **Networking:** Asio-based UDP stack with custom protocol
- **Core architecture:** Entity Component System (ECS)

---

## Features

- **Authoritative server** that simulates gameplay with a fixed timestep and broadcasts world snapshots.
- **Matchmaking hub** for room/session tracking and player discovery.
- **Graphical client** rendering the game state and forwarding player inputs.
- **Reusable engine** providing ECS registry, systems (movement, collision, AI, audio, etc.), and networking utilities.
- **Cross-platform toolchain** via Conan + CMake with packaging support through CPack.

---

## Prerequisites

- CMake 3.22+
- Conan 2.x
- C++20 compiler (GCC ≥ 11, Clang ≥ 12, or MSVC 2022)
- Git and Python (recommended for convenience scripts)

---

## Install Dependencies (Conan)

From the repository root:

```bash
conan install . --output-folder=build --build=missing -s compiler.cppstd=20
```

This generates `build/conan_toolchain.cmake`, which is required during the CMake configuration step.

---

## Configure & Build (CMake)

```bash
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug -j
```

Executables are created in:

```
build/bin/r-type_server
build/bin/r-type_client
```

Pass `-DCMAKE_BUILD_TYPE=Release` to produce an optimized build.

---

## Run

```bash
# Start the authoritative UDP server
./build/bin/r-type_server <udp_port>

# Launch the graphical client (connects to localhost by default)
./build/bin/r-type_client
```

Adjust configuration or environment variables if you need to target another host or port.

---

## Tests

```bash
cd build
ctest --output-on-failure
```

---

## Packaging

```bash
cmake --build build --target package
```

The resulting archive in `build/` bundles the executables using the CPack configuration.

---

## Architecture Overview

- `engine/` provides the ECS registry, components, and systems. Gameplay code interacts with the engine via abstractions such as `GameEngine` and `EntitySnapshot`.
- `server/` hosts the authoritative `GameState`, matchmaking hub, protocol serialization, and network callbacks.
- `client/` contains the graphical SFML client and input handling.
- `docs/` stores protocol specifications and design notes.

Gameplay logic is decoupled from low-level networking or rendering concerns by relying on the engine module. The server uses ECS systems to simulate entities, while the hub coordinates sessions and rooms.

---

## Repository Layout

```
.
├── CMakeLists.txt
├── conanfile.txt
├── engine/
│   ├── include/
│   └── src/
├── server/
│   ├── include/
│   └── src/
├── client/
│   ├── include/
│   └── src/
├── docs/
├── build/            # Generated build tree
└── ressources/       # Game assets (sprites, sounds, etc.)
```

For additional details, consult documentation under `docs/` and inline comments within the source files.

---
