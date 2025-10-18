#ifndef TICTACTOE_H
#define TICTACTOE_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Game board functions
char** initialize_board(int board_size);
void display_board(char** board, int board_size);
void free_board(char** board, int board_size);

// Move validation and placement
bool is_valid_move(char** board, int size, int row, int col);
void place_move(char** board, int row, int col, char player_symbol);

// Game state checking
bool check_win(char** board, int size, char symbol);
bool check_draw(char** board, int size);

// Player input functions
void get_user_move(char** board, int size, char symbol, int* row, int* col);
void get_computer_move(char** board, int size, char symbol, int* row, int* col);

// Utility functions
void log_board_state(char** board, int size, FILE* log_file);

#endif // TICTACTOE_H


