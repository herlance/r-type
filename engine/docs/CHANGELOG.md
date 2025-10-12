# Changelog

All notable changes to the R-Type Engine will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added
- Comprehensive engine documentation with Doxygen
- Developer guidelines and architecture documentation
- Technical study comparing technologies and approaches
- Contributing guidelines for open source development
- Professional documentation suite following EPITECH standards

### Changed
- Improved component encapsulation with private member variables
- Enhanced system integration with proper component access patterns

### Fixed
- Include dependencies in system files
- SFML integration and compilation issues

## [1.0.0] - 2024-12-19

### Added
- **Core ECS Architecture**
  - Entity-Component-System pattern implementation
  - Registry for entity and component management
  - Component base class with proper inheritance hierarchy

- **Essential Components**
  - `PositionComponent`: 2D position management with getters/setters
  - `VelocityComponent`: Movement velocity with encapsulated access
  - Modern component design with private members and public accessors

- **System Framework**
  - `System` base class for game logic processing
  - `MovementSystem`: Entity movement based on velocity
  - `InputSystem`: User input handling and processing
  - `CollisionSystem`: Basic collision detection and response
  - `AISystem`: Artificial intelligence for enemy entities
  - `RenderSystem`: Graphics rendering using SFML

- **Graphics and Visualization**
  - SFML integration for 2D graphics
  - Sprite and shape rendering capabilities
  - Animation system foundation
  - Window management and viewport handling

- **Game Logic Features**
  - Player entity with movement controls (WASD)
  - Enemy entities with basic AI behavior
  - Projectile system with collision detection
  - Score tracking and display
  - Basic game state management

- **Build System**
  - CMake configuration for cross-platform building
  - Direct compilation support with g++
  - Dependency management for SFML
  - Test application for visual validation

- **Documentation Foundation**
  - Doxygen configuration for API documentation
  - Basic README with project overview
  - HTML and LaTeX documentation generation
  - Code documentation standards

### Technical Details

#### Architecture Highlights
- **Entity Management**: Unique entity IDs with component mapping
- **Memory Safety**: Smart pointers for automatic memory management
- **Performance**: Component arrays for cache-friendly data access
- **Modularity**: Pluggable system architecture for extensibility

#### Graphics System
- **Rendering Pipeline**: SFML-based 2D graphics with sprites and shapes
- **Animation Support**: Frame-based animation system foundation
- **Resource Management**: Texture and asset loading capabilities

#### Input System
- **Multi-Input Support**: Keyboard and mouse input handling
- **Event Processing**: Real-time input with state management
- **Configurable Controls**: Customizable key bindings

#### AI Framework
- **Behavior Trees**: Foundation for complex AI behaviors
- **State Machines**: Simple state-based AI for enemies
- **Pathfinding Ready**: Architecture supports future pathfinding integration

### Performance Characteristics
- **Target FPS**: 60 FPS with 16.67ms frame time
- **Entity Capacity**: Supports hundreds of simultaneous entities
- **Memory Efficiency**: Component pooling and reuse
- **Scalable Architecture**: System processing scales with entity count

### Platform Support
- **Linux**: Primary development platform (Ubuntu, Fedora)
- **Windows**: Cross-platform compatibility with MSVC
- **macOS**: Support through CMake and standard libraries

### Dependencies
- **C++20**: Modern C++ features and standard library
- **SFML 2.5+**: Graphics, window, and system management
- **CMake 3.15+**: Build system and dependency management
- **Doxygen**: Documentation generation (optional)

### Known Limitations
- Single-threaded processing (multithreading planned for v2.0)
- Basic collision detection (spatial partitioning planned)
- Limited animation system (full animation framework in development)
- No networking (multiplayer support planned for v1.5)

## [0.9.0] - 2024-12-18

### Added
- Initial project structure and CMake configuration
- Basic component and system interfaces
- Foundation for ECS architecture

### Technical Foundation
- Established C++ project with modern standards
- Created development environment and build system
- Defined initial architecture patterns

## [0.1.0] - 2024-12-15

### Added
- Project initialization
- Basic file structure
- Initial Git repository setup

---

## Version Numbering

This project follows [Semantic Versioning](https://semver.org/):

- **MAJOR** version for incompatible API changes
- **MINOR** version for backwards-compatible functionality additions  
- **PATCH** version for backwards-compatible bug fixes

### Development Phases

- **0.x.x**: Pre-release development versions
- **1.0.0**: First stable release with complete ECS framework
- **1.x.x**: Feature additions and improvements
- **2.0.0**: Major architectural changes (planned: multithreading, networking)

## Release Process

### Release Checklist

- [ ] All tests pass
- [ ] Documentation updated
- [ ] Performance benchmarks validated
- [ ] Breaking changes documented
- [ ] Migration guide provided (for major versions)
- [ ] Release notes written
- [ ] Version numbers updated in all files

### Backwards Compatibility

We maintain backwards compatibility within major versions:

- **API Stability**: Public interfaces remain stable
- **ABI Compatibility**: Binary compatibility for patch releases  
- **Deprecation Policy**: 2 minor version warning before removal

### Migration Guides

Major version releases include migration guides:

#### Migrating from 0.x to 1.0
1. Update component inheritance patterns
2. Migrate to new Registry API
3. Update system registration calls
4. Review breaking changes in documentation

## Support

### Version Support Policy

- **Latest Major**: Full support with features and bug fixes
- **Previous Major**: Security and critical bug fixes only
- **Older Versions**: Community support only

### End of Life

- **1.0.x**: Supported until 2.0.0 release + 6 months
- **Security Updates**: Critical security issues in supported versions

---

For detailed information about specific changes, see the commit history and pull request documentation.