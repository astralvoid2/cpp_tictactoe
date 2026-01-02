#include <iostream>
#include <cstdlib>
#include <ctime>
#include <limits>

const int BOARD_SIZE = 9;

char chooseSymbol() {
    char choice;
    while (true) {
        std::cout << "Choose your symbol (X or O): ";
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

void resetBoard(char board[9]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = ' ';
    }
}

void displayBoard(const char board[9]) {
    std::cout << "\n";
    std::cout << "╔═══╦═══╦═══╗\n";
    std::cout << "║ " << board[0] << " ║ " << board[1] << " ║ " << board[2] << " ║\n";
    std::cout << "╠═══╬═══╬═══╣\n";
    std::cout << "║ " << board[3] << " ║ " << board[4] << " ║ " << board[5] << " ║\n";
    std::cout << "╠═══╬═══╬═══╣\n";
    std::cout << "║ " << board[6] << " ║ " << board[7] << " ║ " << board[8] << " ║\n";
    std::cout << "╚═══╩═══╩═══╝\n\n";
}

void displayScore(int playerScore, int compScore) {
    std::cout << "Score - Player: " << playerScore << " | Computer: " << compScore << "\n";
}

void displayInstructions() {
    std::cout << "\nWelcome to Tic Tac Toe!\n";
    std::cout << "Enter a number (1-9) to place your symbol in the corresponding cell.\n";
    std::cout << "The cells are numbered from left to right, top to bottom:\n";
    std::cout << "  1 | 2 | 3\n";
    std::cout << " ---+---+---\n";
    std::cout << "  4 | 5 | 6\n";
    std::cout << " ---+---+---\n";
    std::cout << "  7 | 8 | 9\n\n";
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
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i] == ' ') {
            return false;
        }
    }
    return true;
}

void computerMove(char board[9], char compSymbol) {
    int emptyPositions[9];
    int emptyCount = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i] == ' ') {
            emptyPositions[emptyCount] = i;
            emptyCount++;
        }
    }

    int randomIndex = rand() % emptyCount;
    board[emptyPositions[randomIndex]] = compSymbol;
}

void playGame(char playerSymbol, char compSymbol, int& playerScore, int& compScore) {
    char board[BOARD_SIZE];
    resetBoard(board);

    while (true) {
        displayBoard(board);
        displayScore(playerScore, compScore);

        int playerMove;
        while (true) {
            std::cout << "Your turn (" << playerSymbol << "). Enter position (1-9): ";
            std::cin >> playerMove;

            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid input. Please enter a number from 1 to 9.\n";
            } else if (isValidMove(playerMove, board)) {
                break;
            } else {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid move. That position is already taken or out of range.\n";
            }
        }

        makeMove(playerMove, playerSymbol, board);

        if (checkWin(playerSymbol, board)) {
            displayBoard(board);
            playerScore++;
            std::cout << "Congratulations! You win!\n";
            return;
        }

        if (checkDraw(board)) {
            displayBoard(board);
            std::cout << "It's a draw!\n";
            return;
        }

        std::cout << "Computer is thinking...\n";
        computerMove(board, compSymbol);

        if (checkWin(compSymbol, board)) {
            displayBoard(board);
            compScore++;
            std::cout << "Computer wins!\n";
            return;
        }

        if (checkDraw(board)) {
            displayBoard(board);
            std::cout << "It's a draw!\n";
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

int main() {
    srand(time(0));

    displayInstructions();

    char playerSymbol = chooseSymbol();
    char compSymbol = (playerSymbol == 'X') ? 'O' : 'X';

    std::cout << "\nYou will play as " << playerSymbol << ". Computer will play as " << compSymbol << ".\n";

    int playerScore = 0;
    int compScore = 0;

    do {
        playGame(playerSymbol, compSymbol, playerScore, compScore);
        displayScore(playerScore, compScore);
    } while (playAgain());

    std::cout << "\nFinal Score - Player: " << playerScore << " | Computer: " << compScore << "\n";
    std::cout << "Thanks for playing! Goodbye!\n";

    return 0;
}
