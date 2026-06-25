#include "Functions.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>



// WaitForReader
void waitForEnter(void) {
    char c;
    while ((c = getchar()) != '\n' && c != EOF); // Vide le buffer
    printf("\nAppuyez sur Entrée pour revenir au menu principal...");
    getchar(); // Attend l'Enter réel
}

// Get value
int getIntInput(void) {
    char buffer[BUFFER_SIZE];
    int value;

    while (1) {
        if (!fgets(buffer, sizeof(buffer), stdin))
            continue;

        if (sscanf(buffer, "%d", &value) == 1)
            return value;

        printf("Entrée invalide. Entrez un nombre : ");
    }
}

// Clear screen
void clearScreen(void)
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif

}
// Check if player has turn
int hasAnyMove(char board[SIZE][SIZE], char player,Move moves[],int *count)
{
    char opponent = (player == 'B') ? 'W' : 'B';
    *count = 0;
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {

            // Only check current player's pieces
            if (board[r][c] != player)
                continue;

            //  UP
            if (r - 2 >= 0 && board[r-1][c] == opponent && board[r-2][c] == ' ') {
                moves[*count] = (Move){r, c, 'U'};
                (*count)++;
            }

            //  DOWN
            if (r + 2 < SIZE && board[r+1][c] == opponent && board[r+2][c] == ' ') {
                moves[*count] = (Move){r, c, 'D'};
                (*count)++;
            }

            //  LEFT
            if (c - 2 >= 0 && board[r][c-1] == opponent && board[r][c-2] == ' ') {
                moves[*count] = (Move){r, c, 'L'};
                (*count)++;
            }

            //  RIGHT
            if (c + 2 < SIZE && board[r][c+1] == opponent && board[r][c+2] == ' ') {
                moves[*count] = (Move){r, c, 'R'};
                (*count)++;
            }

        }

    }
    return (*count > 0);
}

int botEasyPlay(char board[SIZE][SIZE], char bot)
{
    Move moves[200];
    int count;

    // Get all possible moves
    if (!hasAnyMove(board, bot, moves, &count)) {
        return 0; // bot has no moves → loses
    }

    // Pick random move
    int i = rand() % count;
    Move m = moves[i];

    int dr = 0, dc = 0;
    if (m.dir == 'U') dr = -2;
    else if (m.dir == 'D') dr = 2;
    else if (m.dir == 'L') dc = -2;
    else if (m.dir == 'R') dc = 2;

    int r = m.row;
    int c = m.col;

    int nr = r + dr;
    int nc = c + dc;
    int mr = r + dr / 2;
    int mc = c + dc / 2;

    // First jump
    board[r][c] = ' ';
    board[mr][mc] = ' ';
    board[nr][nc] = bot;

    r = nr;
    c = nc;

    char opp = (bot == 'B') ? 'W' : 'B';

    // FORCED MULTIPLE JUMPS
    while (1) {
        int jumped = 0;

        // UP
        if (r-2 >= 0 && board[r-1][c] == opp && board[r-2][c] == ' ') {
            board[r][c] = ' ';
            board[r-1][c] = ' ';
            board[r-2][c] = bot;
            r -= 2;
            jumped = 1;
        }
        // DOWN
        else if (r+2 < SIZE && board[r+1][c] == opp && board[r+2][c] == ' ') {
            board[r][c] = ' ';
            board[r+1][c] = ' ';
            board[r+2][c] = bot;
            r += 2;
            jumped = 1;
        }
        // LEFT
        else if (c-2 >= 0 && board[r][c-1] == opp && board[r][c-2] == ' ') {
            board[r][c] = ' ';
            board[r][c-1] = ' ';
            board[r][c-2] = bot;
            c -= 2;
            jumped = 1;
        }
        // RIGHT
        else if (c+2 < SIZE && board[r][c+1] == opp && board[r][c+2] == ' ') {
            board[r][c] = ' ';
            board[r][c+1] = ' ';
            board[r][c+2] = bot;
            c += 2;
            jumped = 1;
        }

        if (!jumped)
            break; // no more forced jumps
    }

    return 1;
}

static int isEdgeCell(int r, int c)
{
    return (r == 0 || c == 0 || r == SIZE - 1 || c == SIZE - 1);
}

int botEvolvedPlay(char board[SIZE][SIZE], char bot)
{
    Move moves[200];
    int count;

    if (!hasAnyMove(board, bot, moves, &count)) {
        return 0;
    }

    int preferredIdx[200];
    int preferredCount = 0;
    for (int i = 0; i < count; i++) {
        if (!isEdgeCell(moves[i].row, moves[i].col)) {
            preferredIdx[preferredCount++] = i;
        }
    }

    int pickIndex;
    if (preferredCount > 0) {
        pickIndex = preferredIdx[rand() % preferredCount];
    } else {
        pickIndex = rand() % count;
    }

    Move m = moves[pickIndex];

    int dr = 0, dc = 0;
    if (m.dir == 'U') dr = -2;
    else if (m.dir == 'D') dr = 2;
    else if (m.dir == 'L') dc = -2;
    else if (m.dir == 'R') dc = 2;

    int r = m.row;
    int c = m.col;

    int nr = r + dr;
    int nc = c + dc;
    int mr = r + dr / 2;
    int mc = c + dc / 2;

    board[r][c] = ' ';
    board[mr][mc] = ' ';
    board[nr][nc] = bot;

    r = nr;
    c = nc;

    char opp = (bot == 'B') ? 'W' : 'B';

    while (1) {
        int jumped = 0;

        if (r-2 >= 0 && board[r-1][c] == opp && board[r-2][c] == ' ') {
            board[r][c] = ' ';
            board[r-1][c] = ' ';
            board[r-2][c] = bot;
            r -= 2;
            jumped = 1;
        }
        else if (r+2 < SIZE && board[r+1][c] == opp && board[r+2][c] == ' ') {
            board[r][c] = ' ';
            board[r+1][c] = ' ';
            board[r+2][c] = bot;
            r += 2;
            jumped = 1;
        }
        else if (c-2 >= 0 && board[r][c-1] == opp && board[r][c-2] == ' ') {
            board[r][c] = ' ';
            board[r][c-1] = ' ';
            board[r][c-2] = bot;
            c -= 2;
            jumped = 1;
        }
        else if (c+2 < SIZE && board[r][c+1] == opp && board[r][c+2] == ' ') {
            board[r][c] = ' ';
            board[r][c+1] = ' ';
            board[r][c+2] = bot;
            c += 2;
            jumped = 1;
        }

        if (!jumped)
            break;
    }

    return 1;
}
