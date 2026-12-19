#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define VERSION 1.2
#define DECK_SIZE 52

#ifdef PLAIN_MODE
	const char* green  = "\x1b[1;32m";
	const char* yellow = "\x1b[1;33m";
	const char* red    = "\x1b[1;31m";
	const char* cyan   = "\x1b[1;36m";
	const char* reset  = "\x1b[m";

	const char* suits[] = {
		"Clubs", "Diamonds", "Hearts", "Spades"
	};
#else
	const char* green  = "\x1b[38;5;78m";
	const char* yellow = "\x1b[38;5;222m";
	const char* red    = "\x1b[38;5;160m";
	const char* cyan   = "\x1b[38;5;14m";
	const char* reset  = "\x1b[m";
	
	const char* suits[] = {
		"♣", "♦", "♥", "♠"
	};
#endif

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
