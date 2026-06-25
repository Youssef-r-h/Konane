#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "Functions.h"
#include "gamelogic.h"
#include "map.h"


int main(void) {
    int choice_mainMenu;

    while (1) {
        choice_mainMenu = mainMenu();

        switch (choice_mainMenu) {
            case 1:
                srand(time(NULL));
                playPage();
                break;
            case 2:
                playRules();
                break;
            case 3:
                printf("See you next time.\n");
                return 0;
        }
    }
}
