#include "tictactoe.h"

//Game board setup
char** initi_b(int b_s) {
    char** game_b = (char**)malloc(b_s * sizeof(char*));
    if (game_b == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    
    int i, j;  // declaring loop vars up here, old school style
    for (i = 0; i < b_s; i++) {
        game_b[i] = (char*)malloc(b_s * sizeof(char));
        if (game_b[i] == NULL) {
            printf("Memory allocation failed!\n");
            exit(1);
        }
        // Fill each spot with empty space
        for (j = 0; j < b_s; j++) {
            game_b[i][j] = ' ';
        }
    }
    return game_b;
}

// Show the current board state
void display_b(char** b, int b_s) {
    printf("\n");
    
    // Column headers
    printf("  ");
    int col;
    for (col = 0; col < b_s; col++) {
        printf("%d ", col);
    }
    printf("\n");
    
    // Print each row with row number
    int row;
    for (row = 0; row < b_s; row++) {
        printf("%d ", row);  
        for (col = 0; col < b_s; col++) {
            printf("%c ", b[row][col]);
        }
        printf("\n");
    }
    printf("\n");
}

// Validate if the move is legal
bool is_valid_move(char** b, int s, int r, int c) {
    // Check bounds first, then check if spot is empty
    if (r >= 0 && r < s && c >= 0 && c < s) {
        if (b[r][c] == ' ') {
            return true;
        }
    }
    return false;
}

// Put the player's symbol on the board
void place_move(char** b, int row, int col, char player_symbol) {
    b[row][col] = player_symbol;  // Simple assignment
}

// Check if someone won the game 
bool check_win(char** b, int s, char symbol) {
    int i, j;
    bool has_won;
    
    // Check all rows
    for (i = 0; i < s; i++) {
        has_won = true;
        for (j = 0; j < s; j++) {
            if (b[i][j] != symbol) {
                has_won = false;
                break;
            }
        }
        if (has_won == true) return true;
    }
    
    // Check all columns  
    for (j = 0; j < s; j++) {
        has_won = true;
        for (i = 0; i < s; i++) {
            if (b[i][j] != symbol) {
                has_won = false;
                break;
            }
        }
        if (has_won) return true;
    }
    
    // Main diagonal check (top-left to bottom-right)
    has_won = true;
    for (i = 0; i < s; i++) {
        if (b[i][i] != symbol) {
            has_won = false;
            break;
        }
    }
    if (has_won) return true;
    
    // Anti-diagonal check (top-right to bottom-left)
    has_won = true;
    for (i = 0; i < s; i++) {
        if (b[i][size - 1 - i] != symbol) {
            has_won = false;
            break;
        }
    }
    
    return has_won;
}

// See if the game is a draw (board full, no winner)
bool check_draw(char** b, int s) {
    int i, j;
    for (i = 0; i < s; i++) {
        for (j = 0; j < s; j++) {
            if (b[i][j] == ' ') {  // Found an empty spot
                return false;
            }
        }
    }
    return true;  // No empty spots found
}

// Get move from human player with input validation
void get_user_move(char** b, int s, char symbol, int* row, int* col) {
    bool valid_input = false;
    
    while (!valid_input) {  // Keep asking until we get a good move
        printf("Player %c, enter row and col (0-%d): ", symbol, s-1);
        scanf("%d %d", row, col);
        
        if (is_valid_move(b, s, *row, *col)) {
            valid_input = true;
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}

// Computer makes a random move 
void get_computer_move(char** b, int s, char symbol, int* row, int* col) {
    // Keep trying random positions until we find an empty one
    bool found_move = false;
    while (!found_move) {
        *row = rand() % s;
        *col = rand() % s;
        if (is_valid_move(b, s, *row, *col)) {
            found_move = true;
        }
    }
    printf("Computer (%c) moves to row %d, col %d\n", symbol, *row, *col);
}

// Write current board to log file for debugging
void log_board_state(char** b, int s, FILE* log_file) {
    if (log_file != NULL) {  // Safety check
        fprintf(log_file, "Current board state:\n");
        int i, j;
        for (i = 0; i < size; i++) {
            for (j = 0; j < s; j++) {
                fprintf(log_file, "%c ", b[i][j]);
            }
            fprintf(log_file, "\n");
        }
        fprintf(log_file, "\n");
    }
}

// Clean up memory when done
void free_b(char** b, int s) {
    int i;
    // Free each row first
    for (i = 0; i < s; i++) {
        free(b[i]);
    }
    // Then free the main pointer array
    free(b);
}
