# Tic Tac Toe - Player vs Computer - Implementation Plan

## Project Overview
Create a console-based Tic Tac Toe game in C++ where a human player plays against a simple AI (random moves). Features include symbol selection, score tracking across games, input validation, and ANSI box-drawing characters for the grid display.

## Requirements

### Functional Requirements
1. **Language**: C++
2. **Game Mode**: Player vs Computer
3. **Features**:
   - Player chooses symbol (X or O)
   - Computer uses simple AI (random valid moves)
   - Play again functionality
   - Score tracking across multiple games
   - Input validation for all user inputs
4. **Display**: ANSI box-drawing characters for grid

### Technical Requirements
- Single file implementation (`main.cpp`)
- Uses gcc/g++ for compilation
- No external dependencies beyond standard library

## Architecture

### File Structure
```
tictactoe/
├── main.cpp       # All game logic
└── docs/
    └── implementation_plan.md  # This file
```

### Data Structures

**Board Representation**
- 1D char array of size 9 (indices 0-8)
- Values: 'X', 'O', or ' ' (space for empty)
- Mapping: user inputs 1-9 map to indices 0-8

**Score Tracking**
- Two integer variables: `playerScore`, `computerScore`
- Persisted across game sessions within program run

### Function Specifications

#### Setup Functions

**`char chooseSymbol()`**
- Prompts user to select X or O
- Returns the player's chosen symbol
- Validates input (only X/x/O/o accepted)
- Computer gets opposite symbol

**`void resetBoard(char board[9])`**
- Sets all positions to ' ' (empty)
- Called at start of each new game

#### Display Functions

**`void displayBoard(const char board[9])`**
- Renders 3x3 grid using ANSI box characters:
  ```
  ╔═══╦═══╦═══╗
  ║ X ║ O ║   ║
  ╠═══╬═══╬═══╣
  ║   ║ X ║   ║
  ╠═══╬═══╬═══╣
  ║ O ║   ║ X ║
  ╚═══╩═══╩═══╝
  ```
- Board indices 0-8 map to cells left-to-right, top-to-bottom

**`void displayScore(int playerScore, int compScore)`**
- Shows current score: "Player: X | Computer: Y"

**`void displayInstructions()`**
- Brief explanation of controls (enter 1-9)

#### Game Logic Functions

**`bool isValidMove(int pos, const char board[9])`**
- Checks pos is in range 1-9
- Checks board[pos-1] is empty (' ')
- Returns true if valid move, false otherwise

**`void makeMove(int pos, char symbol, char board[9])`**
- Sets board[pos-1] = symbol
- Assumes move has been validated

**`bool checkWin(char symbol, const char board[9])`**
- Checks all 8 winning combinations:
  - Rows: (0,1,2), (3,4,5), (6,7,8)
  - Columns: (0,3,6), (1,4,7), (2,5,8)
  - Diagonals: (0,4,8), (2,4,6)
- Returns true if symbol occupies all positions in any combination

**`bool checkDraw(const char board[9])`**
- Checks all cells are not empty
- Only called after checking win conditions
- Returns true if board full with no winner

**`void computerMove(char board[9], char compSymbol)`**
- Finds all empty positions (cells with ' ')
- Selects one randomly
- Places `compSymbol` at selected position
- Assumes at least one valid move exists

#### Game Flow Functions

**`void playGame(char playerSymbol, char compSymbol, int& playerScore, int& compScore)`**
- Manages a single game:
  - Resets board
  - Loops turns until win or draw:
    - Displays board and score
    - Gets validated player move
    - Makes player move
    - Checks player win/draw
    - Computer moves if game continues
    - Checks computer win/draw
  - Displays result and updates scores
- Uses reference parameters to update scores

**`bool playAgain()`**
- Prompts user: "Play again? (y/n)"
- Returns true for 'y'/'Y', false otherwise

#### Main Function

**`int main()`**
1. Seed random number generator (`srand(time(0))`)
2. Display welcome message and instructions
3. Call `chooseSymbol()` to get player's symbol
4. Initialize scores to 0-0
5. Main game loop:
   - Call `playGame()` with current symbols and scores
   - Display final score
   - Call `playAgain()`
   - Loop until player quits
6. Display final scores and goodbye message
7. Return 0

### Input Validation Strategy

#### Symbol Selection
- Use `cin` with single character
- Convert to uppercase
- Accept only 'X' or 'O'
- Clear input buffer after reading
- Loop until valid input

#### Move Selection
- Read integer using `cin`
- Check `cin.fail()` for non-integer input
- Validate range (1-9)
- Check `isValidMove()` for empty cell
- On failure:
  - Clear error state: `cin.clear()`
  - Ignore rest of line: `cin.ignore(numeric_limits<streamsize>::max(), '\n')`
  - Display error message
  - Loop until valid input

#### Play Again Prompt
- Read single character
- Accept 'y', 'Y', 'n', 'N'
- Loop until valid input

## Game Flow Diagram

```
                    START
                      │
                      ▼
            ┌─────────────────────┐
            │  Welcome Message    │
            │  & Instructions     │
            └─────────────────────┘
                      │
                      ▼
            ┌─────────────────────┐
            │   Choose Symbol     │
            │   (X or O)          │
            └─────────────────────┘
                      │
                      ▼
            ┌─────────────────────┐
            │  Initialize Scores  │
            │  playerScore = 0    │
            │  computerScore = 0  │
            └─────────────────────┘
                      │
                      ▼
              ┌───────────────┐
              │   Game Loop   │◄────────────────────┐
              └───────────────┘                     │
                      │                            │
                      ▼                            │
            ┌─────────────────────┐               │
            │     Reset Board     │               │
            └─────────────────────┘               │
                      │                            │
                      ▼                            │
              ┌───────────────┐                   │
              │  Turn Loop    │◄────┐             │
              └───────────────┘     │             │
                      │            │             │
                      ▼            │             │
            ┌─────────────────────┐│             │
            │ Display Board &     ││             │
            │ Display Score       ││             │
            └─────────────────────┘│             │
                      │            │             │
                      ▼            │             │
            ┌─────────────────────┐│             │
            │ Get Player Move     ││             │
            │ (with validation)   ││             │
            └─────────────────────┘│             │
                      │            │             │
                      ▼            │             │
            ┌─────────────────────┐│             │
            │ Make Player Move    ││             │
            └─────────────────────┘│             │
                      │            │             │
                      ▼            │             │
            ┌─────────────────────┐│             │
            │ Check Player Win?   ││             │
            └─────────────────────┘│             │
                │          │        │             │
               YES         NO       │             │
                │          │        │             │
                ▼          ▼        │             │
        ┌──────────┐ ┌────────────┐ │             │
        │Update P  │ │Check Draw? │ │             │
        │Score     │ └────────────┘ │             │
        └──────────┘   │     │     │             │
                      YES     NO    │             │
                        │     │     │             │
                        │     ▼     │             │
                        │  ┌────────────┐         │
                        │  │Computer Move│        │
                        │  └────────────┘         │
                        │        │                │
                        │        ▼                │
                        │  ┌────────────┐         │
                        │  │Check Comp  │         │
                        │  │Win?        │         │
                        │  └────────────┘         │
                        │   │     │               │
                        │  YES     NO             │
                        │   │     │               │
                        │   ▼     ▼               │
                        │ ┌──────┐ ┌──────────┐   │
                        │ │Update│ │Check Draw│   │
                        │ │C Score│ │?         │   │
                        │ └──────┘ └──────────┘   │
                        │              │          │
                        └──────────────┴──────────┘
                                     │
                                     ▼
                           ┌─────────────────────┐
                           │ Display Result &    │
                           │ Updated Score       │
                           └─────────────────────┘
                                     │
                                     ▼
                           ┌─────────────────────┐
                           │   Play Again?       │
                           └─────────────────────┘
                               │          │
                              YES         NO
                               │          │
                               └──────────┘
                                          │
                                          ▼
                                ┌─────────────────────┐
                                │ Display Final Scores│
                                │ & Goodbye Message   │
                                └─────────────────────┘
                                          │
                                          ▼
                                        END
```

## Edge Cases & Error Handling

1. **Non-integer input for moves**: Clear cin, ignore buffer, prompt again
2. **Out of range input**: Display error, prompt again
3. **Already occupied cell**: Display error, prompt again
4. **Invalid symbol choice**: Default to 'X' or prompt again
5. **No valid moves for computer**: Should not occur (game ends on draw first)

## Compilation

```bash
g++ -o tictactoe main.cpp
```

Or with warnings:
```bash
g++ -Wall -Wextra -o tictactoe main.cpp
```

## Execution

```bash
./tictactoe
```
