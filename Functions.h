#ifndef FUNCTIONS_H_INCLUDED
#define FUNCTIONS_H_INCLUDED
#include "map.h"

#define BUFFER_SIZE 100

typedef struct {
    int row;
    int col;
    char dir;   // 'U', 'D', 'L', 'R'
} Move;
// Wait for the user to press Enter
void waitForEnter(void);

// Get integer input safely
int getIntInput(void);

// Clear the console screen
void clearScreen(void);

// Check if player has free turn
int hasAnyMove(char board[SIZE][SIZE], char player,Move moves[],int *count);

int botEasyPlay(char board[SIZE][SIZE], char bot);
int botEvolvedPlay(char board[SIZE][SIZE], char bot);

#endif // FUNCTIONS_H_INCLUDED
