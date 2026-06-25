#include <stdio.h>
#include "map.h"
/* If for any reason SIZE wasn't defined via map.h, provide a safe default. */
#ifndef SIZE
#define SIZE 7
#endif
// Use SIZE from map.h (do not redefine Size here)

void matrix_pion(char M[SIZE][SIZE])
{
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 0)
                M[i][j] = 'B';
            else
                M[i][j] = 'W';
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    printf("                      ");
    for (int k = 0; k < SIZE; k++)
        printf("%d ", k + 1);
    printf("\n");
    printf("                    *****************\n");
    printf("                    *               *\n");

    char labels[SIZE] = {'A', 'B', 'C', 'D', 'E', 'F', 'G'};
    for (int i = 0; i < SIZE; i++) {
        printf("                 %c  * ", labels[i]);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("*\n");
    }

    printf("                    *               *\n");
    printf("                    *****************\n");
}
