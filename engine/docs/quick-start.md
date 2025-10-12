# Quick Start Guide

Get up and running with the R-Type Engine in minutes! This guide will walk you through setting up your development environment and creating your first component.

## Table of Contents

1. [Prerequisites](#prerequisites)
2. [Installation](#installation)
3. [Your First Component](#your-first-component)
4. [Your First System](#your-first-system)
5. [Testing Your Code](#testing-your-code)
6. [Next Steps](#next-steps)

---

## Prerequisites

Before starting, make sure you have:

### System Requirements
- **OS**: Linux (Ubuntu 18.04+, Fedora 32+), Windows 10+, or macOS 10.15+
- **Compiler**: GCC 10+, Clang 12+, or MSVC 2019+
- **Memory**: 4GB RAM minimum, 8GB recommended
- **Storage**: 2GB free space for development tools and dependencies

### Required Tools
```bash
# Ubuntu/Debian
sudo apt-get update
sudo apt-get install -y \
    build-essential \
    cmake \
    git \
    libsfml-dev \
    doxygen \
    pkg-config

# Fedora/CentOS
sudo dnf install -y \
    gcc-c++ \
    cmake \
    git \
    SFML-devel \
    doxygen \
    pkgconfig

# macOS (with Homebrew)
brew install cmake git sfml doxygen
```

---

## Installation

### 1. Clone the Repository

```bash
# Clone the repository
git clone https://github.com/EpitechPGE3-2025/G-CPP-500-COT-5-1-rtype-4.git
cd G-CPP-500-COT-5-1-rtype-4/engine

# Or if you forked it
git clone https://github.com/your-username/G-CPP-500-COT-5-1-rtype-4.git
cd G-CPP-500-COT-5-1-rtype-4/engine
```

### 2. Build the Engine

```bash
# Create build directory
mkdir build && cd build

# Configure with CMake
cmake ..

# Build the project
make -j$(nproc)  # Linux/macOS
# or
cmake --build . --config Release  # Cross-platform
```

### 3. Verify Installation

```bash
# Run the visual test
./test_gui

# You should see:
# - A white square (player) that moves with WASD
# - Red squares (enemies) moving automatically
# - Yellow circles (bullets) when you press Space
# - Score display in the terminal
```

If you see the test window with moveable squares, congratulations! 🎉 Your environment is ready.

---

## Your First Component

Let's create a simple `HealthComponent` to store entity health points.

### 1. Create the Header File

```bash
# Create the header file
touch include/components/HealthComponent.hpp
```

```cpp
// include/components/HealthComponent.hpp
#pragma once

#include "engine/Component.hpp"

/**
 * @brief Component for managing entity health points
 * 
 * Stores current and maximum health values for entities.
 * Provides methods for taking damage and healing.
 */
class HealthComponent : public Component {
public:
    /**
     * @brief Construct a new Health Component
     * @param maxHealth Maximum health points (default: 100)
     */
    explicit HealthComponent(int maxHealth = 100);

    /**
     * @brief Get current health points
     * @return Current health value
     */
    int getCurrentHealth() const;

    /**
     * @brief Get maximum health points
     * @return Maximum health value
     */
    int getMaxHealth() const;

    /**
     * @brief Apply damage to the entity
     * @param damage Amount of damage to apply (positive values)
     */
    void takeDamage(int damage);

    /**
     * @brief Heal the entity
     * @param amount Amount of health to restore
     */
    void heal(int amount);

    /**
     * @brief Check if the entity is alive
     * @return true if health > 0, false otherwise
     */
    bool isAlive() const;

    /**
     * @brief Check if the entity is at full health
     * @return true if current health equals max health
     */
    bool isFullHealth() const;

private:
    int _currentHealth;  ///< Current health points
    int _maxHealth;      ///< Maximum health points
};
```

### 2. Create the Implementation

```bash
# Create the source file
touch src/components/HealthComponent.cpp
```

```cpp
// src/components/HealthComponent.cpp
#include "components/HealthComponent.hpp"
#include <algorithm>

HealthComponent::HealthComponent(int maxHealth)
    : _maxHealth(maxHealth), _currentHealth(maxHealth) {
    // Ensure max health is positive
    if (_maxHealth <= 0) {
        _maxHealth = 1;
        _currentHealth = 1;
    }
}

int HealthComponent::getCurrentHealth() const {
    return _currentHealth;
}

int HealthComponent::getMaxHealth() const {
    return _maxHealth;
}

void HealthComponent::takeDamage(int damage) {
    if (damage > 0) {
        _currentHealth = std::max(0, _currentHealth - damage);
    }
}

void HealthComponent::heal(int amount) {
    if (amount > 0) {
        _currentHealth = std::min(_maxHealth, _currentHealth + amount);
    }
}

bool HealthComponent::isAlive() const {
    return _currentHealth > 0;
}

bool HealthComponent::isFullHealth() const {
    return _currentHealth == _maxHealth;
}
```

### 3. Update CMakeLists.txt

Add your new component to the build system:

```cmake
# In engine/CMakeLists.txt, add to the sources list:
set(SOURCES
    # ... existing sources ...
    src/components/HealthComponent.cpp
)
```

### 4. Build and Test

```bash
# From the build directory
make

# Test compilation
echo "✅ HealthComponent compiled successfully!"
```

---

## Your First System

Now let's create a `HealthSystem` to process health-related logic.

### 1. Create the Header File

```cpp
// include/systems/HealthSystem.hpp
#pragma once

#include "engine/System.hpp"
#include <memory>

class Registry;

/**
 * @brief System for processing health-related logic
 * 
 * Handles entity death, health regeneration, and health-based events.
 */
class HealthSystem : public System {
public:
    /**
     * @brief Construct a new Health System
     */
    HealthSystem() = default;

    /**
     * @brief Update health logic for all entities
     * @param deltaTime Time elapsed since last update (in seconds)
     * @param registry Entity registry containing components
     */
    void update(float deltaTime, Registry& registry) override;

private:
    /**
     * @brief Process health regeneration
     * @param deltaTime Time elapsed since last update
     * @param registry Entity registry
     */
    void processHealthRegeneration(float deltaTime, Registry& registry);

    /**
     * @brief Remove dead entities from the registry
     * @param registry Entity registry
     */
    void removeDeadEntities(Registry& registry);

    float _regenRate = 5.0f;  ///< Health points regenerated per second
};
```

### 2. Create the Implementation

```cpp
// src/systems/HealthSystem.cpp
#include "systems/HealthSystem.hpp"
#include "engine/Registry.hpp"
#include "components/HealthComponent.hpp"
#include <iostream>

void HealthSystem::update(float deltaTime, Registry& registry) {
    processHealthRegeneration(deltaTime, registry);
    removeDeadEntities(registry);
}

void HealthSystem::processHealthRegeneration(float deltaTime, Registry& registry) {
    const auto& healthComponents = registry.getComponents<HealthComponent>();
    
    for (const auto& [entity, component] : healthComponents) {
        auto healthComp = std::dynamic_pointer_cast<HealthComponent>(component);
        if (healthComp && healthComp->isAlive() && !healthComp->isFullHealth()) {
            // Regenerate health over time
            int regenAmount = static_cast<int>(_regenRate * deltaTime);
            if (regenAmount > 0) {
                healthComp->heal(regenAmount);
            }
        }
    }
}

void HealthSystem::removeDeadEntities(Registry& registry) {
    const auto& healthComponents = registry.getComponents<HealthComponent>();
    std::vector<Entity> entitiesToRemove;
    
    for (const auto& [entity, component] : healthComponents) {
        auto healthComp = std::dynamic_pointer_cast<HealthComponent>(component);
        if (healthComp && !healthComp->isAlive()) {
            std::cout << "Entity " << entity << " has died!" << std::endl;
            entitiesToRemove.push_back(entity);
        }
    }
    
    // Remove dead entities
    for (Entity entity : entitiesToRemove) {
        registry.killEntity(entity);
    }
}
```

### 3. Update Build Configuration

```cmake
# Add to CMakeLists.txt sources:
set(SOURCES
    # ... existing sources ...
    src/systems/HealthSystem.cpp
)
```

---

## Testing Your Code

Let's create a simple test to verify our components work correctly.

### 1. Create a Test File

```cpp
// test_health.cpp
#include <iostream>
#include <memory>
#include "engine/Registry.hpp"
#include "components/HealthComponent.hpp"
#include "systems/HealthSystem.hpp"

int main() {
    std::cout << "Testing HealthComponent and HealthSystem..." << std::endl;
    
    // Create registry and register components
    Registry registry;
    registry.registerComponent<HealthComponent>();
    
    // Create entities with health
    Entity player = registry.spawnEntity();
    Entity enemy = registry.spawnEntity();
    
    auto playerHealth = std::make_shared<HealthComponent>(100);
    auto enemyHealth = std::make_shared<HealthComponent>(50);
    
    registry.addComponent(player, playerHealth);
    registry.addComponent(enemy, enemyHealth);
    
    std::cout << "Player Health: " << playerHealth->getCurrentHealth() << "/" 
              << playerHealth->getMaxHealth() << std::endl;
    std::cout << "Enemy Health: " << enemyHealth->getCurrentHealth() << "/" 
              << enemyHealth->getMaxHealth() << std::endl;
    
    // Test damage
    std::cout << "\nPlayer takes 30 damage..." << std::endl;
    playerHealth->takeDamage(30);
    std::cout << "Player Health: " << playerHealth->getCurrentHealth() << "/" 
              << playerHealth->getMaxHealth() << std::endl;
    
    // Test healing
    std::cout << "\nPlayer heals 15 points..." << std::endl;
    playerHealth->heal(15);
    std::cout << "Player Health: " << playerHealth->getCurrentHealth() << "/" 
              << playerHealth->getMaxHealth() << std::endl;
    
    // Test death
    std::cout << "\nEnemy takes 60 damage (more than health)..." << std::endl;
    enemyHealth->takeDamage(60);
    std::cout << "Enemy Health: " << enemyHealth->getCurrentHealth() << "/" 
              << enemyHealth->getMaxHealth() << std::endl;
    std::cout << "Enemy is alive: " << (enemyHealth->isAlive() ? "Yes" : "No") << std::endl;
    
    // Test health system
    std::cout << "\nTesting HealthSystem..." << std::endl;
    HealthSystem healthSystem;
    healthSystem.update(1.0f, registry);  // 1 second update
    
    std::cout << "✅ All tests completed!" << std::endl;
    return 0;
}
```

### 2. Compile and Run

```bash
# Compile the test
g++ -std=c++20 -I include test_health.cpp \
    src/components/HealthComponent.cpp \
    src/systems/HealthSystem.cpp \
    src/engine/Registry.cpp \
    -o test_health

# Run the test
./test_health
```

**Expected Output:**
```
Testing HealthComponent and HealthSystem...
Player Health: 100/100
Enemy Health: 50/50

Player takes 30 damage...
Player Health: 70/100

Player heals 15 points...
Player Health: 85/100

Enemy takes 60 damage (more than health)...
Enemy Health: 0/50
Enemy is alive: No

Testing HealthSystem...
Entity 2 has died!
✅ All tests completed!
```

---

## Next Steps

Congratulations! You've successfully created your first component and system. Here's what to explore next:

### 1. Explore Existing Components

Study the existing components to understand patterns:

```bash
# Look at the PositionComponent
cat include/components/PositionComponent.hpp
cat src/components/PositionComponent.cpp

# Study the VelocityComponent
cat include/components/VelocityComponent.hpp
cat src/components/VelocityComponent.cpp
```

### 2. Create Advanced Components

Try creating more complex components:

- **WeaponComponent**: Damage, fire rate, ammunition
- **SpriteComponent**: Texture, animation frames
- **ColliderComponent**: Bounding boxes, collision layers
- **AudioComponent**: Sound effects, music

### 3. Build Interactive Systems

Create systems that interact with multiple components:

- **CombatSystem**: Health + Weapon + Collision
- **AnimationSystem**: Sprite + Position + Velocity  
- **PhysicsSystem**: Position + Velocity + Collider

### 4. Integrate with SFML

Add visual representation to your components:

```cpp
// Example: Render health bars
class HealthRenderSystem : public System {
public:
    void update(float deltaTime, Registry& registry) override {
        auto& healthComponents = registry.getComponents<HealthComponent>();
        auto& positionComponents = registry.getComponents<PositionComponent>();
        
        for (auto& [entity, component] : healthComponents) {
            auto health = std::dynamic_pointer_cast<HealthComponent>(component);
            auto position = registry.getComponent<PositionComponent>(entity);
            
            if (health && position) {
                drawHealthBar(position->getX(), position->getY(), 
                            health->getCurrentHealth(), health->getMaxHealth());
            }
        }
    }
};
```

### 5. Study the Test Application

Examine `test_gui.cpp` to see how multiple systems work together:

```bash
# Study the complete example
cat test_gui.cpp | grep -A 10 "class.*System"
```

### 6. Read the Documentation

Explore the comprehensive documentation:

- **Architecture Guide**: `docs/developer/README.md`
- **API Reference**: Generated Doxygen documentation
- **Technical Study**: `docs/technical-study.md`
- **Contributing Guide**: `docs/contributing.md`

### 7. Performance Optimization

Learn about performance best practices:

```cpp
// Cache-friendly component access
const auto& positions = registry.getComponents<PositionComponent>();
const auto& velocities = registry.getComponents<VelocityComponent>();

// Batch processing
for (const auto& [entity, posComponent] : positions) {
    if (auto velComponent = registry.getComponent<VelocityComponent>(entity)) {
        // Update position based on velocity
    }
}
```

### 8. Join the Community

- Check existing issues on GitHub
- Read the contributing guidelines
- Ask questions in the project discussions
- Share your components and systems with others

---

## Common Issues

### Build Errors

**CMake not finding SFML:**
```bash
# Make sure SFML is installed and pkg-config can find it
pkg-config --cflags --libs sfml-all

# On Ubuntu, you might need:
sudo apt-get install libsfml-dev pkg-config
```

**Compiler version too old:**
```bash
# Check your compiler version
g++ --version

# Make sure you have C++20 support (GCC 10+, Clang 12+)
```

### Runtime Errors

**Segmentation fault:**
- Check that components are properly registered before use
- Ensure entity IDs are valid before accessing components
- Verify shared_ptr objects are not null before dereferencing

**Component not found:**
```cpp
// Always check if component exists
auto component = registry.getComponent<MyComponent>(entity);
if (component) {
    // Safe to use component
} else {
    // Handle missing component
}
```

### Performance Issues

**Slow frame rate:**
- Profile your systems to find bottlenecks
- Avoid unnecessary dynamic_pointer_cast calls
- Consider component pooling for frequently created/destroyed entities

## Getting Help

If you run into issues:

1. **Check the FAQ** in the main README
2. **Search existing issues** on GitHub
3. **Ask in discussions** for general questions
4. **Create an issue** for bugs or feature requests

Happy coding! 🚀