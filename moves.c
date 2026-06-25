#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "map.h"
#include "Functions.h"
#define SIZE 7


void firstMove(char board[SIZE][SIZE] , char color) {
    char input[10];
    char colLetter;
    int row, col;

    while (1) {
        printBoard(board);

        if (color == 'B')
            printf("\nBlack Player, choose a black piece to remove (e.g., A5): ");
        else
            printf("\nWhite Player, choose a white piece to remove (e.g., A5): ");

        if (!fgets(input, sizeof(input), stdin))
            continue;

        input[strcspn(input, "\n")] = '\0';

        if (sscanf(input, " %c%d", &colLetter, &row) != 2) {
            printf("Invalid format.\n");
            continue;
        }

        colLetter = toupper(colLetter);
        col = colLetter - 'A';
        row -= 1;

        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
            printf("Out of bounds.\n");
            continue;
        }

        if (board[col][row] != color) {
            printf("You must remove a %c piece.\n", color);
            continue;
        }

        board[col][row] = ' ';
        break;
    }
}
static int canJumpFrom(char board[SIZE][SIZE], int r, int c, char player) {
    char opp = (player == 'B') ? 'W' : 'B';

    return
        (r-2 >= 0 && board[r-1][c] == opp && board[r-2][c] == ' ') ||
        (r+2 < SIZE && board[r+1][c] == opp && board[r+2][c] == ' ') ||
        (c-2 >= 0 && board[r][c-1] == opp && board[r][c-2] == ' ') ||
        (c+2 < SIZE && board[r][c+1] == opp && board[r][c+2] == ' ');
}

int playTurn(char board[SIZE][SIZE], char player) {
    char input[10];
    char colLetter, dir;
    Move list[200];
    int count;
    int row, col;

    // Check if the player has any legal moves
    if (!hasAnyMove(board, player, list, &count))
        return 0; // no moves possible, player loses
    int validMove = 0;
    while (!validMove) {
        printBoard(board);
        printf("\nPlayer %c turn (jump).\n", player);
        printf("Format: A3 U/D/L/R : ");

        if (!fgets(input, sizeof(input), stdin))
            continue; // try again if input failed

        // Parse input
        if (sscanf(input, " %c%d %c", &colLetter, &row, &dir) != 3) {
            printf("Invalid format. Example: A3 U\n");
            continue; // re-prompt instead of returning
        }

        colLetter = toupper(colLetter);
        col = colLetter - 'A';
        row = row - 1; // convert 1-based input to 0-based index
        dir = toupper(dir); // uppercase

        // Direction vectors (dr = row change, dc = column change)
        int dr = 0, dc = 0;
        if (dir == 'U') dc = -2;
        else if (dir == 'D') dc = 2;
        else if (dir == 'L') dr = -2;
        else if (dir == 'R') dr = 2;
        else {
            printf("Invalid direction.\n");
            continue;
        }

        int nr = row + dr; // new row after jump
        int nc = col + dc; // new column after jump
        int mr = row + dr/2; // middle row of jumped piece
        int mc = col + dc/2; // middle column of jumped piece

        // Check bounds
        if (nr < 0 || nr >= SIZE || nc < 0 || nc >= SIZE) {
            printf("Out of bounds.\n");
            continue;
        }

        char opp = (player == 'B') ? 'W' : 'B';

        // Check legality
        if (board[col][row] != player) {
            printf("Selected piece is not yours.\n");
            continue;
        }
        if (board[mc][mr] != opp) {
            printf("No opponent to jump over.\n");
            continue;
        }
        if (board[nc][nr] != ' ') {
            printf("Landing square is not empty.\n");
            continue;
        }

        // Execute jump
        board[col][row] = ' ';
        board[mc][mr] = ' ';
        board[nc][nr] = player;

        col = nc;
        row = nr;

        // Forced multiple jumps


            while (1) {
            int jumped = 0;

            // Check Up
            if (row-2 >= 0 && board[col][row-1] == opp && board[col][row-2] == ' ') {
                board[col][row] = ' ';
                board[col][row-1] = ' ';
                board[col][row-2] = player;
                row -= 2;
                jumped = 1;
            }
            // Check Down
            else if (row+2 < SIZE && board[col][row+1] == opp && board[col][row+2] == ' ') {
                board[col][row] = ' ';
                board[col][row+1] = ' ';
                board[col][row+2] = player;
                row += 2;
                jumped = 1;
            }
            // Check Left
            else if (col-2 >= 0 && board[col-1][row] == opp && board[col-2][row] == ' ') {
                board[col][row] = ' ';
                board[col-1][row] = ' ';
                board[col-2][row] = player;
                col -= 2;
                jumped = 1;
            }
            // Check Right
            else if (col+2 < SIZE && board[col+1][row] == opp && board[col+2][row] == ' ') {
                board[col][row] = ' ';
                board[col+1][row] = ' ';
                board[col+2][row] = player;
                col += 2;
                jumped = 1;
            }

            if (!jumped)
                break; // no more forced jumps
        }
        validMove = 1;
    }

    return 1;
}


void botRemoveFirst(char board[SIZE][SIZE], char color)
{
    int r, c;

    while (1) {
        r = rand() % SIZE;
        c = rand() % SIZE;

        if (board[c][r] == color) {
            board[c][r]= ' ';
            break;
        }
    }
}

static int isCenterCell(int r, int c)
{
    int mid = SIZE / 2;
    return (r >= mid - 1 && r <= mid + 1 && c >= mid - 1 && c <= mid + 1);
}

void botRemoveFirstEvolved(char board[SIZE][SIZE], char color)
{
    int centersR[SIZE * SIZE];
    int centersC[SIZE * SIZE];
    int centerCount = 0;

    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (isCenterCell(r, c) && board[c][r] == color) {
                centersR[centerCount] = r;
                centersC[centerCount] = c;
                centerCount++;
            }
        }
    }

    if (centerCount > 0) {
        int i = rand() % centerCount;
        int r = centersR[i];
        int c = centersC[i];
        board[c][r] = ' ';
        return;
    }

    // Fallback: random any piece
    botRemoveFirst(board, color);
}
void playerRemove(char board[SIZE][SIZE], char color)
{
    char input[10];
    char colLetter;
    int row, col;

    while (1) {
        printBoard(board);
        printf("\nYour turn: remove a %c piece (e.g., A5): ", color);

        if (!fgets(input, sizeof(input), stdin))
            continue;

        input[strcspn(input, "\n")] = '\0';

        if (sscanf(input, " %c%d", &colLetter, &row) != 2) {
            printf("Invalid format.\n");
            continue;
        }

        colLetter = toupper(colLetter);
        col = colLetter - 'A';
        row -= 1;

        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
            printf("Out of bounds.\n");
            continue;
        }

        if (board[col][row] != color) {
            printf("You must remove a %c piece.\n", color);
            continue;
        }

        board[col][row] = ' ';
        break;
    }
}
