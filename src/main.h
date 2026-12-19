#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define DECK_SIZE 52

const char* green  = "\x1b[38;5;78m";
const char* yellow = "\x1b[38;5;222m";
const char* red    = "\x1b[38;5;160m";
const char* cyan   = "\x1b[38;5;14m";
const char* reset  = "\x1b[m";

const char* moves =
    "Moves:\n"
    "h - hit\n"
    "s - stand\n"
    "d - double\n"
    "x - surrender\n"
    "q - quit\n";

    
typedef enum {
    WIN = 1, LOSS
} StreakResult;

char curr_streak = 'N';
int streak       = 0;


const char* suits[] = {
    "♣", "♦", "♥", "♠"
};

const char* ranks[] = {
    "", "A", "2", "3", "4", "5", "6", "7", "8",
    "9", "10", "J", "Q", "K"
};

typedef enum {
    CLUBS, DIAMONDS, HEARTS, SPADES
} Suit;

typedef enum {
    ACE = 1, TWO, THREE, FOUR, FIVE, SIX,
    SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING
} Rank;

typedef struct {
    Rank rank;
    Suit suit;
    int value;
} Card;

Card deck[DECK_SIZE];
int deck_pos;


Card pickCard(char* buffer, size_t size);
int handValue(const Card* hand, int count);
void initDeck(Card* deck);
void shuffleDeck(Card* deck);
void streakCounter(StreakResult type);
