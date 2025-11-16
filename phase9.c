
#include "phase9.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

//global constants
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
//new declarations
#define LINE 100
#define FIELDS 3
#define DATA 45
#define DISCARD 1
#define DRAW 2
#define THREE 3
#define FIVE 5
#define SIX 6
#define SEVEN  7
#define NINE 9
#define TEN 10
#define ELEVEN 11
#define THIRTEEN 13

//player structure
typedef struct {
    int playerNum;
    char playerName[20];
    int playerHand[10];
    int currentPhase;
    int wins;
} Player;

//function prototypes
void welcomeScreen();
void playGame();
void displayHand(char player[NAME], int playerHand[HAND]);
void displaySingle(int discard);
int displayMenu();
void displayLeaderboard();
void randomHand(char player[NAME]);
int drawCard();
void randomDiscard();

void initializeDeck(int deck[DECK]);
void shuffleDeck(int deck[DECK]);
void displayDeck(int deck[DECK]);
void dealHand(int deck[DECK], int* deckIdx, int playerHand[HAND]);
void displayPlayerHand(char player[NAME], int playerHand[HAND]);
int dealDiscard(int deck[DECK], int* deckIdx);

//assignment 4 prototypes
void readLeaderboardFile();
int playerOption(char player[NAME]);
int draw(int deck[DECK], int *deckIdx);
int discardCard(char player[NAME], int playerHand[HAND], int pickUp);
void updateHand(char player[NAME], int playerHand[HAND], int discardIdx, int *discard, int newCard);

char *trim(char *str);

//assignment 5 prototypes
int checkPhase(Player player);
int countRuns(int playerHand[], int size, int runSize);
int countSets(int playerHand[], int size, int setSize);
void updatePhase(Player *player);
void displayPhase(int currentPhase);

//new function
int isGameOver(Player playerOne, Player playerTwo);

//void displayDiscard
int comp(const void *a, const void *b);

int main(void)
{
    //random number generator
    srand((unsigned int)time(NULL));
    //all my functions
    welcomeScreen();
    playGame();

    //displayHand();
    //displayDiscard();

    return 0;
}

void welcomeScreen()
{
    //hardcoding the phase logo
    printf("PPPP  H  H     A        SSSS  EEEE     9999\n");
    printf("P   P H  H    A A      SS     E       9    9\n");
    printf("PPPP  HHHH   AA  AA     SS    EEE      9999\n");
    printf("P     H  H  A      A      SS  E          9\n");
    printf("P     H  H A        A  SSSS   EEEE     99\n");
    printf("\n");
    printf("PHASE 9 PHASES\n");
    printf("\n");
    printf("1. 2 sets of 3\n");
    printf("2. 1 set of 3 + 1 run of 4\n");
    printf("3. 1 set of 4 + 1 run of 4\n");
    printf("4. 1 run of 7\n");
    printf("5. 1 run of 8\n");
    printf("6. 1 run of 9\n");
    printf("7. 2 sets of 4\n");
    printf("8. 1 set of 5 + 1 set of 2\n");
    printf("9. 1 set of 5 + 1 set of 2\n");
}

void playGame()
{
    //created two players
    Player one;
    Player two;

    //two arrays
    //int oneHand[HAND];
    //int twoHand[HAND];

    //number of turns taken
    int turn = ZERO;

    //deck of cards
    int deck[DECK];

    int deckIdx = ZERO;

    int currentPlayer = ONE;

    int choice = ZERO;
    choice = displayMenu();

    //player’s choice to pick up the discard or draw from the deck
    int discardOrDraw = 0;

    //player’s picked up card value (i.e., 1 - 14)
    int pickUp = 0;

    //stores the card number selected by the player to discard (i.e., 1 – 11)
    int playerDiscard = 0;

    while(choice != EXIT)
    {
        //choice to play or show leaderboard
        if(choice == PLAY)
        {
            printf("Player One, enter your name\n");
            scanf("%s", one.playerName);
            one.playerNum = ONE;
            one.currentPhase = ONE;
            one.wins = ZERO;

            printf("Player Two, enter your name\n");
            scanf("%s", two.playerName);
            two.playerNum = TWO;
            two.currentPhase = ONE;
            two.wins = ZERO;

            printf("%s and %s let's play Phase 9!\n", one.playerName, two.playerName);

            //initializing the functions
            initializeDeck(deck);
            //displayDeck(deck);
            shuffleDeck(deck);
            //displayDeck(deck);

            //first player
            dealHand(deck, &deckIdx, one.playerHand);
            qsort(one.playerHand, HAND, sizeof(one.playerHand[ZERO]), comp);

            //second player
            dealHand(deck, &deckIdx, two.playerHand);
            qsort(two.playerHand, HAND, sizeof(two.playerHand[ZERO]), comp);

            int discard = dealDiscard(deck, &deckIdx);

            while(!isGameOver(one, two))
            {
                if(currentPlayer == one.playerNum)
                {
                    //randomHand(one);
                    //randomDiscard();

                    displayPhase(one.currentPhase);

                    displayHand(one.playerName, one.playerHand);
                    displaySingle(discard);

                    discardOrDraw = playerOption(one.playerName);

                    if(discardOrDraw == DISCARD)
                        {
                            printf("%s picked up the discard\n", one.playerName);
                            pickUp = discard;
                            printf("New card\n");
                            displaySingle(pickUp);
                        }
                        else if(discardOrDraw == DRAW)
                        {
                            printf("%s drew from the deck.\n", one.playerName);
                            pickUp = draw(deck, &deckIdx);
                            printf("New card\n");
                            displaySingle(pickUp);
                        }


                    playerDiscard = discardCard(one.playerName, one.playerHand, pickUp);
                    updateHand(one.playerName, one.playerHand, playerDiscard, &discard, pickUp);

                    if(checkPhase(one))
                    {
                        printf("%s completed the phase!\n", one.playerName);
                        updatePhase(&one);
                    }
                    else
                    {
                        printf("%s did not complete the phase.\n", one.playerName);
                    }

                    currentPlayer = one.playerNum;

                }

                else if(currentPlayer == two.playerNum)
                {
                    //randomHand(two);
                    //randomDiscard();

                    displayPhase(two.currentPhase);

                    displayHand(two.playerName, two.playerHand);
                    displaySingle(discard);

                    discardOrDraw = playerOption(two.playerName);

                    if(discardOrDraw == DISCARD)
                    {
                        printf("%s picked up the discard\n", two.playerName);
                        pickUp = discard;
                        printf("New card\n");
                        displaySingle(pickUp);
                    }
                    else if (discardOrDraw == DRAW)
                    {
                        printf("%s drew from the deck.\n", two.playerName);
                        pickUp = draw(deck, &deckIdx);
                        printf("New card\n");
                        displaySingle(pickUp);
                    }

                    playerDiscard = discardCard(two.playerName, two.playerHand, pickUp);
                    updateHand(two.playerName, two.playerHand, playerDiscard, &discard, pickUp);

                    if(checkPhase(one))
                    {
                        printf("%s completed the phase!\n", one.playerName);
                        updatePhase(&one);
                    }
                    else
                    {
                        printf("%s did not complete the phase.\n", one.playerName);
                    }

                    currentPlayer = two.playerNum;
                }
                //increments turn counter
                //turn++;
            }

            printf("Game over!\n");

            if (one.currentPhase > 9)
                {
                    printf("%s completed all phases!\n", one.playerName);
                    one.wins++;
                }
            if (two.currentPhase > 9)
                {
                    printf("%s completed all phases!\n", two.playerName);
                    two.wins++;
                }

        }

        else if(choice == LEAD)
        {
            readLeaderboardFile();
        }
        else
        {
            exit(ZERO);
        }

        choice = displayMenu();
        deckIdx = ZERO;
        turn = ZERO;

    }
}


int displayMenu()
{
    int choice = ZERO;

    int valid = FALSE;

    while(!valid)
    {
        //menu option
        printf("Select a menu option:\n");
        printf("1. Play Phase 9\n");
        printf("2. View Leaderboard\n");
        printf("3. Exit Game\n");
        scanf("%d", &choice);

        if(choice != PLAY && choice != LEAD && choice != EXIT)
        {
            //choice = ZERO;
            valid = FALSE;
        }
        else
        {
            valid = TRUE;
        }

    }
    return choice;
}

void initializeDeck(int deck[DECK])
{
    int idx = ZERO;

    //for loop 8 times
    for(int i=0; i<EIGHT; i++)
    {
        //inner for loop for 12 cards
        for(int j=1; j<=TWELVE; j++)
        {
            deck[idx] = j;
            idx++;
        }
    }

    //8 wild cards
    for(int i=0; i<EIGHT; i++)
    {
        deck[idx] = WILD;
        idx++;
    }

    //14 skips
    for(int i=0; i<FOUR; i++)
    {
        deck[idx] = SKIP;
        idx++;
    }
}

void shuffleDeck(int deck[DECK])
{
    for(int i=0; i<DECK; i++)
    {
        //generates random number per card
        int c = (rand()%DECK);

        //current card value
        int card = deck[i];

        //swap
        deck[i] = deck[c];

        //stored card in the new position
        deck[c] = card;

    }
}

void displayDeck(int deck[DECK])
{
    //loop to display deck of cards
    for(int i=0; i<DECK; i++)
    {
        printf("%d ", deck[i]);
    }
    printf("\n\n");
}

void dealHand(int deck[DECK], int* deckIdx, int playerHand[HAND])
{
    for(int i=0; i<HAND; i++)
    {
        playerHand[i] = deck[*deckIdx];

        (*deckIdx)++;
    }
}

void displayPlayerHand(char player[NAME], int playerHand[HAND])
{
    for(int i=0; i<HAND; i++)
    {
        //checks for wild card
        if(playerHand[i] == WILD)
        {
            printf("W ");
        }
        //checks for skip
        else if(playerHand[i] == SKIP)
        {
            printf("S ");
        }
        //else displays card
        else
        {
            printf("%d ", playerHand[i]);
        }
    }

}

int dealDiscard(int deck[DECK], int* deckIdx)
{
    int discard = deck[*deckIdx];

    (*deckIdx)++;

    return discard;
}

void displayLeaderboard()
{
    printf("___________________________________________\n\n");
    printf("\tPhase 9 Leaderboard\n");
    printf("___________________________________________\n\n");

    printf("%-15s %-20s %-4s\n","Position", "Player", "Wins");
    printf("%-15s %-20s %-4s\n\n","________", "______", "____");
    printf("%-15d %-20s %-4d\n",1, "Blaze", 39);
    printf("%-15d %-20s %-4d\n",2, "Smoke", 33);
    printf("%-15d %-20s %-4d\n",3, "Karin", 30);
    printf("%-15d %-20s %-4d\n",4, "Samuel", 29);
    printf("%-15d %-20s %-4d\n",5, "Keystone", 26);
    printf("%-15d %-20s %-4d\n",6, "Natty", 20);
    printf("%-15d %-20s %-4d\n",7, "Storm", 9);
}

void randomHand(char player[NAME])
{
    //random number per card
    int cOne = drawCard();
    int cTwo = drawCard();
    int cThree = drawCard();
    int cFour = drawCard();
    int cFive = drawCard();
    int cSix = drawCard();
    int cSeven = drawCard();
    int cEight = drawCard();
    int cNine = drawCard();
    int cTen = drawCard();

    //hardcoded players deck
    printf("\n%s's Hand:\n", player);
    printf("+-----------------------------------------------------------+\n");
    printf("|     |     |     |     |     |     |     |     |     |     |\n");
    printf("| %3d | %3d | %3d | %3d | %3d | %3d | %3d | %3d | %3d | %3d |\n",
            cOne, cTwo, cThree, cFour, cFive, cSix, cSeven, cEight, cNine, cTen);
    printf("|     |     |     |     |     |     |     |     |     |     |\n");
    printf("+-----------------------------------------------------------+\n");
    int discard = drawCard();
    displaySingle(discard);
}

int drawCard()
{
    //0 to 13 but with plus ONE, it is now 1 to 14
    int cardValue = (rand()% FOURTEEN) + ONE;

    return cardValue;
}

void randomDiscard()
{
    int discard = drawCard();
}

void displayHand(char player[NAME], int playerHand[HAND])
{

    printf("\n%s's hand\n", player);
    printf("\n");
    printf("+---------------------------------------+\n");
    printf("|   |   |   |   |   |   |   |   |   |   |\n");
    printf("| %d | %d | %d | %d | %d | %d | %d | %d | %d | %d |\n",
           playerHand[0],playerHand[1],playerHand[2],
           playerHand[3],playerHand[4],playerHand[5],
           playerHand[6],playerHand[7],playerHand[8],
           playerHand[9]);
    printf("|   |   |   |   |   |   |   |   |   |   |\n");
    printf("+---------------------------------------+\n");
}

void displaySingle(int discard)
{

    //showing the discard pile
    //printf("\nDiscard pile\n");
    if (discard == WILD)
    {
        printf("W\n");
    }
    else if (discard == SKIP)
    {
        printf("S\n");
    }
    else
    {
        printf("%d\n", discard);
    }
    printf("\n");
    printf("+-----+\n");
    printf("|     |\n");
    printf("| %3d |\n", discard);
    printf("|     |\n");
    printf("+-----+\n");

}

void readLeaderboardFile()
{
    char line[LINE];
    int fieldIdx = 0;
    char *data[DATA];
    FILE *fp = fopen("leaderboard.txt", "r");

    printf("Leaderboard:\n");
    printf("------------------------------\n");
    printf("Position | Name | Wins\n");
    printf("------------------------------\n");

    if (fp == NULL)
    {
        perror("Error opening file");
        return;
    }

    while (fgets(line, LINE, fp) != NULL)
    {
        char *field = strtok(line, ",");

        while (field != NULL)
        {
            field = trim(field);

            data[fieldIdx] = (char *)malloc(strlen(field) + 1);
            strcpy(data[fieldIdx], field);
            field = strtok(NULL, ",");
            field = trim(field);
            fieldIdx++;
        }
    }

    //close the file
    fclose(fp);

    // Display leaderboard
    for (int i = 0; i < DATA; i += FIELDS)
    {
        printf("%s | %s | %s\n", data[i], data[i + 1], data[i + 2]);
    }
}

int playerOption(char player[NAME])
{
    int choice = ZERO;
    int valid = FALSE;

    while (valid == FALSE)
    {
        // Displaying the options
        printf("%s, select an option:\n", player);
        printf("1. Pick up discard\n");
        printf("2. Draw from deck\n");

        // Get user input
        printf("Enter your choice (1 or 2): ");
        scanf("%d", &choice);


        if (choice != DISCARD && choice != DRAW)
        {
            printf("Invalid choice. Please select 1 for Discard or 2 for Draw.\n");
            valid = FALSE;
        }
        else
        {
            valid = TRUE;
        }
    }

    return choice;
}

int draw(int deck[DECK], int *deckIdx)
{
    int card = deck[*deckIdx];

    (*deckIdx)++;

    return card;
}

int discardCard(char player[NAME], int playerHand[HAND], int pickUp)
{

    int valid = ZERO;

    int choice = ZERO;

    while (!valid)
        {
            printf("Enter the card number to discard (1-11): ");
            scanf("%d", &choice);

            if (choice >= 1 && choice <= 11)
                {
                    valid = TRUE;
                }
            else
                {
                    valid = FALSE;
                    printf("Invalid input. Please enter a number between 1 and 11.\n");
                }
        }
    /*
    int choice = ZERO;

    displayPlayerHand(player, playerHand);

    for (int i = 1; i <= HAND; i++)
    {
        printf("%d ", i);
    }

    printf("\n");

    displaySingle(pickUp);
    printf("11\n");

    printf("Select which card to discard (1-11): ");
    scanf("%d", &choice);

    return choice;
    */
}

void updateHand(char player[NAME], int playerHand[HAND], int discardIdx, int *discard, int newCard)
{
    if (discardIdx == ELEVEN)
    {
        printf("%s selected the drawn card (value %d) to discard.\n", player, newCard);

        return;
    }
    else
    {
        int card = playerHand[discardIdx - ONE];
        playerHand[discardIdx - ONE] = newCard;

        // Display the player's hand before sorting
        //displayPlayerHand(player, playerHand);

        // Sort the updated hand
        qsort(playerHand, HAND, sizeof(playerHand[ZERO]), comp);

        // Update the discard pile
        *discard = card;

        // Display the player's hand after sorting
        displayPlayerHand(player, playerHand);

        // Output the discarded card
        printf("Discarded card: %d\n", card);

        // Display the updated discard pile
        displaySingle(*discard);
    }
}

int comp(const void *a, const void *b)
{
    return (*(int *)a - *(int *)b);
}

// trims leading and trailing white space
char *trim(char *str)
{
    // check if the string is empty
    if (str == NULL || *str == '\0')
    {
        return str;
    }

    // trim leading white space
    char *start = str;

    while (isspace((unsigned char)*start))
    {
        start++;
    }

    // trim trailing white space
    char *end = str + strlen(str) - 1;

    while (end > start && isspace((unsigned char)*end))
    {
        end--;
    }

    // add the null terminator
    end[1] = '\0';

    // return the updated string
    return start;
}


int checkPhase(Player player)
{

    int sets = ZERO;
    int setsTwo = ZERO;
    int runs = ZERO;

    switch (player.currentPhase) {
        case 1: //Phase ONE
            sets = countSets(player.playerHand, 10, 3);
            return (sets >= 2);

        case 2: //Phase TWO
            sets = countSets(player.playerHand, 10, 3);
            runs = countRuns(player.playerHand, 10, 4);
            return (sets >= 1 && runs >= 1);

        case 3: //Phase THREE
            sets = countSets(player.playerHand, 10, 4);
            runs = countRuns(player.playerHand, 10, 4);
            return (sets >= 1 && runs >= 1);

        case 4: //Phase FOUR
            runs = countRuns(player.playerHand, 10, 7);
            return (runs >= 1);

        case 5: //Phase FIVE
            runs = countRuns(player.playerHand, 10, 8);
            return (runs >= 1);

        case 6: //Phase SIX
            runs = countRuns(player.playerHand, 10, 9);
            return (runs >= 1);

        case 7: //Phase SEVEN
            sets = countSets(player.playerHand, 10, 4);
            return (sets >= 2);

        case 8: //Phase EIGHT
            sets = countSets(player.playerHand, 10, 5);
            setsTwo = countSets(player.playerHand, 10, 2);
            return (sets >= 1 && setsTwo >= 1);

        case 9: //Phase NINE
            sets = countSets(player.playerHand, 10, 5);
            setsTwo = countSets(player.playerHand, 10, 3);
            return (sets >= 1 && setsTwo >= 1);

        default:
            return 0;
    }
}

int countSets(int playerHand[], int size, int setSize)
{
    int counts[13] = {0};
    int setCount = 0;

    // Count card values in playerHand
    for (int i = 0; i < size; i++) {
        if (playerHand[i] >= 1 && playerHand[i] <= 12) {
            counts[playerHand[i] - 1]++;
        }
    }

    // Count the sets
    for (int i = 0; i < 13; i++) {
        if (counts[i] >= setSize) {
            setCount++;
        }
    }

    return setCount;

}

int countRuns(int playerHand[], int size, int runSize)
{
    int runs = 0;


    for (int i = 0; i < size - 1; i++)
        {
            int currentRun = 1;

            // Inner loop to check for consecutive runs
            for (int j = i + 1; j < size; j++)
                {

                    if (playerHand[j] == playerHand[i] + currentRun)
                    {
                        currentRun++;
                        if (currentRun == runSize)
                        {
                            runs++;
                            break;
                        }
                    }
                }
        }

    return runs;
}

void updatePhase(Player *player)
{
    if (player->currentPhase < TEN)
        {
            player->currentPhase++;
        }
}


void displayPhase(int currentPhase)
{
    switch (currentPhase) {
        case 1:
            printf("1. 2 sets of 3.\n");
            break;
        case 2:
            printf("2. 1 set of 3 + 1 run of 4\n\n");
            break;
        case 3:
            printf("3. 1 set of 4 + 1 run of 4\n");
            break;
        case 4:
            printf("4. 1 run of 7\n");
            break;
        case 5:
            printf("5. 1 run of 8\n");
            break;
        case 6:
            printf("6. 1 run of 9\n");
            break;
        case 7:
            printf("7. 2 sets of 4\n");
            break;
        case 8:
            printf("8. 1 set of 5 + 1 set of 2\n");
            break;
        case 9:
            printf("9. 1 set of 5 + 1 set of 2\n");
            break;
        default:
            printf("Invalid phase.\n");
            break;
    }
}

int isGameOver(Player playerOne, Player playerTwo)
{
    int gameOver = FALSE;

    if (playerOne.currentPhase > NINE || playerTwo.currentPhase > NINE)
    {
        gameOver = TRUE;
    }
    else
    {
        gameOver = FALSE;
    }

    return gameOver;
}


