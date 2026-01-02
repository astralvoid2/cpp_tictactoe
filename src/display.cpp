#include "display.h"
#include <iostream>

void displayWelcome() {
    std::cout << "\n========================================\n";
    std::cout << "         WELCOME TO TIC TAC TOE!       \n";
    std::cout << "========================================\n\n";
}

void displayInstructions() {
    std::cout << "HOW TO PLAY:\n";
    std::cout << "Enter a number (1-9) to place your symbol in the corresponding cell.\n";
    std::cout << "Enter 'm' at any time to view the position map.\n\n";
    std::cout << "Enter 'q' at any time to quit the game.\n\n";
    std::cout << "Position Map:\n";
    std::cout << "  1 | 2 | 3\n";
    std::cout << " ---+---+---\n";
    std::cout << "  4 | 5 | 6\n";
    std::cout << " ---+---+---\n";
    std::cout << "  7 | 8 | 9\n\n";
}

void displayBoard(const char board[9]) {
    std::cout << "\n";
    std::cout << "╔═══╦═══╦═══╗\n";
    std::cout << "║ " << board[0] << " ║ " << board[1] << " ║ " << board[2] << " ║\n";
    std::cout << "╠═══╬═══╬═══╣\n";
    std::cout << "║ " << board[3] << " ║ " << board[4] << " ║ " << board[5] << " ║\n";
    std::cout << "╠═══╬═══╬═══╣\n";
    std::cout << "║ " << board[6] << " ║ " << board[7] << " ║ " << board[8] << " ║\n";
    std::cout << "╚═══╩═══╩═══╝\n";
}

void displayScore(int playerScore, int compScore) {
    std::cout << "Score - Player: " << playerScore << " | Computer: " << compScore << "\n\n";
}

void displaySkillSelection() {
    std::cout << "\nSelect difficulty level:\n";
    std::cout << "1. Easy\n";
    std::cout << "2. Normal\n";
    std::cout << "3. Hard\n";
    std::cout << "Enter choice (1-3): ";
}

void displayResult(char result, char playerSymbol, char compSymbol) {
    if (result == playerSymbol) {
        std::cout << "\n========================================\n";
        std::cout << "     CONGRATULATIONS! YOU WIN!        \n";
        std::cout << "========================================\n\n";
    } else if (result == compSymbol) {
        std::cout << "\n========================================\n";
        std::cout << "       COMPUTER WINS! TRY AGAIN!       \n";
        std::cout << "========================================\n\n";
    } else {
        std::cout << "\n========================================\n";
        std::cout << "           IT'S A DRAW!                 \n";
        std::cout << "========================================\n\n";
    }
}
