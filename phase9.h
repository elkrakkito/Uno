
#ifndef PHASE9_H
#define PHASE9_H

#include <stdio.h>

#define ZERO 0
#define ONE 1
#define TWO 2
#define FOURTEEN 14
#define NAME 20
#define PLAY 1
#define LEAD 2
#define EXIT 3
#define FALSE 0
#define TRUE 1
#define HAND 10
#define DECK 108
#define FOUR 4
#define EIGHT 8
#define TWELVE 12
#define WILD 13
#define SKIP 14
#define LINE 100
#define FIELDS 3
#define DATA 45
#define DISCARD 1
#define DRAW 2
#define THREE 3
#define FIVE 5
#define SIX 6
#define SEVEN 7
#define NINE 9
#define TEN 10
#define ELEVEN 11
#define THIRTEEN 13

typedef struct {
    int playerNum;
    char playerName[NAME];
    int playerHand[HAND];
    int currentPhase;
    int wins;
} Player;


void welcomeScreen();
void playGame();
int displayMenu();
void displayLeaderboard();
void readLeaderboardFile();
void displayPhase(int currentPhase);

//Display
void displayHand(char player[NAME], int playerHand[HAND]);
void displaySingle(int discard);
void displayDeck(int deck[DECK]);
void displayPlayerHand(char player[NAME], int playerHand[HAND]);

//Deck & Cards
void initializeDeck(int deck[DECK]);
void shuffleDeck(int deck[DECK]);
int dealDiscard(int deck[DECK], int* deckIdx);
void dealHand(int deck[DECK], int* deckIdx, int playerHand[HAND]);
int draw(int deck[DECK], int* deckIdx);
int drawCard();
void randomDiscard();
void randomHand(char player[NAME]);

//choices
int playerOption(char player[NAME]);
int discardCard(char player[NAME], int playerHand[HAND], int pickUp);
void updateHand(char player[NAME], int playerHand[HAND], int discardIdx, int* discard, int newCard);

// Phase checks
int checkPhase(Player player);
int countRuns(int playerHand[], int size, int runSize);
int countSets(int playerHand[], int size, int setSize);
void updatePhase(Player* player);


char* trim(char* str);
int comp(const void* a, const void* b);

//function prototype
int isGameOver(Player playerOne, Player playerTwo);

#endif
