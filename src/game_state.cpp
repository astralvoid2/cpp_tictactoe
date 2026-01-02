#include "game_state.h"
#include <iostream>

void resetBoard(char board[9]) {
    for (int i = 0; i < 9; i++) {
        board[i] = ' ';
    }
}

bool isValidMove(int pos, const char board[9]) {
    if (pos < 1 || pos > 9) {
        return false;
    }
    if (board[pos - 1] != ' ') {
        return false;
    }
    return true;
}

void makeMove(int pos, char symbol, char board[9]) {
    board[pos - 1] = symbol;
}

bool checkWin(char symbol, const char board[9]) {
    int winCombos[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
        {0, 4, 8}, {2, 4, 6}
    };

    for (int i = 0; i < 8; i++) {
        if (board[winCombos[i][0]] == symbol &&
            board[winCombos[i][1]] == symbol &&
            board[winCombos[i][2]] == symbol) {
            return true;
        }
    }
    return false;
}

bool checkDraw(const char board[9]) {
    for (int i = 0; i < 9; i++) {
        if (board[i] == ' ') {
            return false;
        }
    }
    return true;
}

bool isGameOver(const char board[9]) {
    char symbols[] = {'X', 'O'};
    for (int i = 0; i < 2; i++) {
        if (checkWin(symbols[i], board)) {
            return true;
        }
    }
    return checkDraw(board);
}

int countEmptyCells(const char board[9]) {
    int count = 0;
    for (int i = 0; i < 9; i++) {
        if (board[i] == ' ') {
            count++;
        }
    }
    return count;
}

bool isBoardFull(const char board[9]) {
    return countEmptyCells(board) == 0;
}
