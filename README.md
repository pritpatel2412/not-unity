# Survival Shooter

Smooth Player Movement: WASD controls with normalized diagonal movement
Mouse Aiming: Point and click shooting with visual feedback
Enemy Waves: Progressive difficulty with increasing spawn rates and enemy speed
Collision Detection: Circle-based collision with proper response
Health System: Damage with invincibility frames after taking hits
Score System: Points for kills and survival time
Particle Effects: Visual feedback for hits and kills
Game States: Menu, Playing, and Game Over screens
Restart Option: Quick restart without restarting the application

## Features

| Key | Action |
| --- | --- |
| W, A, S, D | Move player |
| Mouse | Aim direction |
| Left Click | Shoot bullet |
| Enter/Space | Start game / Restart |
| Escape | Quit to menu / Exit |

## Controls

## Dependencies

### Installing SFML

Ubuntu/Debian:
```bash
sudo apt-get install libsfml-dev
```

Fedora:
```bash
sudo dnf install SFML-devel
```

macOS (Homebrew):
```bash
brew install sfml
```

Windows (vcpkg):
```bash
vcpkg install sfml
```

## Build Instructions

```bash
# Clone or extract the project
cd survival-shooter

# Create build directory
mkdir build && cd build

# Configure with CMake
cmake ..

# Build
cmake --build . --config Release

# Run
./SurvivalShooter
```

## How to Run

After building, run the executable from the build directory:

```bash
./SurvivalShooter
```

The game will start in the main menu. Press Enter to begin playing.

## Architecture

The project follows a clean, modular architecture demonstrating advanced C++ concepts:

### Design Patterns Used

| Pattern | Usage |
| --- | --- |
| State Machine | MenuState, PlayState, GameOverState for screen management |
| RAII | ResourceManager with automatic cleanup, SFML wrappers |
| Polymorphism | Entity base class with virtual update/draw/collision |
| Smart Pointers | unique_ptr for all entities and resources |

### Class Hierarchy

```text
Entity (abstract)
├── Player
├── Enemy
├── Bullet
└── Particle

GameState (abstract)
├── MenuState
├── PlayState
└── GameOverState

Game (orchestrates)
├── GameWorld (entity management)
├── State stack
└── ResourceManagers
```

### Key C++ Features Demonstrated

- Move semantics: Entity containers use `std::move` for efficiency
- Const-correctness: Methods properly marked `const`, `const` references for read-only access
- Smart pointers: `std::unique_ptr` exclusively, no raw `new`/`delete`
- STL containers: `std::vector`, `std::stack`, `std::unordered_map`
- Templates: `ResourceManager<T>` with explicit instantiations
- Modern C++20: `constexpr`, `std::clamp`, designated initializers where applicable

### Memory Safety

- No raw pointers for ownership
- No memory leaks possible with `unique_ptr`
- Exception-safe resource loading with RAII fallback

## Architecture Explanation

The game architecture demonstrates production-quality C++ game development through several key design decisions:

**Entity System with Polymorphism**: All game objects inherit from an abstract `Entity` base class with pure virtual `update()` and `onCollision()` methods. This allows the `GameWorld` to store heterogeneous objects in homogeneous containers and process them uniformly.

**RAII Resource Management**: The `ResourceManager<T>` template owns all textures, sounds, and fonts through `std::unique_ptr`. Resources are loaded once and referenced throughout the application lifetime, with automatic cleanup when the manager is destroyed.

**State Machine Pattern**: Game screens are implemented as states in a stack-based state machine. This decouples screen logic (menu vs. gameplay vs. game over) and allows clean transitions without massive switch statements.

**Smart Pointer Strategy**: `std::unique_ptr` is used exclusively for all heap-allocated objects. The `EntityPtr` alias and vector of unique pointers in `GameWorld` ensure that entities are automatically destroyed when removed from the game, preventing memory leaks even during exceptions.

**Const-Correctness**: The codebase uses const extensively—`const` methods for read-only access, `const` references for parameters, and `const` iterators. This communicates intent to the compiler and other developers, enabling optimizations and preventing accidental mutations.

**Move Semantics**: The `GameWorld` and `Game` classes are movable but not copyable, reflecting their unique resource ownership. The state stack uses `std::move` to transfer state ownership efficiently.

**Performance Considerations**: The erase-remove idiom efficiently removes dead entities in O(n) time. Enemy spawning uses edge-based positioning with distance checks to prevent unfair spawns. Delta time clamping prevents physics spirals on frame drops.
