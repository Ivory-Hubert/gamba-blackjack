#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define VERSION 1.2
#define DECK_SIZE 52

extern const char* const green;
extern const char* const yellow;
extern const char* const red;
extern const char* const cyan;
extern const char* const reset;

extern const char* const suits[];
extern const char* const moves;
extern const char* const ranks[];


typedef enum {
    WIN = 1, LOSS
} StreakResult;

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

extern char curr_streak;
extern int streak;

extern Card deck[DECK_SIZE];
extern int deck_pos;


Card pickCard(char* buffer, size_t size);
int handValue(const Card* hand, int count);
void initDeck(Card* deck);
void shuffleDeck(Card* deck);
void streakCounter(StreakResult type);
