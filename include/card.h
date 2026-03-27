#ifndef CARD_H_
#define CARD_H_

#include <stdio.h>

typedef enum card_suit_t {
    CARD_SUIT_HEARTS,
    CARD_SUIT_DIAMONDS,
    CARD_SUIT_CLUBS,
    CARD_SUIT_SPADES
} card_suit_t;

typedef struct card_t {
    int value;
    card_suit_t color;
    struct card_t * next;
} card_t;

static inline const char * card_suit_to_string(card_suit_t suit) {
    switch (suit) {
        case CARD_SUIT_HEARTS:
            return "Hearts";
        case CARD_SUIT_DIAMONDS:
            return "Diamonds";
        case CARD_SUIT_CLUBS:
            return "Clubs";
        case CARD_SUIT_SPADES:
            return "Spades";
        default:
            return "Unknown";
    }
}

static inline void card_print_recursive(FILE * out, const card_t * card, int depth) {
    if (card == NULL) {
        fprintf(out, "NULL");
        return;
    }

    if (depth > 64) {
        fprintf(out, "...");
        return;
    }

    fprintf(out, "Card{ value=%d, suit=%s, next=", card->value, card_suit_to_string(card->color));
    card_print_recursive(out, card->next, depth + 1);
    fprintf(out, " }");
}

static inline void card_print(FILE * out, const card_t * card) {
    card_print_recursive(out, card, 0);
}

#endif