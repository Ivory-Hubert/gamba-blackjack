/* gamba-blackjack - A text-based terminal blackjack game
 * Copyright (C) 2026 Ivori Huobolainen
 * Licensed under the GNU GPL v3 or later
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 */

#include "main.h"

int main(void) {
    char card[32];
    char choice;
    // Deck depth index:
    deck_pos = 0;

    int bet;
    int chips     = 500;
    int chip_hist = 0;
    int balance   = 0;
    int round     = 1;
    
    int win  = 0;
    int push = 0;
    int loss = 0;
    
    bool new_game  = true;
    bool natural   = true;
    bool surrender = false;

    Card player_hand[12];
    // Cards in hand:
    int player_count = 0;
    // Value of cards:
    int player;

    Card dealer_hand[12];
    int dealer_count = 0;
    int dealer;
    
    srand(time(NULL));

    initDeck(deck);
    
    printf("gamba Blackjack %.1f\nDealer must stand on 17\n%s", VERSION, moves);

    while (true) {
        if (new_game) {
            if (chips <= 0)
                break;

            shuffleDeck(deck);
            
            if (round > 1) {
                if (chip_hist != 0)
                    balance += (chips - chip_hist);


                putchar('\n');
                printf("---------------------\n");
                printf("W: %s%d%s | P: %s%d%s | L: %s%d%s\n",
                        green, win, reset,
                        yellow, push, reset,
                        red, loss, reset);

                if (streak) {
                    printf("Streak: %s%c%s - %s%d%s\n",
                            curr_streak == 'W' ? green : red , curr_streak, reset,
                            curr_streak == 'W' ? green : red , streak, reset);
                } else {
                    printf("Streak: None\n");
                }
                printf("---------------------\n\n");

                
                printf("%s<<%s Round %d %s>>%s\n",
                        cyan, reset, round, cyan, reset);

                printf("P/L  : %s%d%s\n", balance > 0 ? green : red, balance, reset);
            }
            
            printf("Chips: %s%d%s\nBet  > %s", cyan, chips, reset, cyan);
            bet = '\0';
            if (scanf("%d", &bet) != 1) {
                printf("%s", reset);
                break;
            }

            printf("%s", reset);
            if (bet <= 0 || bet > chips) {
                chip_hist = 0;
                putchar('\n');
                continue;
            }

            chip_hist = chips;
            chips    -= bet;

            player_count = 0;
            dealer_count = 0;
            player = 0;
            dealer = 0;

            dealer_hand[dealer_count] = pickCard(card, sizeof(card));
            dealer_count++;
            dealer = handValue(dealer_hand, dealer_count);

            sleep(1);
            
            printf("\nDealer:\n? Hidden\n%s\n\n", card);

            sleep(1);

            printf("Player:\n");
            
            for (int i = 0; i < 2; i++) {
                player_hand[player_count] = pickCard(card, sizeof(card));
                player_count++;
                player = handValue(player_hand, player_count);
                printf("%s\n", card);
            }

            printf("(Total: %s%d%s)\n\n", green, player, reset);

            puts("Players turn...");
                
            natural   = true;
            new_game  = false;
            surrender = false;
            
            round += 1;
        }

        printf("%s>>%s ", cyan, reset);
        if (scanf(" %c", &choice) != 1) {
            break;
        }

        if (choice == 'q') {
            break;
        }
        else if (choice == 'x' && natural) {
            natural   = false;
            surrender = true;
            choice    = 's';
        }
        else if (choice == 'h') {
            natural = false;
            
            printf("Drawing... ");
            fflush(stdout);
            sleep(1.5);
            
            player_hand[player_count] = pickCard(card, sizeof(card));
            player_count++;
            player = handValue(player_hand, player_count);

            printf("%s (%s%d%s)\n", card, player > 21 ? red : green, player, reset);
        }
        else if (choice == 'd' && natural) {
            if (chips >= bet) {
                natural = false;
                
                printf("Drawing... ");
                fflush(stdout);
                sleep(1.5);
                
                chips -= bet;
                bet   *= 2;
                
                player_hand[player_count] = pickCard(card, sizeof(card));
                player_count++;
                player = handValue(player_hand, player_count);
                
                printf("%s (%s%d%s)\n", card, player > 21 ? red : green, player, reset);
                choice = 's';
                
            } else {
                printf("\n%sNot enough chips!%s\n", yellow, reset);
                continue;
            }
        }

        if (player >= 21 || choice == 's') {
            if (player <= 21) {
                printf("\nDealers turn...\n");
                sleep(1);
                while (dealer < 17) {
                    dealer_hand[dealer_count] = pickCard(card, sizeof(card));
                    dealer_count++;
                    dealer = handValue(dealer_hand, dealer_count);
                    
                    printf("Drew... %s (%d)\n", card, dealer);
                    sleep(1);
                }
            }

            printf("\nResults...\nPlayer: %s%d%s | Dealer: %s%d%s\n",
                    cyan, player, reset, cyan, dealer, reset);

            sleep(1);
                    
            if (player > 21) {
                printf("%sPlayer busts!%s Lost %d chips.\n", red, reset, bet);
                streakCounter(LOSS);
                loss += 1;
            }
            else if (surrender) {
                if (dealer_count == 2 && dealer == 21) {
                    printf("%sDealer Blackjack!%s Lost %d chips.\n", red, reset, bet);
                    
                } else {
                    printf("%sPlayer surrenders!%s Lost %d chips.\n", yellow, reset, (bet / 2));
                    chips += (bet / 2);
                }
                streakCounter(LOSS);
                loss += 1;
            }
            else if (player == 21 && natural && dealer != 21) {
                printf("%sBlackjack! %sWon %d chips!\n", green, reset, (bet * 2));
                chips += (bet * 3);
                streakCounter(WIN);
                win += 1;
            }
            else if (dealer > 21) {
                printf("%sDealer busts!%s Won %d chips!\n", green, reset, bet);
                chips += (bet * 2);
                streakCounter(WIN);
                win += 1;
            }
            else if (player > dealer) {
                printf("%sWon %d chips!%s\n", green, bet, reset);
                chips += (bet * 2);
                streakCounter(WIN);
                win += 1;
            }
            else if (player < dealer) {
                printf("%sDealer wins!%s Lost %d chips.\n", red, reset, bet);
                streakCounter(LOSS);
                loss += 1;
                
            } else {
                printf("%sPush!%s Chips returned.\n", yellow, reset);
                chips += bet;
                push  += 1;
            }
            new_game = true;
        }
    }

    putchar('\n');
    
    if (chips <= 0)
        puts("Go home...");
    else
        puts("GG, come back");
        
    return 0;
}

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
