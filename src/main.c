#define ALLOCATOR_HEAP_ALLOCATOR
#include "allocator.h"
#include "table.h"

int main(void) {
    card_deck_t deck;
    card_deck_init(&deck);

    card_table_t table;
    card_table_init(&table);

    card_t first_card = {
        .value = 7,
        .color = CARD_SUIT_HEARTS,
        .next = NULL
    };

    card_t second_card = {
        .value = 2,
        .color = CARD_SUIT_HEARTS,
        .next = &first_card
    };

    card_t third_card = {
        .value = 2,
        .color = CARD_SUIT_HEARTS,
        .next = &second_card
    };

    if (!card_deck_add_card(&deck, first_card)) {
        fprintf(stderr, "failed to add card to deck\n");
        return 1;
    }

    if (!card_deck_add_card(&deck, second_card)) {
        fprintf(stderr, "failed to add card to deck\n");
        return 1;
    }

    if (!card_deck_add_card(&deck, third_card)) {
        fprintf(stderr, "failed to add card to deck\n");
        return 1;
    }

    // card_print(stdout, &deck.cards[0]);
    // printf("\n");
    // card_deck_print(stdout, &deck);
    // printf("\n");
    printf("Deck score: %d\n", card_deck_score(&deck));

    if (!card_table_add_deck(&table, &deck)) {
        fprintf(stderr, "failed to add deck to table\n");
        card_deck_deinit(&deck);
        return 1;
    }

    if (!card_table_add_deck(&table, &deck)) {
        fprintf(stderr, "failed to add deck to table\n");
        card_deck_deinit(&deck);
        return 1;
    }

    // card_table_print(stdout, &table);
    // printf("\n");

    card_deck_deinit(&deck);
    card_table_deinit(&table);

    return 0;
}
