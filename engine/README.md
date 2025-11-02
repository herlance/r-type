                                      R-Type Game Engine

A high-performance, modular game engine built with Entity Component System (ECS) architecture for multiplayer space shooters.

  Project Overview

The R-Type Engine is a specialized game engine designed for creating multiplayer space shooter games. Built from the ground up with performance and modularity in mind, it implements a robust ECS architecture that enables scalable gameplay systems and efficient network synchronization.

  Key Features:
    - Entity Component System (ECS) architecture
    - High-performance networking with UDP protocol
    - Modular system design for easy extensibility
    - Real-time multiplayer support
    - Cross-platform compatibility (Linux, Windows)
    - SFML-based rendering pipeline

  Quick Start

*Prerequisites
    - Compiler: C++20 compatible compiler (GCC 10+, Clang 12+, MSVC 2019+)
    - Build System: CMake 3.15 or higher
    - Graphics: SFML 2.5+ for rendering
    - Platform: Linux (primary), Windows (supported)

*Installation
  -Clone the repository
     git clone https://github.com/EpitechPGE3-2025/G-CPP-500-COT-5-1-rtype-4.git
     cd G-CPP-500-COT-5-1-rtype-4/engine

  -Install dependencies (Ubuntu/Debian)
     sudo apt-get install libsfml-dev cmake build-essential

  -Or on Fedora
     sudo dnf install SFML-devel cmake gcc-c++

*Build the engine
    mkdir build && cd build
    cmake ..
    make -j$(nproc)

*Running Tests
 -Run the graphical test demo
   cd engine
   g++ -o test_gui test_gui.cpp src/components/*.cpp src/engine/*.cpp -I. -std=c++20 -lsfml-graphics -lsfml-window -lsfml-system
   ./test_gui


  Architecture Overview

The R-Type Engine follows a modular ECS architecture:


               Game Layer
                  |               
  Systems: Input│Movement│Render│Network 
                  |
         ECS Core (Registry)            
                  |
    Components: Position│Velocity│...    
                  |
  Platform Layer: SFML│Network│Threading

Core Components
    - Registry: Central ECS coordinator
    - Entity: Lightweight identifiers
    - Components: Pure data containers
    - Systems: Logic processors

 Related Projects

- [R-Type Client](../client/) - Game client implementation
- [R-Type Server](../server/) - Dedicated game server