/* Gamba Blackjack - A text-based terminal blackjack game
 * Copyright (C) 2026 Ivori Huobolainen
 * Licensed under the GNU GPL v3 or later
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 */

#include "main.h"

#ifdef PLAIN_MODE
	const char* const green  = "\x1b[1;32m";
	const char* const yellow = "\x1b[1;33m";
	const char* const red    = "\x1b[1;31m";
	const char* const cyan   = "\x1b[1;36m";
	const char* const reset  = "\x1b[m";

	const char* const suits[] = {
		"Clubs", "Diamonds", "Hearts", "Spades"
	};
#else
	const char* const green  = "\x1b[38;5;78m";
	const char* const yellow = "\x1b[38;5;222m";
	const char* const red    = "\x1b[38;5;160m";
	const char* const cyan   = "\x1b[38;5;14m";
	const char* const reset  = "\x1b[m";
	
	const char* const suits[] = {
		"♣", "♦", "♥", "♠"
	};
#endif

const char* const moves =
    "Moves:\n"
    "h - hit\n"
    "s - stand\n"
    "d - double\n"
    "x - surrender\n"
    "q - quit\n";

const char* const ranks[] = {
    "", "A", "2", "3", "4", "5", "6", "7", "8",
    "9", "10", "J", "Q", "K"
};

char curr_streak = 'N';
int streak = 0;

Card deck[DECK_SIZE];
int deck_pos = 0;


Card pickCard(char* buffer, size_t size) {
    if (deck_pos >= DECK_SIZE) {
        shuffleDeck(deck);
    }
    
    Card c = deck[deck_pos++];

    snprintf(buffer, size, "%s of %s",
             ranks[c.rank], suits[c.suit]);
    return c;
}

int handValue(const Card* hand, int count) {
    int total = 0;
    int aces = 0;

    for (int i = 0; i < count; i++) {
        total += hand[i].value;
        if (hand[i].rank == ACE)
            aces++;
    }

    while (total > 21 && aces > 0) {
        total -= 10;
        aces--;
    }

    return total;
}

void initDeck(Card* deck) {
    int i = 0;
    for (int s = 0; s < 4; s++) {
        for (int r = ACE; r <= KING; r++) {
            deck[i].rank = r;
            deck[i].suit = s;
            deck[i].value = (r >= JACK ? 10 : r);
            if (r == ACE) deck[i].value = 11;
            i++;
        }
    }
}

void shuffleDeck(Card* deck) {
    deck_pos = 0;
    for (int i = DECK_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card tmp = deck[i];
        deck[i] = deck[j];
        deck[j] = tmp;
    }
}

void streakCounter(StreakResult type) {
    if (type == WIN) {
        if (curr_streak == 'W') {
            streak++;
        } else {
            curr_streak = 'W';
            streak = 1;
        }
    }
    else if (type == LOSS) {
        if (curr_streak == 'L') {
            streak++;
        } else {
            curr_streak = 'L';
            streak = 1;
        }
    }
}
