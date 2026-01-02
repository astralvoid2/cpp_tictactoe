#include "computer_ai.h"
#include "game_state.h"
#include <cstdlib>
#include <ctime>

void computerMove(char board[9], char compSymbol, char playerSymbol, DifficultyLevel difficulty) {
    int move = 0;

    switch (difficulty) {
        case DIFFICULTY_EASY:
            move = getBestMoveEasy(board, compSymbol, playerSymbol);
            break;
        case DIFFICULTY_NORMAL:
            move = getBestMoveNormal(board, compSymbol, playerSymbol);
            break;
        case DIFFICULTY_HARD:
            move = getBestMoveHard(board, compSymbol, playerSymbol);
            break;
    }

    if (move > 0 && move <= 9) {
        board[move - 1] = compSymbol;
    }
}

int getBestMoveEasy(char board[9], char compSymbol, char playerSymbol) {
    (void)compSymbol;
    int randomChance = rand() % 100;

    if (randomChance < EASY_SMART_MOVE_PROBABILITY) {
        int blockMove = findBlockingMove(board, playerSymbol);
        if (blockMove > 0) {
            return blockMove;
        }
    }

    return getRandomEmptyCell(board);
}

int getBestMoveNormal(char board[9], char compSymbol, char playerSymbol) {
    int winningMove = findWinningMove(board, compSymbol);
    if (winningMove > 0) {
        return winningMove;
    }

    int blockingMove = findBlockingMove(board, playerSymbol);
    if (blockingMove > 0) {
        return blockingMove;
    }

    if (isCenterAvailable(board)) {
        return 5;
    }

    int cornerPos;
    if (isCornerAvailable(board, cornerPos)) {
        return cornerPos;
    }

    return getRandomEmptyCell(board);
}

int getBestMoveHard(char board[9], char compSymbol, char playerSymbol) {
    int randomChance = rand() % 100;

    if (randomChance < HARD_ERROR_PROBABILITY) {
        return getRandomEmptyCell(board);
    }

    int bestScore = -1000;
    int bestMove = -1;

    for (int i = 0; i < 9; i++) {
        if (board[i] == ' ') {
            board[i] = compSymbol;
            int score = minimax(board, 0, false, compSymbol, playerSymbol, MINIMAX_DEPTH_HARD);
            board[i] = ' ';

            if (score > bestScore) {
                bestScore = score;
                bestMove = i + 1;
            }
        }
    }

    if (bestMove == -1) {
        bestMove = getRandomEmptyCell(board);
    }

    return bestMove;
}

int minimax(char board[9], int depth, bool isMaximizing, char compSymbol, char playerSymbol, int maxDepth) {
    if (checkWin(compSymbol, board)) {
        return 10 - depth;
    }
    if (checkWin(playerSymbol, board)) {
        return depth - 10;
    }
    if (checkDraw(board) || depth >= maxDepth) {
        return 0;
    }

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < 9; i++) {
            if (board[i] == ' ') {
                board[i] = compSymbol;
                int score = minimax(board, depth + 1, false, compSymbol, playerSymbol, maxDepth);
                board[i] = ' ';
                if (score > bestScore) {
                    bestScore = score;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < 9; i++) {
            if (board[i] == ' ') {
                board[i] = playerSymbol;
                int score = minimax(board, depth + 1, true, compSymbol, playerSymbol, maxDepth);
                board[i] = ' ';
                if (score < bestScore) {
                    bestScore = score;
                }
            }
        }
        return bestScore;
    }
}

bool canWinNow(char board[9], char symbol) {
    return findWinningMove(board, symbol) > 0;
}

int findWinningMove(char board[9], char symbol) {
    for (int i = 0; i < 9; i++) {
        if (board[i] == ' ') {
            board[i] = symbol;
            if (checkWin(symbol, board)) {
                board[i] = ' ';
                return i + 1;
            }
            board[i] = ' ';
        }
    }
    return 0;
}

int findBlockingMove(char board[9], char symbol) {
    return findWinningMove(board, symbol);
}

bool isCenterAvailable(const char board[9]) {
    return board[4] == ' ';
}

bool isCornerAvailable(const char board[9], int& cornerPos) {
    int corners[] = {0, 2, 6, 8};
    int cornerValues[] = {1, 3, 7, 9};

    for (int i = 0; i < 4; i++) {
        if (board[corners[i]] == ' ') {
            cornerPos = cornerValues[i];
            return true;
        }
    }
    return false;
}

int getRandomEmptyCell(char board[9]) {
    int emptyPositions[9];
    int emptyCount = 0;

    for (int i = 0; i < 9; i++) {
        if (board[i] == ' ') {
            emptyPositions[emptyCount] = i + 1;
            emptyCount++;
        }
    }

    if (emptyCount == 0) {
        return 0;
    }

    int randomIndex = rand() % emptyCount;
    return emptyPositions[randomIndex];
}
