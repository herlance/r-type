                       R-Type Game Engine — Technical Documentation
  1. Overview

   The R-Type Game Engine is a modular, high-performance engine designed for real-time multiplayer arcade shooters.
    It is structured around a pure ECS (Entity Component System) architecture to ensure clean separation of data, logic, and rendering, and to support efficient synchronization in networked environments.
    The engine powers the R-Type multiplayer game and is designed to support additional 2D arcade-style projects through reusable systems and components.

  2. Core Principles

    ECS Architecture (Entity = ID, Components = data only, Systems = logic only)
    Server-Authoritative Multiplayer
    UDP-based real-time networking
    Cross-platform build system
    Data-oriented & modular design
    Decoupled rendering pipeline (SFML)

  3. Architecture Overview

3.1 Entity Component System
    Element	               Description
    Entity	               Unique ID, no data
    Component	           Pure data container (Position, Velocity, Sprite, etc.)
    System	               Operates on entities owning specific components

3.2 Internal Layers

    Layer	                   Responsibility
    Game Layer	               Game rules, spawning, behavior logic
    Systems	                   Input, Movement, Physics, Rendering, Networking
    ECS Core	               Registry, Entity management, Component store
    Platform Layer	           OS, Networking, SFML, Threading

  4. Features
    -Modular ECS runtime
    -Efficient entity registry
    -Real-time update loop
    -UDP-based multiplayer layer
    -Predictable component architecture
    -Portable build system (CMake)
    -SFML rendering backend
    -Deterministic fixed-timestep updates
    -Debug-friendly component API

  5. Engine Components

5.1 Registry System

    Manages:
    -Entity creation/destruction
    -Component storage & access
    -System execution and update order

5.2 Components

    Pure data units, e.g.: Position,Velocity,Sprite,Hitbox,Health and NetworkSync

5.3 Systems

    -Logic modules triggered per frame, e.g.:
    -InputSystem
    -MovementSystem
    -CollisionSystem
    -RenderSystem (client-side)
    -NetworkSystem (server & client)
    -Cleanup/DeadEntitySystem

  6. Usage Example

     #include "engine/Registry.hpp"
     #include "components/PositionComponent.hpp"

// Engine init
Registry registry;
registry.registerComponent<PositionComponent>();

// Spawn player
Entity player = registry.spawnEntity();

// Add components
auto pos = std::make_shared<PositionComponent>(100.f, 200.f);
registry.addComponent(player, pos);

// Game loop update
registry.updateSystems(deltaTime);

  7. Networking Model

*UDP transport
    -Client → server: inputs only
    -Server → clients: world state + events
    -Client performs prediction
    -Server performs authoritative reconciliation
    -Graceful disconnect / timeout handling

  8. Error Handling & Logging

    -Central logging utility (info/warning/error)
    -Graceful handling of network disconnects
    -Entity safety checks (invalid access → ignored / warning)
    -Debug mode: verbose ECS assertions

  9. Memory & Performance

*Allocation Strategy
    -Entities stored as handles/IDs
    -Components stored contiguously for cache locality
    -Avoid dynamic allocation inside systems

*Optimization Practices

    -Data-oriented design
    -No virtual inheritance in ECS core
    -Batch processing of components
    -Optional preallocation based on expected entity count

  10. Threading Model

      Component	             Threading
      Game logic	         Single-threaded deterministic loop
      Networking	         Separate thread for UDP I/O
      Rendering	             Client-side graphical thread
      Async tasks	         Worker utilities (optional)

Thread-safe queues are used for cross-thread message passing.