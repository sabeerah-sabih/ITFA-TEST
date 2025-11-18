#include <stdio.h>      // Includes standard input/output library for printf and scanf
#include <stdlib.h>     // Includes functions like rand(), srand(), and general utilities
#include <time.h>       // Includes time() used for random seed and measuring time limits
#include <ctype.h>      // Includes character checking functions like isdigit() and tolower()

#define size 4          // Defines the size of the Sudoku grid as 4 (for 4x4)
#define MAX_MISTAKES 5  // Maximum number of mistakes allowed before losing
#define MOVE_TIME_LIMIT 60   // Maximum time (in seconds) allowed for each move (1 minute)

// Base valid 4×4 Sudoku pattern that will be randomized later.
// This matrix is always a correct solved Sudoku.
// used2D arrays because we are dealing with matrices
int base[size][size] = {
    {1,2,3,4},   // Row 0
    {3,4,1,2},   // Row 1
    {2,1,4,3},   // Row 2
    {4,3,2,1}    // Row 3
};

// Function to print the Sudoku board with borders
void printBoard(int b[size][size]) {       // Takes a 4x4 board as input
    printf("\n+-----+-----+\n");            // Top border line

    for(int i = 0; i < size; i++) {         // Loop through each row

        printf("| ");                       // Left border of the row

        for(int j = 0; j < size; j++) {     // Loop through each column

            if(b[i][j] == 0)                // If cell is empty
                printf("_ ");               // Print underscore
            else
                printf("%d ", b[i][j]);     // Print the number in that cell

            if(j == 1) printf("| ");        // Center divider after column 1
        }

        printf("|\n");                      // End the row with a border

        if(i == 1) printf("+-----+-----+\n"); // Middle horizontal divider after row 1
    }

    printf("+-----+-----+\n");               // Bottom border
}

// Randomizes a correct Sudoku using swaps
void randomize(int b[size][size]) {          // Takes board b as output

    // First copy the base Sudoku solution into b
    for(int i = 0; i < size; i++)            // Loop rows
        for(int j = 0; j < size; j++)        // Loop columns
            b[i][j] = base[i][j];            // Copy each cell

    // Randomly swap numbers (swap value A with C)
    for(int k = 0; k < 5; k++) {             // Do 5 random swaps for variety

        int a = rand() % 4 + 1;              // Pick a number between 1 and 4
        int c = rand() % 4 + 1;              // Pick another number between 1 and 4

        for(int i = 0; i < 4; i++)           // Loop rows
            for(int j = 0; j < 4; j++) {     // Loop columns

                if(b[i][j] == a)             // If cell equals number a
                    b[i][j] = c;             // Replace with c

                else if(b[i][j] == c)        // If cell equals c
                    b[i][j] = a;             // Replace with a
            }
    }

    // Randomly swap rows 0 and 1
    if(rand() % 2) {                         // 50% chance
        for(int j = 0; j < 4; j++) {         // Loop columns
            int t = b[0][j];                 // Temporary variable
            b[0][j] = b[1][j];               // Swap row 0 and row 1
            b[1][j] = t;
        }
    }

    // Randomly swap rows 2 and 3
    if(rand() % 2) {                         // 50% chance
        for(int j = 0; j < 4; j++) {
            int t = b[2][j];
            b[2][j] = b[3][j];
            b[3][j] = t;
        }
    }

    // Randomly swap columns 0 and 1
    if(rand() % 2) {                         // 50% chance
        for(int i = 0; i < 4; i++) {
            int t = b[i][0];
            b[i][0] = b[i][1];
            b[i][1] = t;
        }
    }

    // Randomly swap columns 2 and 3
    if(rand() % 2) {                         // 50% chance
        for(int i = 0; i < 4; i++) {
            int t = b[i][2];
            b[i][2] = b[i][3];
            b[i][3] = t;
        }
    }
}

// Removes numbers from board based on difficulty
void removeCells(int board[size][size], int fixed[size][size], int filled) {

    int total = size * size;                 // Total cells = 16
    int toRemove = total - filled;           // Number of cells to remove

    while(toRemove > 0) {                    // Keep removing until done

        int r = rand() % 4;                  // Random row
        int c = rand() % 4;                  // Random column

        if(board[r][c] != 0) {               // If cell is not already empty

            board[r][c] = 0;                 // Set it to empty
            fixed[r][c] = 0;                 // Mark as user-editable
            toRemove--;                      // Decrease remaining removals
        }
    }
}

// Checks if the board contains any empty cells
int isFull(int b[size][size]) {

    for(int i = 0; i < 4; i++)               // Loop rows
        for(int j = 0; j < 4; j++)           // Loop columns
            if(b[i][j] == 0)                 // If empty found
                return 0;                    // Board is not full

    return 1;                                // Board is fully filled
}

// -------------------------- MAIN PROGRAM --------------------------//
int main() {

 srand(time(NULL));                          // Seed random generator using current time

    int board[size][size];                   // Puzzle board (with blanks)
    int sol[size][size];                     // Full solution
    int fixed[size][size];                   // Marks fixed cells (1 = fixed)
    int diff;                                // Difficulty selection
    int filled;                              // Number of pre-filled clues
    int mistakes = 0;                        // Mistake counter

    // Display title and difficulty menu
    printf("===== SIMPLE 4x4 SUDOKU =====\n");  
    printf("1. Easy \n");
    printf("2. Medium \n");
    printf("3. Hard \n");
    printf("Choose your difficulty level: ");
    scanf("%d", &diff);                // User chooses difficulty

    // Convert difficulty to number of filled cells
    if(diff == 1) filled = 8;
    else if(diff == 2) filled = 6;
    else filled = 4;                         // Default = hard

    randomize(sol);                          // Generate randomized solution board

    // Copy solution into board and mark all cells as fixed
    for(int i = 0; i < 4; i++)
        for(int j = 0; j < 4; j++) {
            board[i][j] = sol[i][j];         // Copy value
            fixed[i][j] = 1;                 // Mark as fixed initially
        }

    removeCells(board, fixed, filled);       // Remove cells to create puzzle, board is the one we have to solve

    printf("\nPuzzle:\n");                   // Print header
    printBoard(board);                       // Print puzzle board, grid

    // ---------------------- GAME LOOP ----------------------
    while(!isFull(board)) {                  // Continue until puzzle solved

        time_t startTime = time(NULL);       // Start move timer

        printf("\nEnter move: row col num (or q): ");

        char first;                          // First input character
        scanf(" %c", &first);                // Read first character

        if(difftime(time(NULL), startTime) > MOVE_TIME_LIMIT) {   // Check time limit
            printf("\nTime limit exceeded! You lose!\n");
            return 0;                        // End program
        }

        if(tolower(first) == 'q') {          // User quits
            printf("\nYou quit. Solution:\n");
            printBoard(sol);                 // Show solution
            return 0;                        // End game
        }

        if(!isdigit(first)) {                // If input is not a digit
            printf("Invalid input.\n");
            continue;                        // Ask again
        }

        int row = first - '0';               // Convert character to integer
        int col, num;                        // Declare variables for next inputs
        scanf("%d %d", &col, &num);          // Read column and number

        row--; col--;                        // Convert to 0-based indexing

        if(row < 0 || row >= 4 || col < 0 || col >= 4 || num < 1 || num > 4) {
            printf("Invalid coordinates.\n");
            continue;                        // Try again
        }

        if(fixed[row][col]) {                // Prevent editing fixed cells
            printf("That is a fixed cell!\n");
            continue;
        }

        if(sol[row][col] != num) {           // Check if number is wrong

            mistakes++;                       // Increase mistake counter
            printf("Wrong! Mistakes: %d/%d\n", mistakes, MAX_MISTAKES);

            if(mistakes >= MAX_MISTAKES) {    // If limit reached
                printf("\nToo many mistakes. You lose.\nSolution:\n");
                printBoard(sol);              // Show solution
                return 0;                     // End game
            }
        }

        board[row][col] = num;               // Place valid number
        printBoard(board);                   // Show updated board
    }

    printf("\nYou solved it! Congratulations!\n");  
    return 0;                               
}
