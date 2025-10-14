# Engine Changelog

## Version 1.2.0 - Latest Update

### New Features
- **Enemy AI Combat System**: Enemies now actively shoot at players
- **Differentiated Projectiles**: Separate sprites for player and enemy missiles
- **Enhanced Collision Detection**: Player death on enemy missile impact
- **Factory Pattern Implementation**: Dedicated missile factories for different projectile types

### Configuration
- Player Health: 100 HP
- Enemy Health: 50 HP  
- Player Missile Damage: 25
- Enemy Missile Damage: 15
- AI Shooting Rate: 2% chance per frame

### Technical Improvements
- Added configuration constants throughout the engine
- Improved documentation with Doxygen comments
- Enhanced type safety with helper methods
- Optimized collision detection with epsilon constants

### Bug Fixes
- Fixed missile sprite differentiation
- Corrected collision system for player death
- Improved weapon system factory selection logic

---

*Engine developed for EPITECH R-Type project*