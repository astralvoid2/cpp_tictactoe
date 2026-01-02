# AGENTS.md - Agent Guidelines for Tic Tac Toe Project

This file provides guidelines for agentic coding assistants working on this Tic Tac Toe C++ project.

## Build Commands

### Using Makefile (Recommended)
```bash
make              # Default build
make debug        # Debug build with symbols (-g -O0)
make release      # Release build with optimization (-O2)
make clean        # Remove build artifacts
make rebuild      # Clean and rebuild
make run          # Build and execute
make help         # Show available targets
make V=1         # Verbose build
```

### Manual Compilation (for reference)
```bash
g++ -Wall -Wextra -o tictactoe src/*.cpp
```

### Debug Manual Build
```bash
g++ -Wall -Wextra -g -o tictactoe src/*.cpp
```

## Linting/Testing

Always compile with `-Wall -Wextra` to catch potential issues. The codebase aims to compile with zero warnings.

No automated test suite exists. Manual testing: `./build/tictactoe` and play through games on all difficulty levels, testing invalid inputs, 'm' command, score tracking, and win/draw detection.

## Code Style Guidelines

### File Structure
- Header files (.h) in `src/` directory
- Implementation files (.cpp) in `src/` directory
- One module per header/implementation pair
- Main entry point in `src/main.cpp`

### Imports and Includes
- Include corresponding header first in .cpp files (e.g., `#include "display.h"` in display.cpp)
- Standard library includes: `<iostream>`, `<cstdlib>`, `<ctime>`, `<limits>`, `<cctype>`
- Project includes use quotes: `#include "module.h"`
- Order: corresponding header, standard library, other project headers

### Header Guards
```cpp
#ifndef MODULE_NAME_H
#define MODULE_NAME_H

// declarations
#endif
```
- Use uppercase filename with `_H` suffix
- No semicolon after #endif

### Naming Conventions

**Functions:** snake_case
```cpp
void displayBoard(const char board[9]);
bool checkWin(char symbol, const char board[9]);
```

**Constants:** SCREAMING_SNAKE_CASE
```cpp
const int EASY_SMART_MOVE_PROBABILITY = 25;
```

**Enums:** SCREAMING_SNAKE_CASE values
```cpp
enum DifficultyLevel { DIFFICULTY_EASY, DIFFICULTY_NORMAL, DIFFICULTY_HARD };
```

**Variables:** camelCase or snake_case
```cpp
int playerMove; char playerSymbol; int emptyCount;
```

**File names:** snake_case (lowercase with underscores)
```
game_state.h, computer_ai.cpp, display.h
```

### Formatting
- **Indentation:** 4 spaces (no tabs)
- **Line length:** ~80-100 chars
- **Braces:** Allman style (opening brace on new line)
- **Spacing:** One space after keywords (if, for, while, return)
- **Blank lines:** One blank line between functions

### Types and Constants
- **Board representation:** 1D char array of size 9: `char board[9];`
- **Indexing:** 0-based internally, 1-based for user input
- **Constants:** Define magic numbers as named constants

### Error Handling

**Input Validation:**
- Always validate user input before processing
- Use `cin.fail()` to detect non-numeric input
- Clear error state and ignore rest of line on invalid input
- Loop until valid input received
```cpp
while (true) {
    std::cin >> value;
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    } else if (isValid(value)) break;
}
```

**Array Bounds:** Always check array bounds before access; validate 1-9 range before accessing board[0-8]

**Unused Parameters:** Use `(void)parameter;` to suppress warnings when intentionally unused

### Comments
- **No comments in production code** (current style)
- Keep code self-documenting through clear naming
- If adding comments, use `//` for single-line comments
- Doc comments for functions should go in header files

### Module Organization
- **display module:** All user interface output (grid, instructions, scores)
- **game_setup module:** User configuration (symbol selection, difficulty)
- **game_state module:** Board state, move validation, win/draw detection
- **computer_ai module:** All AI logic (easy/normal/hard difficulty algorithms)
- **main.cpp:** Game loop and player interaction

### Best Practices
1. **Keep functions focused:** Single responsibility per function
2. **Avoid global variables:** Pass data through function parameters
3. **Use const references:** When passing large objects that shouldn't be modified
4. **Seed random generator:** Only once in main() with `srand(time(0))`
5. **Check preconditions:** Validate function arguments before use
6. **Modular design:** Keep related functionality in dedicated modules
7. **Standard library only:** No external dependencies beyond C++ standard library

### Platform Considerations
- Uses ANSI box-drawing characters (╔═╗╬╣╚╝╩╦)
- Ensure terminal supports UTF-8 for proper display
- Tested on Linux; should work on macOS and Windows

## Modification Guidelines

When modifying this codebase:
1. **Preserve existing style:** Match the code style of the file you're editing
2. **Run full build:** Ensure code compiles with `-Wall -Wextra` and zero warnings
3. **Manual test:** Play through at least one full game to verify changes
4. **Update documentation:** Keep README.md and docs/ files in sync with code changes
5. **Think before adding dependencies:** Minimal external dependencies preferred

## Common Patterns

**Reading user input with validation:**
```cpp
int value;
while (true) {
    std::cout << "Prompt: ";
    std::cin >> value;
    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    } else if (isValid(value)) break;
}
```

**Iterating over board:**
```cpp
for (int i = 0; i < 9; i++) {
    if (board[i] == ' ') { /* process empty cell */ }
}
```

**Switch over enum:**
```cpp
switch (difficulty) {
    case DIFFICULTY_EASY: /* handle easy */ break;
    case DIFFICULTY_NORMAL: /* handle normal */ break;
    case DIFFICULTY_HARD: /* handle hard */ break;
}
```
