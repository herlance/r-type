# Developer Documentation

## Table of Contents

1. [Architecture Overview](#architecture-overview)
2. [Core Systems](#core-systems)
3. [Component Design](#component-design)
4. [Network Architecture](#network-architecture)
5. [Performance Considerations](#performance-considerations)
6. [Development Guidelines](#development-guidelines)

## Architecture Overview

### High-Level Architecture

The R-Type Engine follows a layered architecture designed for modularity, performance, and maintainability:

```
┌───────────────────────────────────────────────────────┐
│                    Game Layer                         │
│  ┌─────────────┐ ┌─────────────┐ ┌─────────────┐     │
│  │   Gameplay  │ │     UI      │ │   Network   │     │
│  │   Systems   │ │   Systems   │ │   Systems   │     │
│  └─────────────┘ └─────────────┘ └─────────────┘     │
├───────────────────────────────────────────────────────┤
│                    ECS Core                           │
│  ┌─────────────────────────────────────────────────┐ │
│  │              Registry                           │ │
│  │  ┌─────────┐ ┌─────────┐ ┌─────────┐           │ │
│  │  │Entities │ │Components│ │ Systems │           │ │
│  │  └─────────┘ └─────────┘ └─────────┘           │ │
│  └─────────────────────────────────────────────────┘ │
├───────────────────────────────────────────────────────┤
│                Platform Layer                         │
│  ┌─────────────┐ ┌─────────────┐ ┌─────────────┐     │
│  │    SFML     │ │   Network   │ │  Threading  │     │
│  │ (Graphics)  │ │   (Asio)    │ │  (std::)    │     │
│  └─────────────┘ └─────────────┘ └─────────────┘     │
└───────────────────────────────────────────────────────┘
```

### Design Principles

1. **Separation of Concerns**: Each system handles a specific aspect of the game
2. **Data-Oriented Design**: Components are pure data, systems are pure logic
3. **Performance First**: Memory-friendly layouts and efficient algorithms
4. **Network Transparency**: Components can be synchronized automatically

## Core Systems

### Registry System

The Registry is the heart of the ECS architecture:

```cpp
class Registry {
    // Entity management
    std::vector<Entity> _aliveEntities;
    Entity _nextEntityId;
    
    // Component storage
    std::unordered_map<std::type_index, std::any> _componentArrays;
    
    // System management
    std::vector<std::shared_ptr<System>> _systems;
};
```

**Responsibilities:**
- Entity lifecycle management
- Component storage and retrieval
- System coordination and updates
- Memory management for components

### Entity System

Entities are lightweight identifiers:

```cpp
class Entity {
    int _id;
public:
    explicit Entity(int id) : _id(id) {}
    int getId() const { return _id; }
};
```

**Design Rationale:**
- Minimal memory footprint
- Type-safe entity references
- Easy debugging and logging

### Component Architecture

Components follow strict data-only design:

```cpp
// Good: Pure data component
class PositionComponent : public Component {
private:
    float _x, _y;
public:
    PositionComponent(float x, float y) : _x(x), _y(y) {}
    // Getters and setters only
};

// Bad: Logic in component
class BadComponent : public Component {
    void update() { /* Logic should be in systems */ }
};
```

**Component Categories:**

1. **Core Components**: Position, Velocity, Transform
2. **Rendering Components**: Sprite, Animation, RenderState
3. **Gameplay Components**: Health, Weapon, AI, Collision
4. **Network Components**: NetworkId, Synchronization flags

## Network Architecture

### Network Design Philosophy

The engine uses a client-server architecture with authoritative server:

```
Client A ←→ Server ←→ Client B
         ↕
    Game State
```

**Key Features:**
- UDP-based communication for low latency
- Reliable packet delivery for critical messages
- Client-side prediction for responsiveness
- Server-side validation for security

### Packet Structure

```cpp
struct PacketHeader {
    uint8_t type;           // Message type
    uint16_t sequence;      // Sequence number
    uint32_t timestamp;     // Client timestamp
    uint8_t flags;          // Reliability, etc.
};
```

### Message Types

1. **Input Messages**: Player actions (move, shoot)
2. **State Messages**: World state snapshots
3. **Event Messages**: Game events (explosions, scores)
4. **Control Messages**: Connection, disconnection

## Performance Considerations

### Memory Layout

Components are stored in contiguous arrays for cache efficiency:

```cpp
template<typename T>
class ComponentArray {
    std::vector<std::shared_ptr<T>> _data;
    std::unordered_map<size_t, size_t> _entityToIndex;
};
```

### System Update Optimization

Systems iterate through components efficiently:

```cpp
void MovementSystem::update(float deltaTime, Registry& registry) {
    // Cache-friendly iteration
    for (Entity entity : registry.getAliveEntities()) {
        auto pos = registry.getComponent<PositionComponent>(entity);
        auto vel = registry.getComponent<VelocityComponent>(entity);
        
        if (pos && vel) {
            // Update logic
            pos->setX(pos->getX() + vel->getVx() * deltaTime);
            pos->setY(pos->getY() + vel->getVy() * deltaTime);
        }
    }
}
```

### Network Optimization

- **Delta Compression**: Only send changed data
- **Prediction**: Client-side prediction reduces perceived latency
- **Batching**: Multiple updates in single packet
- **Priority System**: Critical updates get higher priority

## Development Guidelines

### Adding New Components

1. **Create Header File**:
```cpp
// include/components/MyComponent.hpp
class MyComponent : public Component {
private:
    // Private data members
public:
    // Constructor and accessors only
};
```

2. **Create Implementation**:
```cpp
// src/components/MyComponent.cpp
#include "components/MyComponent.hpp"

MyComponent::MyComponent(/* params */) : /* initialization */ {}
// Implement accessors
```

3. **Register Component**:
```cpp
registry.registerComponent<MyComponent>();
```

### Adding New Systems

1. **Create System Class**:
```cpp
class MySystem : public System {
public:
    void update(float deltaTime, Registry& registry) override;
};
```

2. **Implement Logic**:
```cpp
void MySystem::update(float deltaTime, Registry& registry) {
    // Process entities with required components
    for (Entity entity : registry.getAliveEntities()) {
        // System logic here
    }
}
```

3. **Register System**:
```cpp
auto mySystem = std::make_shared<MySystem>();
registry.addSystem(mySystem);
```

### Testing Guidelines

1. **Unit Tests**: Test individual components and systems
2. **Integration Tests**: Test system interactions
3. **Performance Tests**: Verify performance requirements
4. **Network Tests**: Test with simulated latency and packet loss

### Code Style

- **Naming**: PascalCase for classes, camelCase for variables
- **Files**: One class per file, matching class name
- **Includes**: Minimal includes, use forward declarations
- **Documentation**: Doxygen comments for public APIs

### Debugging Tools

The engine provides several debugging utilities:

```cpp
// Entity debugging
void debugEntity(Entity entity, Registry& registry);

// Component inspection
template<typename T>
void debugComponent(const T& component);

// System profiling
class SystemProfiler {
    void beginFrame();
    void endSystem(const std::string& name);
    void endFrame();
};
```

### Performance Profiling

Use the built-in profiler to identify bottlenecks:

```cpp
// In main game loop
profiler.beginFrame();
for (auto& system : systems) {
    profiler.beginSystem(system->getName());
    system->update(deltaTime, registry);
    profiler.endSystem(system->getName());
}
profiler.endFrame();
```

## Thread Safety

The engine is designed for single-threaded operation with specific threading guidelines:

- **Main Thread**: Game logic and rendering
- **Network Thread**: Packet processing (isolated)
- **Audio Thread**: Sound processing (isolated)

**Threading Rules:**
1. Registry access only from main thread
2. Network operations isolated to network thread
3. Use lock-free queues for inter-thread communication

## Memory Management

### Component Lifecycle

Components are managed through shared_ptr for automatic cleanup:

```cpp
// Creation
auto component = std::make_shared<PositionComponent>(x, y);
registry.addComponent(entity, component);

// Automatic cleanup when entity is destroyed
registry.killEntity(entity); // All components automatically cleaned up
```

### Memory Pools

For high-frequency allocations, consider memory pools:

```cpp
template<typename T>
class MemoryPool {
    std::vector<T> _pool;
    std::stack<T*> _available;
public:
    T* acquire();
    void release(T* obj);
};
```

This architecture ensures maintainable, performant, and scalable game engine development.