#include <stdio.h>
#define rows 6
#define cols 9

// ANSI escape codes for colors
#define RESET "\033[0m"
#define RED "\033[31m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define CLEAR_SCREEN "\033[2J\033[H" // Clear the screen and reset cursor

void printboard(int board[rows][cols]) {
    printf(CLEAR_SCREEN);
    printf(BLUE "Connect 4 Game Board\n\n" RESET);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (board[i][j] == 1) {
                printf(RED " O " RESET); // Player 1
            }
            else if (board[i][j] == 2) {
                printf(YELLOW " O " RESET); // Player 2
            }
            else {
                printf(" . "); // Empty cell
            }
        }
        printf("\n");
    }
    printf("\n");
    for (int j = 1; j <= cols; j++) {
        printf(" %d ", j);
    }
    printf("\n");
}

int dropDisc(int board[rows][cols], int col, int player) {
    for (int i = rows - 1; i >= 0; i--) {
        if (board[i][col] == 0) {
            board[i][col] = player;
            return 1; // Disc placed successfully
        }
    }
    return 0; // Column is full
}

int checkHorizontalWin(int board[rows][cols]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j <= cols - 4; j++) {
            if (board[i][j] != 0 &&
                board[i][j] == board[i][j + 1] &&
                board[i][j] == board[i][j + 2] &&
                board[i][j] == board[i][j + 3]) {
                return 1; // Horizontal win found
            }
        }
    }
    return 0; // No horizontal win
}

int checkVerticalWin(int board[rows][cols]) {
    for (int j = 0; j < cols; j++) {
        for (int i = 0; i <= rows - 4; i++) {
            if (board[i][j] != 0 &&
                board[i][j] == board[i + 1][j] &&
                board[i][j] == board[i + 2][j] &&
                board[i][j] == board[i + 3][j]) {
                return 1; // Vertical win found
            }
        }
    }
    return 0; // No vertical win
}

int checkPositiveDiagonalWin(int board[rows][cols]) {
    for (int i = 0; i <= rows - 4; i++) {
        for (int j = 0; j <= cols - 4; j++) {
            if (board[i][j] != 0 &&
                board[i][j] == board[i + 1][j + 1] &&
                board[i][j] == board[i + 2][j + 2] &&
                board[i][j] == board[i + 3][j + 3]) {
                return 1; // Positive diagonal win
            }
        }
    }
    return 0;
}

int checkNegativeDiagonalWin(int board[rows][cols]) {
    for (int i = 3; i < rows; i++) {
        for (int j = 0; j <= cols - 4; j++) {
            if (board[i][j] != 0 &&
                board[i][j] == board[i - 1][j + 1] &&
                board[i][j] == board[i - 2][j + 2] &&
                board[i][j] == board[i - 3][j + 3]) {
                return 1; // Negative diagonal win
            }
        }
    }
    return 0;
}

int checkWin(int board[rows][cols]) {
    return checkHorizontalWin(board) || checkVerticalWin(board) ||
        checkPositiveDiagonalWin(board) || checkNegativeDiagonalWin(board);
}

int isBoardFull(int board[rows][cols]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (board[i][j] == 0) {
                return 0; // Found an empty cell
            }
        }
    }
    return 1; // Board is full
}

int main() {
    int board[rows][cols];
    int currentPlayer = 1;
    int column, validMove;

    // Initialize the board with zeros
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            board[i][j] = 0;
        }
    }

    while (1) {
        printboard(board);

        // Ask the player for a column
        printf("\nPlayer %d (%sO%s), choose a column (1-%d): ", currentPlayer,
            currentPlayer == 1 ? RED : YELLOW, RESET, cols);

        // Validate input
        if (scanf_s("%d", &column) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n'); // Clear input buffer

            continue;
        }

        // Validate column range
        if (column < 1 || column > cols) {
            printf("Invalid column. Try again.\n");
            continue;
        }

        // Drop the disc
        validMove = dropDisc(board, column - 1, currentPlayer);

        if (!validMove) {
            printf("Column full. Try a different column.\n");
            continue;
        }

        // Check for a win
        if (checkWin(board)) {
            printboard(board);
            printf("\n%sPlayer %d wins!%s\n", currentPlayer == 1 ? RED : YELLOW, currentPlayer, RESET);
            break;
        }

        // Check for a draw
        if (isBoardFull(board)) {
            printboard(board);
            printf("\nThe game is a draw!\n");
            break;
        }

        // Switch players
        currentPlayer = (currentPlayer == 1) ? 2 : 1;
    }

    return 0;
}