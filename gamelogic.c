#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "map.h"
#include "gamelogic.h"
#include "Functions.h"
#include "moves.h"


char board[SIZE][SIZE]; // declare the board
// =========================
// First Player Random
// =========================
Player* randomPlayer(Player *p1, Player *p2) {
    int r = rand() % 2;
    return (r == 0) ? p1 : p2;
}
// =========================
// Main Menu
// =========================
int mainMenu(void) {
    int choice;

    while (1) {
        clearScreen();
        printf("********************[KONANE]********************\n\n");
        printf("                    [1]-PLAY\n");
        printf("                    [2]-RULES\n");
        printf("                    [3]-LEAVE GAME\n\n");
        printf("Type out a number from the above to continue: ");

        choice = getIntInput();

        if (choice >= 1 && choice <= 3)
            return choice;

        printf("Choix invalide. Appuyez sur Entrée pour réessayer...");
        waitForEnter();
    }
}

// =========================
// Bot Play Menu
// =========================
int playBotPage(void) {
    int choice1;

    while (1) {
        clearScreen();
        printf("********************[KONANE]********************\n\n");
        printf("                    [1]-Player vs Bot (Easy)\n");
        printf("                    [2]-Player vs Bot (Evolved)\n");
        printf("                    [3]-Return to main menu\n\n");
        printf("Choice: ");

        choice1 = getIntInput();
        if (choice1 == 3) return 0;

        if (choice1 == 2) {
            Player player, bot;
            strcpy(player.name, "Player");
            strcpy(bot.name, "Bot");

            matrix_pion(board);

            // Decide randomly who starts
            Player *first = randomPlayer(&player, &bot);
            Player *second = (first == &player) ? &bot : &player;
            first->color = 'B';
            second->color = 'W';

            // First removes BLACK piece
            printf("\n%s is BLACK! Choose a black piece to remove.\n", first->name);
            if (first == &bot)
            {
                botRemoveFirstEvolved(board, first->color);
            }
            else
            {
                playerRemove(board, first->color);
            }

            // Show updated board
            clearScreen();
            printf("Board after first move:\n");
            printBoard(board);

            // Second removes WHITE piece
            printf("\n%s removes a white piece.\n", second->name);
            if (second == &bot)
            {
                botRemoveFirstEvolved(board, second->color);
            }
            else
            {
                playerRemove(board, second->color);
            }

            Player *current = first;
            printf("-------------------------------------");

            while (1) {
                printf("\n%s's turn (%c):\n", current->name, current->color);

                // Check moves
                Move list[200];
                int count = 0;

                if (!hasAnyMove(board, current->color, list, &count)) {
                    Player *winner = (current == &player) ? &bot : &player;
                    printf("%s cannot move! %s wins!\n", current->name, winner->name);
                    matrix_pion(board);
                    break;
                }

                // Human turn
                if (current == &player) {
                    playTurn(board, player.color);
                }
                // Bot turn
                else {
                    printf("Bot is playing...\n");
                    botEvolvedPlay(board, bot.color);
                }

                // Switch player
                current = (current == first) ? second : first;
            }

            continue;
        }

        if (choice1 == 1) {

            Player player, bot;
            strcpy(player.name, "Player");
            strcpy(bot.name, "Bot");

             matrix_pion(board);


            // Decide randomly who starts
            Player *first = randomPlayer(&player, &bot);
            Player *second = (first == &player) ? &bot : &player;
            first->color = 'B';
            second->color = 'W';

            // First removes BLACK piece
            printf("\n%s is BLACK! Choose a black piece to remove.\n", first->name);
            if (first == &bot)
            {
                botRemoveFirst(board,first->color);
            }
            else
            {
                playerRemove(board,first->color);
            }

            // Show updated board
            clearScreen();
            printf("Board after first move:\n");
            printBoard(board);

            // Second removes WHITE piece
            printf("\n%s removes a white piece.\n", second->name);
            if (second == &bot)
            {
                botRemoveFirst(board, second->color);
            }
            else
            {
                playerRemove(board, second->color);
            }

            Player *current = first;
            printf("-------------------------------------");

            while (1) {
                printf("\n%s's turn (%c):\n", current->name, current->color);

                // Check moves
                Move list[200];
                int count = 0;

                if (!hasAnyMove(board, current->color, list, &count)) {
                    Player *winner = (current == &player) ? &bot : &player;
                    printf("%s cannot move! %s wins!\n", current->name, winner->name);
                    matrix_pion(board);
                    break;
                }

                // Human turn
                if (current == &player) {
                    playTurn(board, player.color);
                }
                // Bot turn
                else {
                    printf("Bot is playing...\n");
                    botEasyPlay(board, bot.color);
                }

                // Switch player
                current = (current == first) ? second : first;
            }
        }
    }
    return 0;
}

// =========================
// Player Menu
// =========================
int playPage(void) {
    int choice;

    while (1) {
        clearScreen();
        printf("********************[KONANE]********************\n\n");
        printf("                    [1]-Player vs Player\n");
        printf("                    [2]-Player vs Bot\n");
        printf("                    [3]-Return to main menu\n\n");
        printf("Choice: ");

        choice = getIntInput();
        if (choice == 3) return 0;
        if (choice == 2) {
            playBotPage();
            continue;
        }

        if (choice == 1) {
            Player player1, player2;

            printf("Player 1's name: ");
            if (!fgets(player1.name, sizeof(player1.name), stdin)) player1.name[0] = '\0';
            player1.name[strcspn(player1.name, "\n")] = '\0';

            printf("Player 2's name: ");
            if (!fgets(player2.name, sizeof(player2.name), stdin)) player2.name[0] = '\0';
            player2.name[strcspn(player2.name, "\n")] = '\0';

            matrix_pion(board);

            // Decide randomly who starts
            Player *first = randomPlayer(&player1, &player2);
            Player *second = (first == &player1) ? &player2 : &player1;
            first->color = 'B';
            second->color = 'W';

            // First player removes a black piece
            printf("\n%s is BLACK! Choose a black piece to remove.\n", first->name);
            firstMove(board, first->color);

            // Show updated board
            clearScreen();
            printf("Board after first move:\n");
            printBoard(board);

            // Second removes a white piece
            printf("\n%s it's your turn, choose a white piece to remove.\n", second->name);
            firstMove(board, second->color);

            Player *current = first; // after removals, first will take the next turn

            while (1) {
                printf("\n%s's turn (%c):\n", current->name, current->color);
                printBoard(board);

                // Perform turn (human players)
                playTurn(board, current->color);

                // Check if current player has legal moves
                Move moves[200];
                int count = 0;
                if (!hasAnyMove(board, current->color, moves, &count)) {
                    // Other player wins
                    Player *winner = (current == &player1) ? &player2 : &player1;
                    printf("%s cannot move! %s wins!\n", current->name, winner->name);
                    matrix_pion(board);
                    waitForEnter();
                    break;
                }

                // Switch player
                current = (current == first) ? second : first;
            }
        }
    }
}

// =========================
// Game Rules
// =========================
int playRules(void) {
    clearScreen();
    printf("********************[KONANE]********************\n\n");
    printf("                      RULES                      \n\n");
    printf("Konane is played in a single continuous phase governed entirely\n");
    printf("by capture rules. The game begins with a fully occupied board\n");
    printf("and progresses through mandatory jumps until one player cannot move.\n\n");

    printf("INITIAL SETUP:\n");
    printf("- The board is completely filled with stones in alternating black-and-white pattern.\n");
    printf("- Black begins by removing one stone from an authorized starting position.\n");
    printf("- White then removes one stone adjacent to the removed black stone.\n");
    printf("- These initial removals create empty spaces for jumps.\n\n");

    printf("MOVEMENT AND CAPTURE RULES:\n");
    printf("- Players take turns making moves.\n");
    printf("- A legal move always consists of jumping over an adjacent opponent's stone.\n");
    printf("- Jumps must be orthogonal (up, down, left, right).\n");
    printf("- The landing square must be empty.\n");
    printf("- The jumped opponent stone is removed.\n");
    printf("- Diagonal movement is forbidden.\n\n");

    printf("MANDATORY MULTIPLE JUMPS:\n");
    printf("- If after a jump, the same stone can jump again, the player must continue jumping in the same turn.\n");
    printf("- All available capture sequences must be completed.\n");
    printf("- The entire sequence counts as one move.\n\n");

    printf("TURN VALIDATION:\n");
    printf("- At each turn, the program checks if the current player has at least one legal move.\n");
    printf("- If no legal move exists, the player cannot play.\n\n");

    printf("END OF GAME:\n");
    printf("- The game ends immediately when a player has no legal jump at the start of their turn.\n");
    printf("- That player loses; the opponent wins.\n\n");


    printf("STRATEGIC ELEMENTS:\n");
    printf("- Though rules are simple, Konane involves deep strategic reasoning: anticipating forced sequences, managing mobility, and restricting opponent's options.\n\n");

    printf("Press enter to return.");
    waitForEnter();
}


