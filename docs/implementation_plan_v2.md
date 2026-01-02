# Tic Tac Toe - Player vs Computer - Implementation Plan v2

## Project Overview
Enhanced version of the console-based Tic Tac Toe game with improved AI difficulty levels, better user experience, and modular code architecture. Features include intelligent AI with multiple difficulty levels, position map reference, and organized code structure.

## Requirements

### Functional Requirements
1. **Language**: C++
2. **Game Mode**: Player vs Computer
3. **Features**:
   - Player chooses symbol (X or O)
   - Computer AI with 3 difficulty levels:
     - Easy: 25% chance to make smart move, mostly defensive
     - Normal: 1 move ahead planning
     - Hard: 2 moves ahead planning (with small possibility for player to win)
   - Play again functionality
   - Score tracking across multiple games
   - Input validation for all user inputs
   - Position map reference during gameplay (e.g., enter 'm' to view map)
4. **Display**: ANSI box-drawing characters for grid
   - Improved initial flow: symbol selection before showing instructions

### Technical Requirements
- Modular file structure with separate .cpp/.h files
- Uses gcc/g++ for compilation
- No external dependencies beyond standard library

## Architecture

### File Structure
```
tictactoe/
├── src/
│   ├── game_setup.h          # Setup function prototypes
│   ├── game_setup.cpp        # Symbol selection, skill level, initialization
│   ├── game_state.h           # Game state function prototypes
│   ├── game_state.cpp         # Board management, win/draw checking, move validation
│   ├── computer_ai.h          # AI function prototypes
│   ├── computer_ai.cpp        # AI logic for all difficulty levels
│   ├── display.h              # Display function prototypes
│   ├── display.cpp            # All display functions (grid, instructions, scores)
│   └── main.cpp               # Entry point and main game loop
├── docs/
│   ├── implementation_plan.md        # v1 plan
│   └── implementation_plan_v2.md      # This file
└── README.md                    # Compilation and usage instructions
```

### Data Structures

**Board Representation**
- 1D char array of size 9 (indices 0-8)
- Values: 'X', 'O', or ' ' (space for empty)
- Mapping: user inputs 1-9 map to indices 0-8

**Score Tracking**
- Two integer variables: `playerScore`, `computerScore`
- Persisted across game sessions within program run

**Difficulty Level**
- Enum: `DIFFICULTY_EASY`, `DIFFICULTY_NORMAL`, `DIFFICULTY_HARD`

## Module Specifications

### Module: display (display.h/cpp)

#### Functions

**`void displayWelcome()`**
- Displays welcome message at program start

**`void displayInstructions()`**
- Shows position number mapping:
  ```
    1 | 2 | 3
   ---+---+---
    4 | 5 | 6
   ---+---+---
    7 | 8 | 9
  ```
- Brief explanation of controls (enter 1-9, 'm' for map)

**`void displayBoard(const char board[9])`**
- Renders 3x3 grid using ANSI box characters
- Board indices 0-8 map to cells left-to-right, top-to-bottom

**`void displayScore(int playerScore, int compScore)`**
- Shows current score: "Player: X | Computer: Y"

**`void displaySkillSelection()`**
- Displays skill level options for user selection

**`void displayResult(char result, char playerSymbol, char compSymbol)`**
- Displays game result (win, lose, draw) with appropriate message

### Module: game_setup (game_setup.h/cpp)

#### Functions

**`char chooseSymbol()`**
- Prompts user to select X or O
- Returns the player's chosen symbol
- Validates input (only X/x/O/o accepted)
- Computer gets opposite symbol

**`DifficultyLevel chooseDifficulty()`**
- Prompts user to select difficulty level:
  1. Easy
  2. Normal
  3. Hard
- Returns selected difficulty level
- Validates input (only 1, 2, 3 accepted)

**`void initializeGame(char board[9])`**
- Resets board to all empty spaces
- Called at start of each new game

### Module: game_state (game_state.h/cpp)

#### Functions

**`void resetBoard(char board[9])`**
- Sets all positions to ' ' (empty)
- Called at start of each new game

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

**`bool isGameOver(const char board[9])`**
- Returns true if either player has won or it's a draw

**`int countEmptyCells(const char board[9])`**
- Returns number of empty cells on the board
- Used by AI for decision making

**`bool isBoardFull(const char board[9])`**
- Returns true if no empty cells exist
- Used by AI for game termination conditions

### Module: computer_ai (computer_ai.h/cpp)

#### Data Structures

```cpp
enum DifficultyLevel {
    DIFFICULTY_EASY,
    DIFFICULTY_NORMAL,
    DIFFICULTY_HARD
};
```

#### Functions

**`void computerMove(char board[9], char compSymbol, char playerSymbol, DifficultyLevel difficulty)`**
- Main AI entry point
- Routes to appropriate difficulty function based on `difficulty` parameter

**`int getBestMoveEasy(char board[9], char compSymbol, char playerSymbol)`**
- Easy difficulty logic:
  - 25% chance to make a smart move (defensive blocking)
  - 75% chance to make random move
  - Defensive: if player has 2 in a row with empty third, block it
  - Returns position (1-9)

**`int getBestMoveNormal(char board[9], char compSymbol, char playerSymbol)`**
- Normal difficulty logic:
  - 1 move ahead planning using simple lookahead
  - Checks:
    1. Can computer win now? Take it
    2. Will player win next? Block it
    3. Take center if available
    4. Take a corner
    5. Take any available edge
  - Returns position (1-9)

**`int getBestMoveHard(char board[9], char compSymbol, char playerSymbol)`**
- Hard difficulty logic:
  - 2 moves ahead using minimax algorithm with limited depth
  - Minimax algorithm implementation:
    - Score win for AI: +10
    - Score loss for AI: -10
    - Score draw: 0
    - Preference: win > draw > loss
  - Adds small probability (10-15%) of making a suboptimal move to allow player to win
  - Returns position (1-9)

**Helper Functions for AI:**

**`int minimax(char board[9], int depth, bool isMaximizing, char compSymbol, char playerSymbol)`**
- Recursive minimax implementation
- Explores possible moves to a depth of 2
- Returns score for current board position

**`bool canWinNow(char board[9], char symbol)`**
- Returns true if placing symbol in any empty cell results in immediate win

**`int findWinningMove(char board[9], char symbol)`**
- Finds a move that makes `symbol` win immediately
- Returns position (1-9) or 0 if none exists

**`int findBlockingMove(char board[9], char symbol)`**
- Finds a move that prevents `symbol` from winning on next turn
- Returns position (1-9) or 0 if none exists

**`bool isCenterAvailable(const char board[9])`**
- Returns true if center cell (position 5) is empty

**`bool isCornerAvailable(const char board[9], int& cornerPos)`**
- Checks if any corner (positions 1, 3, 7, 9) is available
- Returns true and sets `cornerPos` to available corner
- Returns false if no corners available

**`int getRandomEmptyCell(char board[9])`**
- Returns a random empty cell position (1-9)
- Used as fallback and for easy mode randomness

### Module: main.cpp

#### Functions

**`int main()`**
1. Seed random number generator (`srand(time(0))`)
2. Display welcome message
3. Call `chooseSymbol()` to get player's symbol
4. Call `chooseDifficulty()` to get difficulty level
5. Display instructions (position map)
6. Determine computer's symbol (opposite of player's)
7. Initialize scores to 0-0
8. Main game loop:
   - Call `playGame()` with current symbols, scores, and difficulty
   - Display final score
   - Call `playAgain()`
   - Loop until player quits
9. Display final scores and goodbye message
10. Return 0

**`void playGame(char playerSymbol, char compSymbol, int& playerScore, int& compScore, DifficultyLevel difficulty)`**
- Manages a single game:
  - Resets board
  - Loops turns until win or draw:
    - Displays board and score
    - Gets validated player move (with 'm' option for map)
    - Makes player move
    - Checks player win/draw
    - Computer moves (with AI based on difficulty) if game continues
    - Checks computer win/draw
  - Displays result and updates scores
- Uses reference parameters to update scores

**`int getPlayerMove(char board[9])`**
- Gets player input with validation
- Handles 'm' input to display position map
- Returns validated move position (1-9)

**`bool playAgain()`**
- Prompts user: "Play again? (y/n)"
- Returns true for 'y'/'Y', false otherwise

### Input Validation Strategy

#### Symbol Selection
- Use `cin` with single character
- Convert to uppercase
- Accept only 'X' or 'O'
- Clear input buffer after reading
- Loop until valid input

#### Difficulty Selection
- Read integer using `cin`
- Check `cin.fail()` for non-integer input
- Validate range (1-3)
- On failure: clear cin, ignore buffer, display error, loop

#### Move Selection
- Read integer or 'm' using `cin`
- Check for 'm' character first:
  - If 'm': display position map, prompt again
- Check `cin.fail()` for non-integer input
- Validate range (1-9)
- Check `isValidMove()` for empty cell
- On failure: clear cin, ignore buffer, display error, loop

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
            │   Display Welcome   │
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
            │ Choose Difficulty    │
            │ (1=Easy,2=Normal,   │
            │  3=Hard)             │
            └─────────────────────┘
                      │
                      ▼
            ┌─────────────────────┐
            │  Display Instructions│
            │  (Position Map)      │
            └─────────────────────┘
                      │
                      ▼
            ┌─────────────────────┐
            │  Determine Comp      │
            │  Symbol              │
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
            │ ('m' for map)       ││             │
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
                        │  ┌────────────────┐    │
                        │  │Computer Move    │    │
                        │  │(AI based on     │    │
                        │  │ difficulty)     │    │
                        │  └────────────────┘    │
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

## AI Difficulty Algorithms

### Easy Mode Algorithm
```cpp
1. Generate random number 0-99
2. If random < 25:
   a. Check if player has 2 in a row with empty third
   b. If yes, block that position
   c. If no, make random move
3. Else (random >= 75):
   a. Make random move to any empty cell
```

### Normal Mode Algorithm (1-move lookahead)
```cpp
Priority order:
1. Can computer win now? Take winning position
2. Will player win next? Block player's winning position
3. Is center (position 5) available? Take center
4. Is any corner (1, 3, 7, 9) available? Take random corner
5. Is any edge (2, 4, 6, 8) available? Take random edge
```

### Hard Mode Algorithm (2-move lookahead with minimax)
```cpp
1. Generate random number 0-99
2. If random < 10-15 (configurable):
   a. Make random move (allow player to win sometimes)
3. Else:
   a. Run minimax with depth limit of 2
   b. Scoring:
      - Computer wins: +10
      - Player wins: -10
      - Draw: 0
   c. For each possible move:
      - Simulate move
      - Get minimax score
      - Track best score and position
   d. Return position with best score

Minimax function:
- If computer wins: return +10 - depth (prefer faster wins)
- If player wins: return -10 + depth (prefer slower losses)
- If draw or depth limit reached: return 0
- If maximizing (computer's turn): return max of all child scores
- If minimizing (player's turn): return min of all child scores
```

## Edge Cases & Error Handling

1. **Non-integer input for moves**: Clear cin, ignore buffer, prompt again
2. **Out of range input**: Display error, prompt again
3. **Already occupied cell**: Display error, prompt again
4. **'m' command during move**: Display position map, prompt for move again
5. **Invalid symbol choice**: Display error, prompt again
6. **Invalid difficulty choice**: Display error, prompt again
7. **No valid moves for computer**: Should not occur (game ends on draw first)

## Compilation

```bash
g++ -Wall -Wextra -o tictactoe src/*.cpp
```

Or with debugging:
```bash
g++ -Wall -Wextra -g -o tictactoe src/*.cpp
```

## Execution

```bash
./tictactoe
```

## Configuration Constants

Configurable values in `computer_ai.h`:
- `EASY_SMART_MOVE_PROBABILITY`: 25 (percentage)
- `HARD_ERROR_PROBABILITY`: 10 (percentage)
- `MINIMAX_DEPTH_HARD`: 2
- `MINIMAX_DEPTH_NORMAL`: 1 (for normal mode enhancement)

## Future Enhancements (Not in v2)

1. Graphics-based display (SDL, SFML, etc.)
2. Network multiplayer
3. Undo/redo functionality
4. Move history log
5. Custom difficulty levels
6. Sound effects
