#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

/*
 * Sudoku Solver using Backtracking
 *
 * This program defines a Sudoku board as a 9x9 grid of integers. 0 represents
 * an empty cell. The solveSudoku() function uses recursion and backtracking
 * to fill the empty cells with numbers 1–9 while respecting the Sudoku rules:
 * each number must appear exactly once in every row, every column and every
 * 3×3 subgrid. File handling functions allow loading puzzles from text files
 * and saving solutions. The menu-driven interface demonstrates usage of
 * conditional statements, loops, arrays, pointers, structures and recursion.
 */

#define SIZE 9

/*
 * A structure to encapsulate a Sudoku board.  Using a struct instead of a
 * plain 2‑D array illustrates how to group related data and pass it by
 * pointer to functions.
 */
typedef struct {
    int grid[SIZE][SIZE];
} Sudoku;

/*
 * printBoard: Display the Sudoku board in a human‑friendly format.
 */
void printBoard(const Sudoku *board) {
    for (int i = 0; i < SIZE; i++) {
        if (i % 3 == 0 && i != 0) {
            printf("------+-------+------\n");
        }
        for (int j = 0; j < SIZE; j++) {
            if (j % 3 == 0 && j != 0) {
                printf("| ");
            }
            if (board->grid[i][j] == 0) {
                printf(". ");
            } else {
                printf("%d ", board->grid[i][j]);
            }
        }
        printf("\n");
    }
}

/*
 * isSafe: Check whether it is safe to place 'num' at board->grid[row][col].
 * Returns 1 if safe, 0 otherwise.  This function scans the row, column
 * and corresponding 3×3 subgrid to ensure no conflicts.
 */
int isSafe(const Sudoku *board, int row, int col, int num) {
    /* Check row */
    for (int x = 0; x < SIZE; x++) {
        if (board->grid[row][x] == num) {
            return 0;
        }
    }
    /* Check column */
    for (int x = 0; x < SIZE; x++) {
        if (board->grid[x][col] == num) {
            return 0;
        }
    }
    /* Check 3×3 subgrid */
    int startRow = row - (row % 3);
    int startCol = col - (col % 3);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board->grid[i + startRow][j + startCol] == num) {
                return 0;
            }
        }
    }
    return 1;
}

/*
 * solveSudokuRec: Recursive helper to solve the puzzle starting at
 * (row, col).  Uses backtracking; tries numbers 1–9 in each empty cell.
 * Returns 1 on success, 0 if no solution exists from this point.
 */
int solveSudokuRec(Sudoku *board, int row, int col) {
    /* If we reached the last cell, puzzle is solved */
    if (row == SIZE - 1 && col == SIZE) {
        return 1;
    }
    /* Move to next row if at end of column */
    if (col == SIZE) {
        row++;
        col = 0;
    }
    /* Skip filled cells */
    if (board->grid[row][col] != 0) {
        return solveSudokuRec(board, row, col + 1);
    }
    /* Try numbers 1–9 in current cell */
    for (int num = 1; num <= SIZE; num++) {
        if (isSafe(board, row, col, num)) {
            board->grid[row][col] = num;
            if (solveSudokuRec(board, row, col + 1)) {
                return 1;
            }
            /* Backtrack */
            board->grid[row][col] = 0;
        }
    }
    return 0; /* Trigger backtracking */
}

/*
 * solveSudoku: Wrapper around recursive solver.
 */
int solveSudoku(Sudoku *board) {
    return solveSudokuRec(board, 0, 0);
}

/*
 * clearBoard: Set all cells of the board to 0 (empty).  Helpful to reset the
 * puzzle when starting fresh or after loading.
 */
void clearBoard(Sudoku *board) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board->grid[i][j] = 0;
        }
    }
}

/*
 * loadFromFile: Read a Sudoku puzzle from a text file.  The file should
 * contain at least 81 integers (0–9) separated by whitespace.  Reading stops
 * after 81 numbers or end of file.  Returns 1 on success, 0 on error.
 */
int loadFromFile(Sudoku *board, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Error opening file");
        return 0;
    }
    clearBoard(board);
    int num;
    int count = 0;
    for (int i = 0; i < SIZE && !feof(fp); i++) {
        for (int j = 0; j < SIZE && !feof(fp); j++) {
            if (fscanf(fp, "%d", &num) == 1) {
                if (num < 0 || num > 9) {
                    printf("Invalid value %d at position (%d,%d). Must be 0‑9.\n", num, i+1, j+1);
                    fclose(fp);
                    return 0;
                }
                board->grid[i][j] = num;
                count++;
            }
        }
    }
    fclose(fp);
    if (count < SIZE * SIZE) {
        printf("Warning: File contained fewer than %d numbers. Remaining cells set to 0.\n", SIZE * SIZE);
    }
    return 1;
}

/*
 * saveToFile: Write the current state of the board to a text file.  Each
 * number is separated by a space; rows are separated by newlines.
 */
int saveToFile(const Sudoku *board, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        perror("Error opening file for writing");
        return 0;
    }
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            fprintf(fp, "%d", board->grid[i][j]);
            if (j < SIZE - 1) {
                fprintf(fp, " ");
            }
        }
        fprintf(fp, "\n");
    }
    fclose(fp);
    return 1;
}

/*
 * inputManually: Allow the user to input a puzzle from the console.  Prompts
 * for 9 lines of 9 digits each.  Non‑numeric characters are ignored.
 */
void inputManually(Sudoku *board) {
    clearBoard(board);
    printf("Enter the Sudoku puzzle row by row (use 0 for empty cells).\n");
    printf("Each row should contain 9 digits.\n");
    for (int i = 0; i < SIZE; i++) {
        char line[256];
        int j = 0;
        printf("Row %d: ", i + 1);
        fgets(line, sizeof(line), stdin);
        for (int k = 0; line[k] != '\0' && j < SIZE; k++) {
            if (isdigit((unsigned char)line[k])) {
                board->grid[i][j] = line[k] - '0';
                j++;
            }
        }
        if (j < SIZE) {
            printf("Not enough digits; missing cells set to 0.\n");
        }
    }
}

/*
 * main: Menu‑driven interface for Sudoku solver.  This demonstrates
 * control statements (switch), loops, file handling, pointer passing, and
 * recursion through solveSudoku().
 */
int main(void) {
    Sudoku puzzle;
    clearBoard(&puzzle);
    char choice[10];
    while (1) {
        printf("\nSudoku Solver Menu:\n");
        printf("1. Input puzzle manually\n");
        printf("2. Load puzzle from file\n");
        printf("3. Display current puzzle\n");
        printf("4. Solve puzzle\n");
        printf("5. Save current puzzle to file\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        if (!fgets(choice, sizeof(choice), stdin)) {
            break;
        }
        int option = atoi(choice);
        if (option == 1) {
            inputManually(&puzzle);
        } else if (option == 2) {
            char filename[256];
            printf("Enter filename: ");
            fgets(filename, sizeof(filename), stdin);
            filename[strcspn(filename, "\n")] = '\0';
            if (loadFromFile(&puzzle, filename)) {
                printf("Puzzle loaded successfully.\n");
            } else {
                printf("Failed to load puzzle.\n");
            }
        } else if (option == 3) {
            printf("Current puzzle:\n");
            printBoard(&puzzle);
        } else if (option == 4) {
            Sudoku temp = puzzle; /* copy puzzle to preserve original on failure */
            if (solveSudoku(&temp)) {
                printf("Solution:\n");
                printBoard(&temp);
                /* Ask if user wants to replace puzzle with solution */
                printf("Do you want to keep the solved puzzle as the current puzzle? (y/n): ");
                char ans[10];
                fgets(ans, sizeof(ans), stdin);
                if (ans[0] == 'y' || ans[0] == 'Y') {
                    puzzle = temp;
                }
            } else {
                printf("No solution exists for this puzzle.\n");
            }
        } else if (option == 5) {
            char filename[256];
            printf("Enter filename to save: ");
            fgets(filename, sizeof(filename), stdin);
            filename[strcspn(filename, "\n")] = '\0';
            if (saveToFile(&puzzle, filename)) {
                printf("Puzzle saved successfully.\n");
            } else {
                printf("Failed to save puzzle.\n");
            }
        } else if (option == 6) {
            printf("Exiting. Goodbye!\n");
            break;
        } else {
            printf("Invalid option. Please try again.\n");
        }
    }
    return 0;
}
