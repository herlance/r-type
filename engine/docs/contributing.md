# Contributing Guidelines

Welcome to the R-Type Engine project! We appreciate your interest in contributing to our multiplayer game engine.

## Table of Contents

1. [Code of Conduct](#code-of-conduct)
2. [Getting Started](#getting-started)
3. [Development Workflow](#development-workflow)
4. [Coding Standards](#coding-standards)
5. [Testing Guidelines](#testing-guidelines)
6. [Documentation Requirements](#documentation-requirements)
7. [Pull Request Process](#pull-request-process)
8. [Issue Reporting](#issue-reporting)

---

## Code of Conduct

### Our Pledge

We are committed to providing a welcoming and inclusive environment for all contributors, regardless of experience level, background, or identity.

### Expected Behavior

- Use welcoming and inclusive language
- Respect differing viewpoints and experiences
- Accept constructive criticism gracefully
- Focus on what's best for the community
- Show empathy towards other community members

### Unacceptable Behavior

- Harassment, trolling, or discriminatory comments
- Publishing private information without permission
- Any conduct that could be considered inappropriate in a professional setting

---

## Getting Started

### Prerequisites

Before contributing, ensure you have:

- **C++20 compatible compiler** (GCC 10+, Clang 12+, MSVC 2019+)
- **CMake 3.15+** for building
- **Git** for version control
- **SFML 2.5+** for graphics
- **Doxygen** (optional, for documentation generation)

### Development Environment Setup

```bash
# 1. Fork the repository on GitHub
# 2. Clone your fork
git clone https://github.com/your-username/G-CPP-500-COT-5-1-rtype-4.git
cd G-CPP-500-COT-5-1-rtype-4/engine

# 3. Add upstream remote
git remote add upstream https://github.com/EpitechPGE3-2025/G-CPP-500-COT-5-1-rtype-4.git

# 4. Install dependencies
# Ubuntu/Debian:
sudo apt-get install libsfml-dev cmake build-essential doxygen

# Fedora:
sudo dnf install SFML-devel cmake gcc-c++ doxygen

# 5. Build the project
mkdir build && cd build
cmake ..
make -j$(nproc)

# 6. Run tests
./test_gui
```

---

## Development Workflow

### Branch Strategy

We use a **feature branch workflow**:

```
main
├── feature/new-component
├── feature/network-optimization
├── bugfix/collision-detection
└── docs/api-documentation
```

### Workflow Steps

1. **Sync with upstream**:
   ```bash
   git checkout main
   git pull upstream main
   ```

2. **Create feature branch**:
   ```bash
   git checkout -b feature/your-feature-name
   ```

3. **Make changes and commit**:
   ```bash
   git add .
   git commit -m "Add new component for player weapons"
   ```

4. **Push to your fork**:
   ```bash
   git push origin feature/your-feature-name
   ```

5. **Create Pull Request** on GitHub

### Commit Message Format

Use the **Conventional Commits** format:

```
<type>[optional scope]: <description>

[optional body]

[optional footer(s)]
```

**Types:**
- `feat`: New feature
- `fix`: Bug fix
- `docs`: Documentation changes
- `style`: Code style changes (formatting, etc.)
- `refactor`: Code refactoring
- `test`: Adding or updating tests
- `chore`: Maintenance tasks

**Examples:**
```bash
feat(ecs): add WeaponComponent for player shooting
fix(network): resolve packet loss during high traffic
docs(api): update Registry class documentation
test(collision): add unit tests for collision detection
```

---

## Coding Standards

### Language Standard

- **C++20** features are encouraged where appropriate
- Avoid compiler-specific extensions
- Use standard library containers and algorithms

### Naming Conventions

#### Classes and Structs
```cpp
class PlayerComponent;      // PascalCase
struct NetworkMessage;      // PascalCase
```

#### Functions and Variables
```cpp
void updatePosition();      // camelCase
float deltaTime;           // camelCase
const int MAX_PLAYERS;     // SCREAMING_SNAKE_CASE for constants
```

#### Files
```cpp
// Header files
PlayerComponent.hpp
NetworkManager.hpp

// Source files
PlayerComponent.cpp
NetworkManager.cpp
```

#### Private Members
```cpp
class MyClass {
private:
    float _memberVariable;  // Underscore prefix
    int _counter;
};
```

### Code Organization

#### Header Structure
```cpp
#pragma once

// System includes
#include <vector>
#include <memory>

// Project includes
#include "engine/Component.hpp"

/**
 * @brief Brief description of the class
 * 
 * Detailed description if needed.
 */
class MyComponent : public Component {
public:
    // Public methods
    
private:
    // Private members
};
```

#### Source Structure
```cpp
#include "components/MyComponent.hpp"

// Implementation
```

### Memory Management

#### Prefer Smart Pointers
```cpp
// Good
std::shared_ptr<Component> component = std::make_shared<PositionComponent>();
std::unique_ptr<System> system = std::make_unique<MovementSystem>();

// Avoid
Component* component = new PositionComponent();  // Manual memory management
```

#### RAII Principles
```cpp
class ResourceManager {
public:
    ResourceManager() { /* Acquire resources */ }
    ~ResourceManager() { /* Release resources */ }
    
    // Delete copy constructor/assignment
    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;
};
```

### Error Handling

#### Use Exceptions for Exceptional Cases
```cpp
class NetworkException : public std::exception {
public:
    explicit NetworkException(const std::string& message) : _message(message) {}
    const char* what() const noexcept override { return _message.c_str(); }
    
private:
    std::string _message;
};

void connectToServer(const std::string& address) {
    if (!isValidAddress(address)) {
        throw NetworkException("Invalid server address: " + address);
    }
}
```

#### Use Optional for Expected Failures
```cpp
std::optional<Entity> findEntityById(EntityId id) {
    auto it = entities.find(id);
    if (it != entities.end()) {
        return it->second;
    }
    return std::nullopt;
}
```

### Performance Guidelines

#### Prefer Const References
```cpp
// Good
void processComponent(const PositionComponent& component);

// Avoid unnecessary copies
void processComponent(PositionComponent component);  // Copies the entire object
```

#### Use Move Semantics
```cpp
class MyClass {
public:
    void setData(std::vector<int> data) {
        _data = std::move(data);  // Avoid copy
    }
    
private:
    std::vector<int> _data;
};
```

#### Cache-Friendly Patterns
```cpp
// Good: Structure of Arrays
struct TransformSystem {
    std::vector<Position> positions;
    std::vector<Velocity> velocities;
};

// Less optimal: Array of Structures
struct Entity {
    Position position;
    Velocity velocity;
    // Other components...
};
std::vector<Entity> entities;
```

---

## Testing Guidelines

### Unit Testing

Create unit tests for all new components and systems:

```cpp
// tests/TestPositionComponent.cpp
#include <gtest/gtest.h>
#include "components/PositionComponent.hpp"

class PositionComponentTest : public ::testing::Test {
protected:
    void SetUp() override {
        component = std::make_shared<PositionComponent>(10.0f, 20.0f);
    }
    
    std::shared_ptr<PositionComponent> component;
};

TEST_F(PositionComponentTest, InitialPosition) {
    EXPECT_FLOAT_EQ(component->getX(), 10.0f);
    EXPECT_FLOAT_EQ(component->getY(), 20.0f);
}

TEST_F(PositionComponentTest, SetPosition) {
    component->setPosition(30.0f, 40.0f);
    EXPECT_FLOAT_EQ(component->getX(), 30.0f);
    EXPECT_FLOAT_EQ(component->getY(), 40.0f);
}
```

### Integration Testing

Test system interactions:

```cpp
TEST(SystemIntegrationTest, MovementSystemUpdatesPosition) {
    Registry registry;
    registry.registerComponent<PositionComponent>();
    registry.registerComponent<VelocityComponent>();
    
    Entity entity = registry.spawnEntity();
    auto pos = std::make_shared<PositionComponent>(0.0f, 0.0f);
    auto vel = std::make_shared<VelocityComponent>(10.0f, 20.0f);
    
    registry.addComponent(entity, pos);
    registry.addComponent(entity, vel);
    
    MovementSystem system;
    system.update(1.0f, registry);
    
    EXPECT_FLOAT_EQ(pos->getX(), 10.0f);
    EXPECT_FLOAT_EQ(pos->getY(), 20.0f);
}
```

### Performance Testing

Include performance benchmarks for critical systems:

```cpp
#include <benchmark/benchmark.h>

static void BM_MovementSystemUpdate(benchmark::State& state) {
    Registry registry;
    // Setup entities...
    
    MovementSystem system;
    for (auto _ : state) {
        system.update(0.016f, registry);  // 60 FPS
    }
}
BENCHMARK(BM_MovementSystemUpdate);
```

---

## Documentation Requirements

### Doxygen Comments

All public APIs must be documented:

```cpp
/**
 * @brief Manages 2D position coordinates for entities
 * 
 * The PositionComponent stores x and y coordinates in world space.
 * Coordinates are in pixels with (0,0) at the top-left corner.
 * 
 * @par Example Usage:
 * @code
 * auto pos = std::make_shared<PositionComponent>(100.0f, 200.0f);
 * registry.addComponent(entity, pos);
 * 
 * // Update position
 * pos->setPosition(150.0f, 250.0f);
 * @endcode
 */
class PositionComponent : public Component {
public:
    /**
     * @brief Construct a new PositionComponent
     * @param x Initial X coordinate
     * @param y Initial Y coordinate
     */
    PositionComponent(float x, float y);
    
    /**
     * @brief Get the X coordinate
     * @return Current X position in pixels
     */
    float getX() const;
    
    /**
     * @brief Set the X coordinate
     * @param x New X position in pixels
     */
    void setX(float x);
};
```

### README Updates

When adding new features, update the relevant README sections:

- Component list in main README
- Usage examples
- Build instructions (if dependencies change)

### Architecture Documentation

Significant architectural changes require documentation updates:

- Update architecture diagrams
- Explain design decisions
- Provide migration guides for breaking changes

---

## Pull Request Process

### Before Submitting

1. **Code Review Checklist**:
   - [ ] Code follows style guidelines
   - [ ] All tests pass
   - [ ] New code has appropriate tests
   - [ ] Documentation is updated
   - [ ] No compiler warnings
   - [ ] Performance impact considered

2. **Self Review**:
   - Review your own changes line by line
   - Ensure commit messages are clear
   - Verify all files are included

### PR Template

Use this template for pull requests:

```markdown
## Description
Brief description of changes made.

## Type of Change
- [ ] Bug fix
- [ ] New feature
- [ ] Breaking change
- [ ] Documentation update

## Testing
- [ ] Unit tests added/updated
- [ ] Integration tests pass
- [ ] Manual testing performed

## Documentation
- [ ] README updated
- [ ] API documentation updated
- [ ] Comments added to complex code

## Screenshots (if applicable)

## Additional Notes
Any additional information or context.
```

### Review Process

1. **Automated Checks**: CI/CD pipeline runs tests
2. **Code Review**: At least one team member reviews
3. **Testing**: Verify functionality works as expected
4. **Documentation Review**: Ensure docs are accurate and complete

### Review Criteria

Reviewers will check:

- **Correctness**: Does the code work as intended?
- **Style**: Does it follow our coding standards?
- **Performance**: Are there any performance implications?
- **Security**: Are there any security concerns?
- **Maintainability**: Is the code easy to understand and modify?

---

## Issue Reporting

### Bug Reports

Use this template for bug reports:

```markdown
**Bug Description**
Clear description of the bug.

**Steps to Reproduce**
1. Step one
2. Step two
3. Step three

**Expected Behavior**
What should happen?

**Actual Behavior**
What actually happens?

**Environment**
- OS: [e.g., Ubuntu 20.04]
- Compiler: [e.g., GCC 10.3]
- SFML Version: [e.g., 2.5.1]

**Additional Context**
Screenshots, logs, or other relevant information.
```

### Feature Requests

Use this template for feature requests:

```markdown
**Feature Summary**
Brief description of the feature.

**Motivation**
Why is this feature needed?

**Detailed Description**
Comprehensive description of the feature.

**Acceptance Criteria**
- [ ] Criterion 1
- [ ] Criterion 2

**Additional Context**
Mockups, diagrams, or examples.
```

### Priority Labels

Issues are labeled by priority:

- **critical**: Crashes, data loss, security issues
- **high**: Major functionality broken
- **medium**: Minor functionality issues
- **low**: Enhancements, nice-to-have features

---

## Communication

### Discord/Slack Channels

- **#development**: General development discussion
- **#architecture**: Architecture and design discussions
- **#help**: Questions and support

### Code Review Etiquette

#### As a Reviewer:
- Be constructive and specific in feedback
- Explain the "why" behind suggestions
- Acknowledge good code and improvements
- Focus on the code, not the person

#### As an Author:
- Respond to all feedback
- Ask questions if feedback isn't clear
- Be open to suggestions and improvements
- Thank reviewers for their time

### Example Review Comments

**Good:**
```
This function could benefit from early returns to reduce nesting:

```cpp
if (!isValid) {
    return false;
}
// Continue with main logic
```

This improves readability by reducing cognitive load.
```

**Avoid:**
```
This is wrong.
```

---

## Recognition

Contributors will be recognized in:

- **CONTRIBUTORS.md**: List of all contributors
- **Release Notes**: Major contribution acknowledgments
- **Documentation**: Author credits for significant documentation

## Getting Help

If you need help:

1. Check existing documentation
2. Search existing issues
3. Ask in the appropriate Discord/Slack channel
4. Create a new issue with the "question" label

Thank you for contributing to the R-Type Engine! 🚀