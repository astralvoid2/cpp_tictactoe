#ifndef DISPLAY_H
#define DISPLAY_H

#include <iostream>

void displayWelcome();
void displayInstructions();
void displayBoard(const char board[9]);
void displayScore(int playerScore, int compScore);
void displaySkillSelection();
void displayResult(char result, char playerSymbol, char compSymbol);

#endif
