# Conway's Game of Life - C++ SDL2 Implementation

A complete implementation of Conway's Game of Life cellular automaton with real-time graphics and interactive controls.

## Overview

Conway's Game of Life is a zero-player game and cellular automaton devised by mathematician John Horton Conway. It consists of a grid of cells which, based on a few mathematical rules, can live, die, or multiply. Despite its simplicity, it can produce complex and fascinating patterns.

## Rules

The universe of the Game of Life is an infinite two-dimensional orthogonal grid of square cells, each of which is in one of two possible states: alive or dead. Every cell interacts with its eight neighbors. At each step in time, the following transitions occur:

1. **Survival**: Any live cell with 2 or 3 live neighbors survives to the next generation
2. **Birth**: Any dead cell with exactly 3 live neighbors becomes a live cell
3. **Death**: All other live cells die in the next generation, and all other dead cells stay dead

## Features

- **Real-time visualisation** with SDL2 graphics
- **Interactive controls** for pause/play, clearing, and randomising
- **Mouse interaction** to toggle individual cells
- **Pre-loaded classic patterns** (Glider, Blinker, Block)
- **Grid visualisation** with clear cell boundaries
- **Generation counter** tracking simulation progress

## Requirements

### System Requirements
- macOS (tested on macOS 15.2)
- Xcode with C++ support
- Homebrew package manager

### Dependencies
- SDL2 graphics library

## Installation

### 1. Install SDL2
```bash
brew install sdl2
```

### 2. Create Xcode Project
1. Open Xcode
2. Create new **macOS Command Line Tool** project
3. Choose **C++** as language
4. Name it `CellularAutomatonGraphics`

### 3. Configure SDL2 in Xcode
1. **Project Settings → Build Settings**
2. **Header Search Paths**: Add `/opt/homebrew/include/SDL2`
3. **Library Search Paths**: Add `/opt/homebrew/lib`
4. **Build Phases → Link Binary With Libraries**: Add `libSDL2.dylib` from `/opt/homebrew/lib/`

### 4. Add Source Code
Replace the default `main.cpp` with the provided cellular automaton code.

## Controls

| Key/Action | Function |
|------------|----------|
| **SPACE** | Play/Pause simulation |
| **C** | Clear all cells |
| **R** | Randomise grid (30% alive probability) |
| **Mouse Click** | Toggle individual cell (alive ↔ dead) |
| **ESC** | Exit program |

## Usage

### Running the Simulation
1. Build and run the project in Xcode (`Cmd + R`)
2. A window will open showing the initial patterns
3. Press **SPACE** to start the simulation
4. Use mouse clicks to create custom patterns
5. Press **R** to see random evolution patterns

### Creating Patterns
- **Manual**: Click individual cells while paused to create custom patterns
- **Random**: Press **R** to fill ~30% of cells randomly
- **Clear**: Press **C** to start with empty grid

## Classic Patterns Included

### Glider
A small pattern that travels across the grid diagonally:
```
.#.
..#
###
```

### Blinker (Oscillator)
A pattern that alternates between horizontal and vertical:
```
###
```
↔
```
.#.
.#.
.#.
```

### Block (Still Life)
A stable 2x2 square that never changes:
```
##
##
```

## Technical Details

### Architecture
- **Grid Class**: Manages cell states and implements Conway's rules
- **Simulation Class**: Handles SDL2 rendering, input events, and game loop
- **Double Buffering**: Uses current/next generation grids for smooth updates

### Performance
- **Grid Size**: 80x60 cells (4,800 total)
- **Cell Size**: 10px each (800x600 window)
- **Update Rate**: 200ms between generations (5 FPS)
- **Rendering**: Hardware-accelerated via SDL2

### Code Structure
```cpp
class Grid {
    // Cell state management
    // Pattern generation
    // Conway's rule implementation
    // SDL2 rendering
};

class Simulation {
    // Main game loop
    // Event handling
    // Timing control
};
```

## Extending the Project

### Add New Patterns
Create functions similar to `addGlider()`:
```cpp
void addToad(int startX, int startY) {
    // 2-period oscillator
    setCell(startX + 1, startY, true);
    setCell(startX + 2, startY, true);
    setCell(startX + 3, startY, true);
    setCell(startX, startY + 1, true);
    setCell(startX + 1, startY + 1, true);
    setCell(startX + 2, startY + 1, true);
}
```

### Modify Rules
Change the rules in `Grid::update()` to experiment with different cellular automata:
```cpp
// Example: Different survival/birth rules
if (alive) {
    next[y][x] = (neighbors == 1 || neighbors == 3); // Modified rule
} else {
    next[y][x] = (neighbors == 2); // Modified birth condition
}
```

### Add Features
- Save/load patterns to files
- Adjust simulation speed with +/- keys
- Color coding for cell age
- Population statistics
- Zoom in/out functionality

## Troubleshooting

### Build Errors
- **SDL2 not found**: Verify SDL2 installed with `brew list sdl2`
- **Library linking errors**: Check library search paths point to `/opt/homebrew/lib`
- **Header not found**: Ensure header search path is `/opt/homebrew/include/SDL2`

### Runtime Issues
- **Window doesn't open**: Check console for SDL error messages
- **Poor performance**: Reduce grid size or increase update interval
- **Random crashes**: Ensure proper SDL cleanup in destructors

## Learning Resources

- [Conway's Game of Life - Wikipedia](https://en.wikipedia.org/wiki/Conway%27s_Game_of_Life)
- [SDL2 Documentation](https://wiki.libsdl.org/SDL2/FrontPage)
- [LifeWiki - Pattern Encyclopedia](https://www.conwaylife.com/wiki/Main_Page)

## License

This implementation is for educational purposes. Feel free to modify and extend for learning about cellular automata, C++ graphics programming, and simulation techniques.

## Future Enhancements

- **Infinite Grid**: Implement wrapping or expandable boundaries
- **Pattern Library**: Load classic patterns from RLE files
- **Performance Optimisation**: Spatial partitioning for large grids
- **3D Version**: Extend to three-dimensional cellular automata
- **Web Version**: Port to WebAssembly for browser compatibility
