# API Reference Guide

This comprehensive guide covers the R-Type Engine's public API, providing detailed information about components, systems, and core functionality for advanced developers.

## Table of Contents

1. [Core Architecture](#core-architecture)
2. [Registry API](#registry-api)
3. [Component API](#component-api)
4. [System API](#system-api)
5. [Built-in Components](#built-in-components)
6. [Built-in Systems](#built-in-systems)
7. [Error Handling](#error-handling)
8. [Performance Guidelines](#performance-guidelines)
9. [Extension Points](#extension-points)

---

## Core Architecture

### Entity-Component-System Overview

The R-Type Engine implements a pure ECS architecture where:

- **Entities** are unique identifiers (lightweight integers)
- **Components** are data containers (no logic)
- **Systems** contain logic and operate on components

```cpp
// Typical ECS workflow
Registry registry;
registry.registerComponent<PositionComponent>();
registry.registerComponent<VelocityComponent>();

Entity entity = registry.spawnEntity();
auto pos = std::make_shared<PositionComponent>(100.0f, 200.0f);
auto vel = std::make_shared<VelocityComponent>(10.0f, -5.0f);

registry.addComponent(entity, pos);
registry.addComponent(entity, vel);

MovementSystem movementSystem;
movementSystem.update(deltaTime, registry);
```

### Core Types

```cpp
// Entity identifier type
using Entity = std::size_t;

// Base component interface
class Component {
public:
    virtual ~Component() = default;
};

// Base system interface
class System {
public:
    virtual ~System() = default;
    virtual void update(float deltaTime, Registry& registry) = 0;
};
```

---

## Registry API

The `Registry` class is the central hub for entity and component management.

### Class Definition

```cpp
class Registry {
public:
    // Entity management
    Entity spawnEntity();
    void killEntity(Entity entity);
    bool isEntityAlive(Entity entity) const;
    
    // Component management
    template<typename T>
    void registerComponent();
    
    template<typename T>
    void addComponent(Entity entity, std::shared_ptr<T> component);
    
    template<typename T>
    void removeComponent(Entity entity);
    
    template<typename T>
    std::shared_ptr<T> getComponent(Entity entity) const;
    
    template<typename T>
    bool hasComponent(Entity entity) const;
    
    template<typename T>
    const std::unordered_map<Entity, std::shared_ptr<Component>>& 
    getComponents() const;
    
    // Utility methods
    void clear();
    std::size_t getEntityCount() const;
    std::size_t getComponentCount() const;
};
```

### Entity Management

#### Spawning Entities

```cpp
Entity Registry::spawnEntity()
```

Creates a new entity and returns its unique identifier.

**Returns:** Unique entity ID
**Thread Safety:** Not thread-safe
**Complexity:** O(1) amortized

**Example:**
```cpp
Registry registry;
Entity player = registry.spawnEntity();
Entity enemy = registry.spawnEntity();

std::cout << "Player entity: " << player << std::endl;  // Output: Player entity: 1
std::cout << "Enemy entity: " << enemy << std::endl;    // Output: Enemy entity: 2
```

#### Destroying Entities

```cpp
void Registry::killEntity(Entity entity)
```

Removes an entity and all its associated components.

**Parameters:**
- `entity`: Entity ID to destroy

**Complexity:** O(C) where C is the number of component types
**Side Effects:** All components associated with the entity are removed

**Example:**
```cpp
Entity entity = registry.spawnEntity();
registry.addComponent(entity, std::make_shared<PositionComponent>(0, 0));

registry.killEntity(entity);
// Entity and all its components are now removed
```

#### Entity Validation

```cpp
bool Registry::isEntityAlive(Entity entity) const
```

Checks if an entity is currently active in the registry.

**Parameters:**
- `entity`: Entity ID to check

**Returns:** `true` if entity exists, `false` otherwise
**Complexity:** O(1)

### Component Management

#### Component Registration

```cpp
template<typename T>
void Registry::registerComponent()
```

Registers a component type with the registry. Must be called before using the component type.

**Template Parameters:**
- `T`: Component type (must inherit from `Component`)

**Throws:** `std::runtime_error` if component type is already registered
**Complexity:** O(1)

**Example:**
```cpp
// Register components before use
registry.registerComponent<PositionComponent>();
registry.registerComponent<VelocityComponent>();
registry.registerComponent<HealthComponent>();
```

#### Adding Components

```cpp
template<typename T>
void Registry::addComponent(Entity entity, std::shared_ptr<T> component)
```

Associates a component instance with an entity.

**Template Parameters:**
- `T`: Component type

**Parameters:**
- `entity`: Target entity ID
- `component`: Shared pointer to component instance

**Throws:** `std::runtime_error` if component type not registered
**Complexity:** O(1) average, O(n) worst case

**Example:**
```cpp
Entity entity = registry.spawnEntity();
auto position = std::make_shared<PositionComponent>(100.0f, 200.0f);

registry.addComponent(entity, position);

// Component can be accessed later
auto retrievedPos = registry.getComponent<PositionComponent>(entity);
```

#### Removing Components

```cpp
template<typename T>
void Registry::removeComponent(Entity entity)
```

Removes a specific component type from an entity.

**Template Parameters:**
- `T`: Component type to remove

**Parameters:**
- `entity`: Target entity ID

**Complexity:** O(1) average

**Example:**
```cpp
// Remove specific component
registry.removeComponent<VelocityComponent>(entity);

// Entity still exists but no longer has velocity
bool hasVelocity = registry.hasComponent<VelocityComponent>(entity);  // false
```

#### Retrieving Components

```cpp
template<typename T>
std::shared_ptr<T> Registry::getComponent(Entity entity) const
```

Retrieves a component of the specified type from an entity.

**Template Parameters:**
- `T`: Component type to retrieve

**Parameters:**
- `entity`: Target entity ID

**Returns:** Shared pointer to component, or `nullptr` if not found
**Complexity:** O(1) average

**Example:**
```cpp
auto position = registry.getComponent<PositionComponent>(entity);
if (position) {
    float x = position->getX();
    float y = position->getY();
    std::cout << "Position: (" << x << ", " << y << ")" << std::endl;
} else {
    std::cout << "Entity has no position component" << std::endl;
}
```

#### Component Queries

```cpp
template<typename T>
bool Registry::hasComponent(Entity entity) const
```

Checks if an entity has a specific component type.

**Template Parameters:**
- `T`: Component type to check

**Parameters:**
- `entity`: Target entity ID

**Returns:** `true` if entity has the component, `false` otherwise
**Complexity:** O(1) average

```cpp
template<typename T>
const std::unordered_map<Entity, std::shared_ptr<Component>>& 
Registry::getComponents() const
```

Retrieves all components of a specific type across all entities.

**Template Parameters:**
- `T`: Component type to retrieve

**Returns:** Reference to the component map
**Complexity:** O(1)
**Usage:** Primarily for system iteration

**Example:**
```cpp
// System processing all position components
const auto& positions = registry.getComponents<PositionComponent>();
for (const auto& [entity, component] : positions) {
    auto pos = std::dynamic_pointer_cast<PositionComponent>(component);
    if (pos) {
        // Process position component
        processPosition(entity, pos);
    }
}
```

### Utility Methods

#### Registry Statistics

```cpp
std::size_t Registry::getEntityCount() const
std::size_t Registry::getComponentCount() const
```

Get the current number of active entities or total components.

**Returns:** Count of entities or components
**Complexity:** O(1) for entities, O(C) for components where C is component types

```cpp
void Registry::clear()
```

Removes all entities and components from the registry.

**Complexity:** O(E×C) where E is entities and C is component types
**Side Effects:** Registry returns to initial state

---

## Component API

### Base Component Class

All components must inherit from the base `Component` class:

```cpp
class Component {
public:
    virtual ~Component() = default;
    
    // Optional: Component type identification
    virtual std::string getTypeName() const { return "Component"; }
};
```

### Component Design Patterns

#### Data-Only Components

Components should contain only data, no logic:

```cpp
class PositionComponent : public Component {
public:
    PositionComponent(float x, float y) : _x(x), _y(y) {}
    
    // Getters
    float getX() const { return _x; }
    float getY() const { return _y; }
    
    // Setters
    void setX(float x) { _x = x; }
    void setY(float y) { _y = y; }
    void setPosition(float x, float y) { _x = x; _y = y; }
    
    std::string getTypeName() const override { return "PositionComponent"; }

private:
    float _x, _y;  // Private data with public accessors
};
```

#### Validation in Components

Components can include validation logic in setters:

```cpp
class HealthComponent : public Component {
public:
    explicit HealthComponent(int maxHealth = 100) 
        : _maxHealth(std::max(1, maxHealth)), _currentHealth(_maxHealth) {}
    
    void takeDamage(int damage) {
        if (damage > 0) {
            _currentHealth = std::max(0, _currentHealth - damage);
        }
    }
    
    void heal(int amount) {
        if (amount > 0) {
            _currentHealth = std::min(_maxHealth, _currentHealth + amount);
        }
    }
    
    // Validation ensures health stays within bounds
    void setCurrentHealth(int health) {
        _currentHealth = std::clamp(health, 0, _maxHealth);
    }

private:
    int _maxHealth;
    int _currentHealth;
};
```

#### Component Serialization

For networking or save/load functionality:

```cpp
class SerializableComponent : public Component {
public:
    virtual std::vector<uint8_t> serialize() const = 0;
    virtual void deserialize(const std::vector<uint8_t>& data) = 0;
};

class PositionComponent : public SerializableComponent {
public:
    std::vector<uint8_t> serialize() const override {
        std::vector<uint8_t> data(2 * sizeof(float));
        std::memcpy(data.data(), &_x, sizeof(float));
        std::memcpy(data.data() + sizeof(float), &_y, sizeof(float));
        return data;
    }
    
    void deserialize(const std::vector<uint8_t>& data) override {
        if (data.size() >= 2 * sizeof(float)) {
            std::memcpy(&_x, data.data(), sizeof(float));
            std::memcpy(&_y, data.data() + sizeof(float), sizeof(float));
        }
    }
};
```

---

## System API

### Base System Class

```cpp
class System {
public:
    virtual ~System() = default;
    
    /**
     * @brief Update system logic
     * @param deltaTime Time elapsed since last update (seconds)
     * @param registry Entity registry for component access
     */
    virtual void update(float deltaTime, Registry& registry) = 0;
    
    // Optional lifecycle methods
    virtual void initialize(Registry& registry) {}
    virtual void shutdown(Registry& registry) {}
};
```

### System Implementation Patterns

#### Single Component Systems

Systems that operate on one component type:

```cpp
class MovementSystem : public System {
public:
    void update(float deltaTime, Registry& registry) override {
        const auto& positions = registry.getComponents<PositionComponent>();
        const auto& velocities = registry.getComponents<VelocityComponent>();
        
        for (const auto& [entity, posComponent] : positions) {
            auto position = std::dynamic_pointer_cast<PositionComponent>(posComponent);
            auto velocity = registry.getComponent<VelocityComponent>(entity);
            
            if (position && velocity) {
                // Update position based on velocity
                float newX = position->getX() + velocity->getVx() * deltaTime;
                float newY = position->getY() + velocity->getVy() * deltaTime;
                position->setPosition(newX, newY);
            }
        }
    }
};
```

#### Multi-Component Systems

Systems that require multiple component types:

```cpp
class CollisionSystem : public System {
public:
    void update(float deltaTime, Registry& registry) override {
        // Get all entities with both position and collider components
        std::vector<Entity> collidableEntities;
        
        const auto& positions = registry.getComponents<PositionComponent>();
        for (const auto& [entity, _] : positions) {
            if (registry.hasComponent<ColliderComponent>(entity)) {
                collidableEntities.push_back(entity);
            }
        }
        
        // Check collisions between all pairs
        for (size_t i = 0; i < collidableEntities.size(); ++i) {
            for (size_t j = i + 1; j < collidableEntities.size(); ++j) {
                checkCollision(collidableEntities[i], collidableEntities[j], registry);
            }
        }
    }

private:
    void checkCollision(Entity entityA, Entity entityB, Registry& registry) {
        auto posA = registry.getComponent<PositionComponent>(entityA);
        auto posB = registry.getComponent<PositionComponent>(entityB);
        auto colliderA = registry.getComponent<ColliderComponent>(entityA);
        auto colliderB = registry.getComponent<ColliderComponent>(entityB);
        
        if (posA && posB && colliderA && colliderB) {
            // Perform collision detection and response
            if (isColliding(posA, colliderA, posB, colliderB)) {
                handleCollision(entityA, entityB, registry);
            }
        }
    }
};
```

#### Conditional Processing Systems

Systems with complex filtering logic:

```cpp
class AISystem : public System {
public:
    void update(float deltaTime, Registry& registry) override {
        const auto& aiComponents = registry.getComponents<AIComponent>();
        
        for (const auto& [entity, aiComponent] : aiComponents) {
            auto ai = std::dynamic_pointer_cast<AIComponent>(aiComponent);
            
            // Only process AI for alive entities with position
            if (ai && registry.hasComponent<PositionComponent>(entity)) {
                auto health = registry.getComponent<HealthComponent>(entity);
                
                // Skip processing for dead entities
                if (health && !health->isAlive()) {
                    continue;
                }
                
                processAI(entity, ai, deltaTime, registry);
            }
        }
    }

private:
    void processAI(Entity entity, std::shared_ptr<AIComponent> ai, 
                   float deltaTime, Registry& registry) {
        switch (ai->getCurrentState()) {
            case AIState::IDLE:
                processIdleState(entity, ai, deltaTime, registry);
                break;
            case AIState::PATROL:
                processPatrolState(entity, ai, deltaTime, registry);
                break;
            case AIState::CHASE:
                processChaseState(entity, ai, deltaTime, registry);
                break;
            case AIState::ATTACK:
                processAttackState(entity, ai, deltaTime, registry);
                break;
        }
    }
};
```

### System Performance Optimization

#### Cache Components

```cpp
class OptimizedMovementSystem : public System {
public:
    void update(float deltaTime, Registry& registry) override {
        // Cache component maps at the start
        const auto& positions = registry.getComponents<PositionComponent>();
        const auto& velocities = registry.getComponents<VelocityComponent>();
        
        // Pre-allocate vector for entities to process
        std::vector<std::pair<Entity, 
                   std::pair<std::shared_ptr<PositionComponent>,
                            std::shared_ptr<VelocityComponent>>>> entities;
        entities.reserve(std::min(positions.size(), velocities.size()));
        
        // Collect entities with both components
        for (const auto& [entity, posComponent] : positions) {
            auto position = std::dynamic_pointer_cast<PositionComponent>(posComponent);
            auto velocity = registry.getComponent<VelocityComponent>(entity);
            
            if (position && velocity) {
                entities.emplace_back(entity, std::make_pair(position, velocity));
            }
        }
        
        // Process all entities
        for (const auto& [entity, components] : entities) {
            updatePosition(components.first, components.second, deltaTime);
        }
    }

private:
    inline void updatePosition(std::shared_ptr<PositionComponent> pos,
                              std::shared_ptr<VelocityComponent> vel,
                              float deltaTime) {
        pos->setPosition(
            pos->getX() + vel->getVx() * deltaTime,
            pos->getY() + vel->getVy() * deltaTime
        );
    }
};
```

#### Spatial Partitioning for Collision Systems

```cpp
class SpatialCollisionSystem : public System {
public:
    void update(float deltaTime, Registry& registry) override {
        // Clear spatial grid
        _spatialGrid.clear();
        
        // Populate spatial grid
        const auto& positions = registry.getComponents<PositionComponent>();
        for (const auto& [entity, component] : positions) {
            if (registry.hasComponent<ColliderComponent>(entity)) {
                auto pos = std::dynamic_pointer_cast<PositionComponent>(component);
                if (pos) {
                    _spatialGrid.insert(entity, pos->getX(), pos->getY());
                }
            }
        }
        
        // Check collisions only within grid cells
        _spatialGrid.forEachCell([this, &registry](const std::vector<Entity>& entities) {
            checkCollisionsInCell(entities, registry);
        });
    }

private:
    SpatialGrid _spatialGrid{100.0f};  // 100x100 grid cells
    
    void checkCollisionsInCell(const std::vector<Entity>& entities, Registry& registry) {
        for (size_t i = 0; i < entities.size(); ++i) {
            for (size_t j = i + 1; j < entities.size(); ++j) {
                checkCollision(entities[i], entities[j], registry);
            }
        }
    }
};
```

---

## Built-in Components

### PositionComponent

Manages 2D world coordinates.

```cpp
class PositionComponent : public Component {
public:
    PositionComponent(float x = 0.0f, float y = 0.0f);
    
    // Accessors
    float getX() const;
    float getY() const;
    
    // Mutators
    void setX(float x);
    void setY(float y);
    void setPosition(float x, float y);
    
    // Utility methods
    float distanceTo(const PositionComponent& other) const;
    float angleTo(const PositionComponent& other) const;
};
```

**Usage:**
```cpp
auto pos = std::make_shared<PositionComponent>(100.0f, 200.0f);
registry.addComponent(entity, pos);

// Move entity
pos->setPosition(pos->getX() + 10.0f, pos->getY());

// Calculate distance between entities
auto otherPos = registry.getComponent<PositionComponent>(otherEntity);
if (otherPos) {
    float distance = pos->distanceTo(*otherPos);
}
```

### VelocityComponent

Manages movement velocity in 2D space.

```cpp
class VelocityComponent : public Component {
public:
    VelocityComponent(float vx = 0.0f, float vy = 0.0f);
    
    // Accessors
    float getVx() const;
    float getVy() const;
    float getMagnitude() const;
    float getAngle() const;
    
    // Mutators
    void setVx(float vx);
    void setVy(float vy);
    void setVelocity(float vx, float vy);
    void setMagnitude(float magnitude);
    void setAngle(float angle);
    
    // Utility methods
    void normalize();
    void scale(float factor);
    void rotate(float angle);
};
```

**Usage:**
```cpp
auto vel = std::make_shared<VelocityComponent>(50.0f, -30.0f);
registry.addComponent(entity, vel);

// Change direction while maintaining speed
float currentSpeed = vel->getMagnitude();
vel->setAngle(M_PI / 4);  // 45 degrees
vel->setMagnitude(currentSpeed);
```

---

## Built-in Systems

### MovementSystem

Updates entity positions based on velocity.

```cpp
class MovementSystem : public System {
public:
    void update(float deltaTime, Registry& registry) override;
    
    // Configuration
    void setBounds(float minX, float minY, float maxX, float maxY);
    void setWrapAroundBounds(bool wrap);

private:
    bool _hasBounds = false;
    float _minX, _minY, _maxX, _maxY;
    bool _wrapAround = false;
};
```

**Features:**
- Integrates velocity into position
- Optional boundary checking
- Wrap-around support for infinite worlds

### InputSystem

Handles user input and translates to component updates.

```cpp
class InputSystem : public System {
public:
    InputSystem();
    
    void update(float deltaTime, Registry& registry) override;
    
    // Input binding
    void bindKey(sf::Keyboard::Key key, std::function<void(Entity)> action);
    void bindMouseButton(sf::Mouse::Button button, std::function<void(Entity, float, float)> action);
    
    // Player focus
    void setPlayerEntity(Entity entity);

private:
    Entity _playerEntity = 0;
    std::unordered_map<sf::Keyboard::Key, std::function<void(Entity)>> _keyBindings;
    std::unordered_map<sf::Mouse::Button, std::function<void(Entity, float, float)>> _mouseBindings;
};
```

**Usage:**
```cpp
InputSystem inputSystem;
inputSystem.setPlayerEntity(playerEntity);

// Bind movement keys
inputSystem.bindKey(sf::Keyboard::W, [&](Entity entity) {
    auto vel = registry.getComponent<VelocityComponent>(entity);
    if (vel) vel->setVy(-100.0f);
});

inputSystem.bindKey(sf::Keyboard::Space, [&](Entity entity) {
    spawnBullet(entity, registry);
});
```

### CollisionSystem

Detects and resolves collisions between entities.

```cpp
class CollisionSystem : public System {
public:
    void update(float deltaTime, Registry& registry) override;
    
    // Collision filtering
    void addCollisionLayer(const std::string& layer);
    void setLayerCollisions(const std::string& layer1, const std::string& layer2, bool collide);
    
    // Callbacks
    void setCollisionCallback(std::function<void(Entity, Entity)> callback);

private:
    std::function<void(Entity, Entity)> _collisionCallback;
    std::unordered_map<std::string, std::unordered_set<std::string>> _layerCollisions;
};
```

**Features:**
- AABB collision detection
- Layer-based collision filtering
- Collision event callbacks
- Spatial optimization support

---

## Error Handling

### Exception Types

The engine defines specific exception types for different error conditions:

```cpp
// Base engine exception
class EngineException : public std::exception {
public:
    explicit EngineException(const std::string& message);
    const char* what() const noexcept override;
};

// Component-related errors
class ComponentException : public EngineException {
public:
    explicit ComponentException(const std::string& message);
};

// Registry-related errors
class RegistryException : public EngineException {
public:
    explicit RegistryException(const std::string& message);
};

// System-related errors
class SystemException : public EngineException {
public:
    explicit SystemException(const std::string& message);
};
```

### Error Handling Patterns

#### Component Access

```cpp
// Safe component access with error handling
try {
    auto component = registry.getComponent<PositionComponent>(entity);
    if (!component) {
        // Handle missing component
        logger.warn("Entity {} missing PositionComponent", entity);
        return;
    }
    
    // Use component safely
    processPosition(component);
    
} catch (const ComponentException& e) {
    logger.error("Component error: {}", e.what());
    // Fallback behavior
}
```

#### Registry Operations

```cpp
// Safe registry operations
try {
    registry.registerComponent<MyComponent>();
} catch (const RegistryException& e) {
    if (std::string(e.what()).find("already registered") != std::string::npos) {
        // Component already registered, continue
        logger.debug("Component already registered: MyComponent");
    } else {
        // Unexpected error, propagate
        throw;
    }
}
```

#### System Error Recovery

```cpp
class RobustSystem : public System {
public:
    void update(float deltaTime, Registry& registry) override {
        try {
            processEntities(deltaTime, registry);
        } catch (const std::exception& e) {
            logger.error("System error: {}", e.what());
            
            // Attempt recovery
            if (!recoverFromError(registry)) {
                throw SystemException("Unable to recover from system error");
            }
        }
    }

private:
    bool recoverFromError(Registry& registry) {
        // Cleanup invalid entities, reset state, etc.
        return true;
    }
};
```

---

## Performance Guidelines

### Memory Management

#### Smart Pointer Usage

```cpp
// Prefer shared_ptr for components that may be shared
std::shared_ptr<Component> component = std::make_shared<PositionComponent>(x, y);

// Use unique_ptr for single-ownership resources
std::unique_ptr<System> system = std::make_unique<MovementSystem>();

// Avoid raw pointers except for temporary access
auto* rawPtr = component.get();  // OK for temporary use
```

#### Memory Pool for Components

```cpp
template<typename T>
class ComponentPool {
public:
    std::shared_ptr<T> acquire() {
        if (_available.empty()) {
            return std::make_shared<T>();
        }
        
        auto component = _available.back();
        _available.pop_back();
        return component;
    }
    
    void release(std::shared_ptr<T> component) {
        // Reset component state
        component->reset();
        _available.push_back(component);
    }

private:
    std::vector<std::shared_ptr<T>> _available;
};
```

### CPU Optimization

#### Data-Oriented Design

```cpp
// Structure of Arrays (SoA) for better cache performance
class OptimizedPositionSystem {
private:
    std::vector<Entity> _entities;
    std::vector<float> _xPositions;
    std::vector<float> _yPositions;
    std::vector<float> _xVelocities;
    std::vector<float> _yVelocities;

public:
    void updatePositions(float deltaTime) {
        // SIMD-friendly loop
        for (size_t i = 0; i < _entities.size(); ++i) {
            _xPositions[i] += _xVelocities[i] * deltaTime;
            _yPositions[i] += _yVelocities[i] * deltaTime;
        }
    }
};
```

#### Branch Prediction Optimization

```cpp
class OptimizedCollisionSystem : public System {
public:
    void update(float deltaTime, Registry& registry) override {
        // Sort entities by likelihood of collision
        auto entities = getCollidableEntities(registry);
        std::sort(entities.begin(), entities.end(), 
                  [this](Entity a, Entity b) {
                      return getCollisionPriority(a) > getCollisionPriority(b);
                  });
        
        // Process high-priority collisions first
        for (const auto& entity : entities) {
            if (likely(shouldProcessCollision(entity))) {
                processCollision(entity, registry);
            }
        }
    }
};
```

### Profiling Integration

```cpp
#ifdef PROFILING_ENABLED
#define PROFILE_SCOPE(name) ProfilerScope _prof(name)
#define PROFILE_FUNCTION() PROFILE_SCOPE(__FUNCTION__)
#else
#define PROFILE_SCOPE(name)
#define PROFILE_FUNCTION()
#endif

class ProfiledSystem : public System {
public:
    void update(float deltaTime, Registry& registry) override {
        PROFILE_FUNCTION();
        
        {
            PROFILE_SCOPE("Component Access");
            const auto& components = registry.getComponents<MyComponent>();
        }
        
        {
            PROFILE_SCOPE("Logic Processing");
            processLogic(deltaTime, registry);
        }
    }
};
```

---

## Extension Points

### Custom Component Types

#### Implementing ISerializable

```cpp
class ISerializable {
public:
    virtual ~ISerializable() = default;
    virtual std::vector<uint8_t> serialize() const = 0;
    virtual bool deserialize(const std::vector<uint8_t>& data) = 0;
    virtual size_t getSerializedSize() const = 0;
};

class NetworkComponent : public Component, public ISerializable {
public:
    std::vector<uint8_t> serialize() const override {
        // Implement serialization
    }
    
    bool deserialize(const std::vector<uint8_t>& data) override {
        // Implement deserialization
    }
};
```

#### Component Validation

```cpp
class IValidatable {
public:
    virtual ~IValidatable() = default;
    virtual bool isValid() const = 0;
    virtual std::string getValidationError() const = 0;
};

class WeaponComponent : public Component, public IValidatable {
public:
    bool isValid() const override {
        return _damage > 0 && _fireRate > 0 && _ammunition >= 0;
    }
    
    std::string getValidationError() const override {
        if (_damage <= 0) return "Invalid damage value";
        if (_fireRate <= 0) return "Invalid fire rate";
        if (_ammunition < 0) return "Invalid ammunition count";
        return "";
    }
};
```

### System Extensions

#### Multi-threaded Systems

```cpp
class ThreadedSystem : public System {
public:
    void update(float deltaTime, Registry& registry) override {
        auto entities = getProcessableEntities(registry);
        
        // Divide work among threads
        const size_t numThreads = std::thread::hardware_concurrency();
        const size_t entitiesPerThread = entities.size() / numThreads;
        
        std::vector<std::future<void>> futures;
        
        for (size_t i = 0; i < numThreads; ++i) {
            size_t start = i * entitiesPerThread;
            size_t end = (i == numThreads - 1) ? entities.size() : start + entitiesPerThread;
            
            futures.emplace_back(std::async(std::launch::async, [this, start, end, &entities, deltaTime, &registry]() {
                processEntityRange(entities, start, end, deltaTime, registry);
            }));
        }
        
        // Wait for all threads to complete
        for (auto& future : futures) {
            future.wait();
        }
    }

private:
    void processEntityRange(const std::vector<Entity>& entities,
                           size_t start, size_t end,
                           float deltaTime, Registry& registry) {
        // Thread-safe entity processing
    }
};
```

#### Event-Driven Systems

```cpp
class EventSystem : public System {
public:
    template<typename EventType>
    void subscribe(std::function<void(const EventType&)> handler) {
        auto typeIndex = std::type_index(typeid(EventType));
        _handlers[typeIndex].push_back([handler](const void* event) {
            handler(*static_cast<const EventType*>(event));
        });
    }
    
    template<typename EventType>
    void publish(const EventType& event) {
        auto typeIndex = std::type_index(typeid(EventType));
        auto it = _handlers.find(typeIndex);
        if (it != _handlers.end()) {
            for (const auto& handler : it->second) {
                handler(&event);
            }
        }
    }

private:
    std::unordered_map<std::type_index, 
                       std::vector<std::function<void(const void*)>>> _handlers;
};
```

### Registry Extensions

#### Component Queries

```cpp
class QueryBuilder {
public:
    template<typename T>
    QueryBuilder& with() {
        _requiredTypes.insert(std::type_index(typeid(T)));
        return *this;
    }
    
    template<typename T>
    QueryBuilder& without() {
        _excludedTypes.insert(std::type_index(typeid(T)));
        return *this;
    }
    
    std::vector<Entity> execute(const Registry& registry) const {
        // Build and execute query
    }

private:
    std::set<std::type_index> _requiredTypes;
    std::set<std::type_index> _excludedTypes;
};

// Usage
auto entities = QueryBuilder()
    .with<PositionComponent>()
    .with<VelocityComponent>()
    .without<DeadComponent>()
    .execute(registry);
```

This API reference provides comprehensive coverage of the R-Type Engine's capabilities. For implementation examples and tutorials, see the [Quick Start Guide](quick-start.md) and [Developer Documentation](developer/README.md).