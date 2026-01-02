#ifndef GAME_SETUP_H
#define GAME_SETUP_H

enum DifficultyLevel {
    DIFFICULTY_EASY,
    DIFFICULTY_NORMAL,
    DIFFICULTY_HARD
};

char chooseSymbol();
DifficultyLevel chooseDifficulty();
void initializeGame(char board[9]);

#endif
