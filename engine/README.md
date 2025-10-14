# R-Type Game Engine

A high-performance, modular game engine built with Entity Component System (ECS) architecture for multiplayer space shooters.

## 🎮 Project Overview

The R-Type Engine is a specialized game engine designed for creating multiplayer space shooter games. Built from the ground up with performance and modularity in mind, it implements a robust ECS architecture that enables scalable gameplay systems and efficient network synchronization.

**Key Features:**
- Entity Component System (ECS) architecture
- High-performance networking with UDP protocol
- Modular system design for easy extensibility
- Real-time multiplayer support
- Cross-platform compatibility (Linux, Windows)
- SFML-based rendering pipeline

## 🚀 Quick Start

### Prerequisites

- **Compiler:** C++20 compatible compiler (GCC 10+, Clang 12+, MSVC 2019+)
- **Build System:** CMake 3.15 or higher
- **Graphics:** SFML 2.5+ for rendering
- **Platform:** Linux (primary), Windows (supported)

### Installation

```bash
# Clone the repository
git clone https://github.com/EpitechPGE3-2025/G-CPP-500-COT-5-1-rtype-4.git
cd G-CPP-500-COT-5-1-rtype-4/engine

# Install dependencies (Ubuntu/Debian)
sudo apt-get install libsfml-dev cmake build-essential

# Or on Fedora
sudo dnf install SFML-devel cmake gcc-c++

# Build the engine
mkdir build && cd build
cmake ..
make -j$(nproc)
```

### Running Tests

```bash
# Run the graphical test demo
cd engine
g++ -o test_gui test_gui.cpp src/components/*.cpp src/engine/*.cpp -I. -std=c++20 -lsfml-graphics -lsfml-window -lsfml-system
./test_gui
```

## 📚 Documentation

- **[Developer Documentation](docs/developer/)** - Architecture and system design
- **[API Reference](docs/html/index.html)** - Generated Doxygen documentation
- **[Technical Study](docs/technical-study.md)** - Technology choices and comparisons
- **[Network Protocol](docs/protocol.md)** - Communication protocol specification
- **[Contributing Guidelines](docs/contributing.md)** - Code standards and contribution process

## 🏗️ Architecture Overview

The R-Type Engine follows a modular ECS architecture:

```
┌─────────────────────────────────────────┐
│               Game Layer                │
├─────────────────────────────────────────┤
│  Systems: Input│Movement│Render│Network │
├─────────────────────────────────────────┤
│         ECS Core (Registry)             │
├─────────────────────────────────────────┤
│    Components: Position│Velocity│...    │
├─────────────────────────────────────────┤
│  Platform Layer: SFML│Network│Threading │
└─────────────────────────────────────────┘
```

### Core Components
- **Registry**: Central ECS coordinator
- **Entity**: Lightweight identifiers
- **Components**: Pure data containers
- **Systems**: Logic processors

## 🎯 Usage Example

```cpp
#include "engine/Registry.hpp"
#include "components/PositionComponent.hpp"

// Initialize engine
Registry registry;
registry.registerComponent<PositionComponent>();

// Create game entity
Entity player = registry.spawnEntity();
auto position = std::make_shared<PositionComponent>(100.0f, 200.0f);
registry.addComponent(player, position);

// Update systems
registry.updateSystems(deltaTime);
```

## 🤝 Contributing

We welcome contributions! Please read our [Contributing Guidelines](docs/contributing.md) before submitting pull requests.

### Development Workflow
1. Fork the repository
2. Create a feature branch: `git checkout -b feature/amazing-feature`
3. Follow our [Code Standards](docs/coding-standards.md)
4. Write tests for new functionality
5. Submit a pull request

## 📄 License

This project is part of the EPITECH curriculum and follows educational licensing terms.

## � Latest Features

### Enemy AI & Combat System
- **Enemy Shooting**: Enemies now actively shoot at players with configurable probability
- **Differentiated Projectiles**: Separate sprites and damage values for player vs enemy missiles
- **Smart Collision**: Player death on enemy missile impact with proper collision detection
- **Factory Pattern**: Dedicated missile factories for different projectile types

### Configuration Constants
- Player Health: 100 HP (configurable)
- Enemy Health: 50 HP (configurable) 
- Missile Damage: Player (25), Enemy (15)
- AI Shooting Rate: 2% chance per frame
- Projectile Scaling: Different visual scales for missile types

## �👥 Authors

- **R-Type Development Team** - EPITECH PGE 2025
- **Contact:** [Insert team contact information]

## 🔗 Related Projects

- [R-Type Client](../client/) - Game client implementation
- [R-Type Server](../server/) - Dedicated game server
- [R-Type Protocol](docs/protocol.md) - Network communication specification

---

*Built with ❤️ for the EPITECH R-Type project*