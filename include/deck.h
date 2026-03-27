#ifndef DECK_H_
#define DECK_H_

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "card.h"

typedef struct card_deck_t {
    card_t * cards;
    size_t size;
    size_t capacity;
} card_deck_t;

typedef struct card_chain_info_t {
    int lowest;
    int length;
} card_chain_info_t;

static inline int card_value_compare(const void * a, const void * b) {
    int av = *(const int *)a;
    int bv = *(const int *)b;
    if (av < bv) {
        return -1;
    }
    if (av > bv) {
        return 1;
    }
    return 0;
}

static inline void card_deck_init(card_deck_t * deck) {
    deck->cards = NULL;
    deck->size = 0;
    deck->capacity = 0;
}

static inline void card_deck_deinit(card_deck_t * deck) {
    free(deck->cards);
    deck->cards = NULL;
    deck->size = 0;
    deck->capacity = 0;
}

static inline int card_deck_add_card(card_deck_t * deck, card_t card) {
    if (deck->size == deck->capacity) {
        size_t new_capacity = deck->capacity == 0 ? 4 : deck->capacity * 2;
        card_t * new_cards = (card_t *)realloc(deck->cards, new_capacity * sizeof(card_t));
        if (new_cards == NULL) {
            return 0;
        }
        deck->cards = new_cards;
        deck->capacity = new_capacity;
    }

    deck->cards[deck->size] = card;
    deck->size++;
    return 1;
}

static inline int card_deck_clone(const card_deck_t * src, card_deck_t * dst) {
    dst->cards = NULL;
    dst->size = 0;
    dst->capacity = 0;

    if (src->size == 0) {
        return 1;
    }

    dst->cards = (card_t *)malloc(src->size * sizeof(card_t));
    if (dst->cards == NULL) {
        return 0;
    }

    for (size_t i = 0; i < src->size; i++) {
        dst->cards[i] = src->cards[i];
    }

    dst->size = src->size;
    dst->capacity = src->size;
    return 1;
}

static inline int card_chain_product(const card_t * card) {
    const card_t * node = card;

    int product = 1;
    int depth = 0;
    while (node != NULL) {
        product *= node->value;
        node = node->next;
        depth++;

        if (depth > 64) {
            break;
        }
    }

    return product;
}

static inline int card_matches(const card_t * a, const card_t * b) {
    return a->value == b->value && a->color == b->color;
}

static inline int card_is_referenced_in_other_chain(const card_deck_t * deck, size_t card_index) {
    const card_t * target = &deck->cards[card_index];

    for (size_t i = 0; i < deck->size; i++) {
        if (i == card_index) {
            continue;
        }

        const card_t * node = deck->cards[i].next;
        int depth = 0;
        while (node != NULL) {
            if (node == target || card_matches(node, target)) {
                return 1;
            }

            node = node->next;
            depth++;
            if (depth > 64) {
                break;
            }
        }
    }

    return 0;
}

static inline int card_deck_score(const card_deck_t * deck) {
    int score = 0;
    for (size_t i = 0; i < deck->size; i++) {
        if (card_is_referenced_in_other_chain(deck, i)) {
            continue;
        }

        if (deck->cards[i].next != NULL) {
            score += card_chain_product(&deck->cards[i]);
        } else {
            score += deck->cards[i].value;
        }
    }
    return score;
}

static inline int card_deck_is_single_ace(const card_deck_t * deck) {
    return deck->size == 1 && deck->cards[0].value == 1;
}

static inline int card_deck_count_value_6(const card_deck_t * deck) {
    int count = 0;
    for (size_t i = 0; i < deck->size; i++) {
        if (deck->cards[i].value == 6) {
            count++;
        }
    }
    return count;
}

static inline int card_deck_has_three_or_more_6s(const card_deck_t * deck) {
    return card_deck_count_value_6(deck) >= 3;
}

static inline card_chain_info_t card_deck_find_consecutive_chain(const card_deck_t * deck) {
    card_chain_info_t result;
    result.lowest = -1;
    result.length = -1;

    if (deck->size < 2) {
        return result;
    }

    int * values = (int *)malloc(deck->size * sizeof(int));
    if (values == NULL) {
        return result;
    }

    for (size_t i = 0; i < deck->size; i++) {
        values[i] = deck->cards[i].value;
    }

    qsort(values, deck->size, sizeof(int), card_value_compare);

    int best_lowest = -1;
    int best_length = 0;

    int current_lowest = values[0];
    int current_length = 1;

    for (size_t i = 1; i < deck->size; i++) {
        if (values[i] == values[i - 1]) {
            continue;
        }

        if (values[i] == values[i - 1] + 1) {
            current_length++;
        } else {
            if (current_length > best_length) {
                best_length = current_length;
                best_lowest = current_lowest;
            }
            current_lowest = values[i];
            current_length = 1;
        }
    }

    if (current_length > best_length) {
        best_length = current_length;
        best_lowest = current_lowest;
    }

    free(values);

    if (best_length >= 2) {
        result.lowest = best_lowest;
        result.length = best_length;
    }

    return result;
}

static inline void card_deck_print(FILE * out, const card_deck_t * deck) {
    fprintf(out, "Deck{ size=%zu, capacity=%zu, cards=[", deck->size, deck->capacity);
    for (size_t i = 0; i < deck->size; i++) {
        if (i > 0) {
            fprintf(out, ", ");
        }
        card_print(out, &deck->cards[i]);
    }
    fprintf(out, "] }");
}

#endif
