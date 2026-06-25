#ifndef GAMELOGIC_H_INCLUDED
#define GAMELOGIC_H_INCLUDED
typedef struct {
    char name[50]; // Player's name
    char color;    // 'B' for black, 'W' for white
} Player;

Player *randomPlayer(Player *p1, Player *p2);
int mainMenu(void);
int playPage(void);
int playBotPage(void);
int playRules(void);

#endif // GAMELOGIC_H_INCLUDED
