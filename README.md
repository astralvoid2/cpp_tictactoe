# Tic Tac Toe - Player vs Computer

A console-based Tic Tac Toe game in C++ where you can play against the computer with three different difficulty levels.

## Features

- **Player vs Computer** gameplay
- **3 Difficulty Levels**:
  - **Easy**: 25% chance of smart moves (mostly random, defensive blocking)
  - **Normal**: 1-move ahead AI (wins, blocks, takes center/corners/edges)
  - **Hard**: 2-move minimax AI with 10% error rate
- **Choose your symbol** (X or O)
- **Position map reference** - Press 'm' anytime during gameplay
- **Score tracking** across multiple games
- **Input validation** for all user inputs
- **ANSI box-drawing characters** for the game grid

## Project Structure

```
tictactoe/
├── src/
│   ├── computer_ai.cpp/h    # AI logic for all difficulty levels
│   ├── display.cpp/h        # Display functions (grid, instructions, scores)
│   ├── game_setup.cpp/h    # Symbol selection and difficulty setup
│   ├── game_state.cpp/h    # Board management and win checking
│   └── main.cpp            # Main game loop
├── docs/
│   ├── implementation_plan.md        # v1 plan
│   └── implementation_plan_v2.md      # v2 plan (current)
└── README.md
```

## Compilation

### Basic Compilation
```bash
g++ -o tictactoe src/*.cpp
```

### With Warnings (Recommended)
```bash
g++ -Wall -Wextra -o tictactoe src/*.cpp
```

### With Debug Information
```bash
g++ -Wall -Wextra -g -o tictactoe src/*.cpp
```

## Running the Game

```bash
./tictactoe
```

## How to Play

1. **Welcome**: The game will display a welcome message
2. **Choose Symbol**: Select 'X' or 'O' as your symbol
3. **Select Difficulty**: Choose from:
   - 1. Easy
   - 2. Normal
   - 3. Hard
4. **View Instructions**: The position map will be shown:
   ```
     1 | 2 | 3
    ---+---+---
     4 | 5 | 6
    ---+---+---
     7 | 8 | 9
   ```
5. **Play**: Enter a number (1-9) to place your symbol
6. **Reference**: Press 'm' at any time to view the position map again
7. **Continue**: Choose to play again or quit after each game

## Game Controls

- **1-9**: Place your symbol in the corresponding cell
- **m**: View the position map (cell numbering)
- **y/n**: Answer yes/no prompts (play again, etc.)

## Game Rules

- The board is a 3x3 grid
- Players take turns placing their symbol (X or O)
- First player to get 3 symbols in a row (horizontally, vertically, or diagonally) wins
- If the board is full with no winner, it's a draw
- Score is tracked across all games played in the current session

## Difficulty Levels

### Easy
- 25% chance to make a smart move
- Primarily focuses on defensive blocking
- Otherwise makes random moves
- Good for beginners or casual play

### Normal
- Uses 1-move lookahead strategy
- Prioritizes:
  1. Win if possible
  2. Block opponent's winning move
  3. Take the center
  4. Take a corner
  5. Take an edge
- Provides a moderate challenge

### Hard
- Uses minimax algorithm with 2-move lookahead
- Has a 10% chance of making a suboptimal move (allowing the player to win)
- Generally plays optimally but can make occasional mistakes
- Challenging but not impossible to beat

## Requirements

- **C++ Compiler**: g++ (version 4.8 or later recommended)
- **Operating System**: Linux, macOS, or Windows (with proper terminal support for ANSI characters)
- **Standard Library**: C++11 or later

## Technical Details

### Modules

- **display**: All output functions (welcome, instructions, board display, scores)
- **game_setup**: Symbol selection and difficulty level configuration
- **game_state**: Board management, move validation, win/draw detection
- **computer_ai**: AI algorithms for all three difficulty levels
- **main**: Game loop and player interaction

### AI Algorithms

- **Easy**: Random with 25% probability of blocking opponent
- **Normal**: Priority-based strategy with 1-move lookahead
- **Hard**: Minimax algorithm with depth limit of 2 and 10% error probability

### Code Conventions

- Modular design with separate header and implementation files
- Consistent naming conventions
- Input validation for all user inputs
- Clear error messages for invalid inputs

## Future Enhancements

Potential features for future versions:

- Graphical user interface (SDL, SFML, etc.)
- Network multiplayer
- Undo/redo functionality
- Move history log
- Customizable difficulty levels
- Sound effects
- Save/load game sessions

## License

This project is open source and available for educational purposes.

## Version History

- **v2.0**: Modular architecture, 3 difficulty levels, position map reference
- **v1.0**: Basic implementation with single file, random AI

## Contributing

Feel free to fork this project and submit pull requests for improvements!
