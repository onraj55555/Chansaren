#ifndef TABLE_H_
#define TABLE_H_

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "deck.h"

typedef struct card_table_t {
    card_deck_t * decks;
    size_t size;
    size_t capacity;
} card_table_t;

typedef struct card_table_deck_index_list_t {
    size_t * indexes;
    size_t count;
} card_table_deck_index_list_t;

static inline void card_table_init(card_table_t * table) {
    table->decks = NULL;
    table->size = 0;
    table->capacity = 0;
}

static inline void card_table_deinit(card_table_t * table) {
    for (size_t i = 0; i < table->size; i++) {
        card_deck_deinit(&table->decks[i]);
    }

    free(table->decks);
    table->decks = NULL;
    table->size = 0;
    table->capacity = 0;
}

static inline int card_table_add_deck(card_table_t * table, const card_deck_t * deck) {
    if (table->size == table->capacity) {
        size_t new_capacity = table->capacity == 0 ? 4 : table->capacity * 2;
        card_deck_t * new_decks = (card_deck_t *)realloc(table->decks, new_capacity * sizeof(card_deck_t));
        if (new_decks == NULL) {
            return 0;
        }
        table->decks = new_decks;
        table->capacity = new_capacity;
    }

    if (!card_deck_clone(deck, &table->decks[table->size])) {
        return 0;
    }

    table->size++;
    return 1;
}

static inline int card_table_count_value(const card_table_t * table, const int value) {
    int count = 0;
    for (size_t i = 0; i < table->size; i++) {
        const card_deck_t * deck = &table->decks[i];
        for (size_t j = 0; j < deck->size; j++) {
            if (deck->cards[j].value == value) {
                count++;
            }
        }
    }
    return count;
}

static inline int card_table_has_two_7s(const card_table_t * table) {
    return card_table_count_value(table, 7) >= 2;
}

static inline void card_table_deck_index_list_deinit(card_table_deck_index_list_t * list) {
    free(list->indexes);
    list->indexes = NULL;
    list->count = 0;
}

static inline card_table_deck_index_list_t card_table_find_12_13_deck_indexes(const card_table_t * table) {
    card_table_deck_index_list_t result;
    result.indexes = NULL;
    result.count = 0;

    if (table->size == 0) {
        return result;
    }

    unsigned char * has_12 = (unsigned char *)calloc(table->size, sizeof(unsigned char));
    unsigned char * has_13 = (unsigned char *)calloc(table->size, sizeof(unsigned char));
    if (has_12 == NULL || has_13 == NULL) {
        free(has_12);
        free(has_13);
        return result;
    }

    for (size_t i = 0; i < table->size; i++) {
        const card_deck_t * deck = &table->decks[i];
        for (size_t j = 0; j < deck->size; j++) {
            if (deck->cards[j].value == 12) {
                has_12[i] = 1;
            }
            if (deck->cards[j].value == 13) {
                has_13[i] = 1;
            }
        }
    }

    int has_12_13_in_different_decks = 0;
    for (size_t i = 0; i < table->size && !has_12_13_in_different_decks; i++) {
        for (size_t j = 0; j < table->size; j++) {
            if (i != j && has_12[i] && has_13[j]) {
                has_12_13_in_different_decks = 1;
                break;
            }
        }
    }

    if (!has_12_13_in_different_decks) {
        free(has_12);
        free(has_13);
        return result;
    }

    result.indexes = (size_t *)malloc(table->size * sizeof(size_t));
    if (result.indexes == NULL) {
        free(has_12);
        free(has_13);
        return result;
    }

    for (size_t i = 0; i < table->size; i++) {
        if (has_12[i] || has_13[i]) {
            result.indexes[result.count] = i;
            result.count++;
        }
    }

    free(has_12);
    free(has_13);
    return result;
}

static inline void card_table_print(FILE * out, const card_table_t * table) {
    fprintf(out, "Table{ decks=%zu, capacity=%zu", table->size, table->capacity);
    for (size_t i = 0; i < table->size; i++) {
        fprintf(out, "\n  deck[%zu] = ", i);
        card_deck_print(out, &table->decks[i]);
    }
    fprintf(out, "\n}");
}

#endif
