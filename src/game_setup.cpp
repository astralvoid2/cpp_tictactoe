#include "game_setup.h"
#include <iostream>
#include <cctype>
#include <limits>

char chooseSymbol() {
    char choice;
    while (true) {
        std::cout << "\nChoose your symbol (X or O): ";
        std::cin >> choice;
        choice = toupper(choice);
        if (choice == 'X' || choice == 'O') {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return choice;
        }
        std::cout << "Invalid choice. Please enter X or O.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

DifficultyLevel chooseDifficulty() {
    int choice;
    while (true) {
        std::cout << "\nSelect difficulty level:\n";
        std::cout << "1. Easy\n";
        std::cout << "2. Normal\n";
        std::cout << "3. Hard\n";
        std::cout << "Enter choice (1-3): ";
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number from 1 to 3.\n";
        } else if (choice >= 1 && choice <= 3) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return static_cast<DifficultyLevel>(choice - 1);
        } else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Please enter 1, 2, or 3.\n";
        }
    }
}

void initializeGame(char board[9]) {
    for (int i = 0; i < 9; i++) {
        board[i] = ' ';
    }
}
