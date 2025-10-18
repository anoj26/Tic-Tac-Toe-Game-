#include "tictactoe.h"

int main() {
    // Seed the random generator so the computer doesn't play the same every time
    srand(time(NULL));

    int N;
    printf("Enter board size (between 3 and 10): ");
    scanf("%d", &N);

    if (N < 3 || N > 10) {
        printf("Oops, invalid board size. Exiting...\n");
        return 1;
    }

    // Game mode selection
    int gameMode;
    printf("\nChoose a mode:\n");
    printf("1 - Two Players (User vs User)\n");
    printf("2 - User vs Computer\n");
    printf("3 - Three Players\n");
    printf("Your choice: ");
    scanf("%d", &gameMode);

    int totalPlayers = (gameMode == 3) ? 3 : 2;
    char playerMarks[3] = {'X', 'O', 'Z'};
    bool isHuman[3] = {true, true, true};   // default assumption: all humans

    // If mode 2, second player is computer
    if (gameMode == 2) {
        isHuman[1] = false;
    }

    // If mode 3, let the user decide who's human/computer
    if (gameMode == 3) {
        for (int i = 0; i < 3; i++) {
            printf("Is Player %c a Human? (1 = Yes, 0 = No): ", playerMarks[i]);
            int answer;
            scanf("%d", &answer);
            isHuman[i] = (answer == 1);
        }
        // Safety check: make sure there’s at least one human
        if (!isHuman[0] && !isHuman[1] && !isHuman[2]) {
            printf("Hmm... all computers? That’s boring. Forcing Player X to be human.\n");
            isHuman[0] = true;
        }
    }

    // Setup board
    char **b = initi_b(N);

    // Log moves into a file (overwrite old logs)
    FILE *logFile = fopen("game.log", "w");
    if (logFile == NULL) {
        printf("Couldn't open log file!\n");
        free_b(b, N);
        return 1;
    }

    int turn = 0;
    bool finished = false;

    while (!finished) {
        display_b(b, N);

        char currentSymbol = playerMarks[turn % totalPlayers];
        int row = -1, col = -1;  // init just in case

        if (isHuman[turn % totalPlayers]) {
            get_user_move(b, N, currentSymbol, &row, &col);
        } else {
            // Let the machine pick its move
            get_computer_move(b, N, currentSymbol, &row, &col);
        }

        place_move(b, row, col, currentSymbol);

        // Log the new state to file
        log_b_state(b, N, logFile);

        // Check if somebody has won
        if (check_win(b, N, currentSymbol)) {
            display_b(b, N);
            printf("Player %c takes the win!\n", currentSymbol);
            finished = true;
        }
        // Otherwise maybe it's a draw
        else if (check_draw(b, N)) {
            display_board(b, N);
            printf("Game ends in a draw.\n");
            finished = true;
        }

        turn++;
    }

    fclose(logFile);
    free_b(b, N);

    return 0;
}
