#ifndef COMPUTER_AI_H
#define COMPUTER_AI_H

#include "game_setup.h"

const int EASY_SMART_MOVE_PROBABILITY = 25;
const int HARD_ERROR_PROBABILITY = 10;
const int MINIMAX_DEPTH_HARD = 2;
const int MINIMAX_DEPTH_NORMAL = 1;

void computerMove(char board[9], char compSymbol, char playerSymbol, DifficultyLevel difficulty);
int getBestMoveEasy(char board[9], char compSymbol, char playerSymbol);
int getBestMoveNormal(char board[9], char compSymbol, char playerSymbol);
int getBestMoveHard(char board[9], char compSymbol, char playerSymbol);
int minimax(char board[9], int depth, bool isMaximizing, char compSymbol, char playerSymbol, int maxDepth);
bool canWinNow(char board[9], char symbol);
int findWinningMove(char board[9], char symbol);
int findBlockingMove(char board[9], char symbol);
bool isCenterAvailable(const char board[9]);
bool isCornerAvailable(const char board[9], int& cornerPos);
int getRandomEmptyCell(char board[9]);

#endif
