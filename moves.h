#ifndef MOVES_H_INCLUDED
#define MOVES_H_INCLUDED
#define SIZE 7


void firstMove(char M[SIZE][SIZE], char color);
int playTurn(char board[SIZE][SIZE], char player);
void botRemoveFirst(char board[SIZE][SIZE], char color);
void botRemoveFirstEvolved(char board[SIZE][SIZE], char color);
void playerRemove(char board[SIZE][SIZE], char color);


#endif // MOVES_H_INCLUDED
