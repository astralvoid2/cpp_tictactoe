#ifndef GAME_STATE_H
#define GAME_STATE_H

void resetBoard(char board[9]);
bool isValidMove(int pos, const char board[9]);
void makeMove(int pos, char symbol, char board[9]);
bool checkWin(char symbol, const char board[9]);
bool checkDraw(const char board[9]);
bool isGameOver(const char board[9]);
int countEmptyCells(const char board[9]);
bool isBoardFull(const char board[9]);

#endif
