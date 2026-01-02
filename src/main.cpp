#include "display.h"
#include "game_setup.h"
#include "game_state.h"
#include "computer_ai.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <limits>
#include <cctype>

int getPlayerMove(char board[9], char playerSymbol);
void playGame(char playerSymbol, char compSymbol, int& playerScore, int& compScore, DifficultyLevel difficulty);
bool playAgain();

int main() {
    srand(time(0));

    displayWelcome();

    char playerSymbol = chooseSymbol();
    char compSymbol = (playerSymbol == 'X') ? 'O' : 'X';

    DifficultyLevel difficulty = chooseDifficulty();

    std::cout << "\nYou will play as " << playerSymbol << ". Computer will play as " << compSymbol << ".\n\n";

    displayInstructions();

    int playerScore = 0;
    int compScore = 0;

    do {
        playGame(playerSymbol, compSymbol, playerScore, compScore, difficulty);
        displayScore(playerScore, compScore);
    } while (playAgain());

    std::cout << "\n========================================\n";
    std::cout << "        FINAL SCORE                    \n";
    std::cout << "========================================\n";
    std::cout << "Player: " << playerScore << " | Computer: " << compScore << "\n";
    std::cout << "\nThanks for playing! Goodbye!\n\n";

    return 0;
}

int getPlayerMove(char board[9], char playerSymbol) {
    int playerMove;
    char input[10];

    while (true) {
        std::cout << "Your turn (" << playerSymbol << "). Enter position (1-9), 'm' for map or 'q' to quit: ";
        std::cin.getline(input, 10);

        if (input[0] == 'm' || input[0] == 'M') {
            displayInstructions();
            continue;
        }

        if (input[0] == 'q' || input[0] == 'Q') {
            std::cout << "Quitting game...\n";
            exit(0);
        }        

        try {
            playerMove = std::stoi(input);
        } catch (...) {
            std::cout << "Invalid input. Please enter a number from 1 to 9.\n";
            continue;
        }

        if (isValidMove(playerMove, board)) {
            return playerMove;
        } else {
            std::cout << "Invalid move. That position is already taken or out of range.\n";
        }
    }
}

void playGame(char playerSymbol, char compSymbol, int& playerScore, int& compScore, DifficultyLevel difficulty) {
    char board[9];
    resetBoard(board);

    while (true) {
        displayBoard(board);
        displayScore(playerScore, compScore);

        int playerMove = getPlayerMove(board, playerSymbol);
        makeMove(playerMove, playerSymbol, board);

        if (checkWin(playerSymbol, board)) {
            displayBoard(board);
            playerScore++;
            displayResult(playerSymbol, playerSymbol, compSymbol);
            return;
        }

        if (checkDraw(board)) {
            displayBoard(board);
            displayResult('D', playerSymbol, compSymbol);
            return;
        }

        std::cout << "Computer is thinking...\n";
        computerMove(board, compSymbol, playerSymbol, difficulty);

        if (checkWin(compSymbol, board)) {
            displayBoard(board);
            compScore++;
            displayResult(compSymbol, playerSymbol, compSymbol);
            return;
        }

        if (checkDraw(board)) {
            displayBoard(board);
            displayResult('D', playerSymbol, compSymbol);
            return;
        }
    }
}

bool playAgain() {
    char choice;
    while (true) {
        std::cout << "Play again? (y/n): ";
        std::cin >> choice;
        choice = tolower(choice);
        if (choice == 'y' || choice == 'n') {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return choice == 'y';
        }
        std::cout << "Invalid choice. Please enter y or n.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
