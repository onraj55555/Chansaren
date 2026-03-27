#include <stdio.h>
#include <stdlib.h>

#include "table.h"

#define EXPECT_TRUE(expr) do { \
    if (!(expr)) { \
        fprintf(stderr, "FAIL: %s at %s:%d\n", #expr, __FILE__, __LINE__); \
        return 1; \
    } \
} while (0)

#define EXPECT_EQ_INT(actual, expected) do { \
    int _actual = (actual); \
    int _expected = (expected); \
    if (_actual != _expected) { \
        fprintf(stderr, "FAIL: %s == %s (got %d, expected %d) at %s:%d\n", #actual, #expected, _actual, _expected, __FILE__, __LINE__); \
        return 1; \
    } \
} while (0)

#define EXPECT_EQ_SIZE(actual, expected) do { \
    size_t _actual = (actual); \
    size_t _expected = (expected); \
    if (_actual != _expected) { \
        fprintf(stderr, "FAIL: %s == %s (got %zu, expected %zu) at %s:%d\n", #actual, #expected, _actual, _expected, __FILE__, __LINE__); \
        return 1; \
    } \
} while (0)

static card_t make_card(int value, card_suit_t suit, card_t * next) {
    card_t card;
    card.value = value;
    card.color = suit;
    card.next = next;
    return card;
}

static int test_deck_score_chain_and_no_double_count(void) {
    card_deck_t deck;
    card_deck_init(&deck);

    card_t c7 = make_card(7, CARD_SUIT_HEARTS, NULL);
    card_t c2_mid = make_card(2, CARD_SUIT_CLUBS, &c7);
    card_t c2_head = make_card(2, CARD_SUIT_SPADES, &c2_mid);

    EXPECT_TRUE(card_deck_add_card(&deck, c7));
    EXPECT_TRUE(card_deck_add_card(&deck, c2_mid));
    EXPECT_TRUE(card_deck_add_card(&deck, c2_head));

    EXPECT_EQ_INT(card_deck_score(&deck), 28);

    card_deck_deinit(&deck);
    return 0;
}

static int test_deck_score_empty_deck(void) {
    card_deck_t deck;
    card_deck_init(&deck);

    EXPECT_EQ_INT(card_deck_score(&deck), 0);

    card_deck_deinit(&deck);
    return 0;
}

static int test_deck_score_single_card(void) {
    card_deck_t deck;
    card_deck_init(&deck);

    EXPECT_TRUE(card_deck_add_card(&deck, make_card(9, CARD_SUIT_HEARTS, NULL)));
    EXPECT_EQ_INT(card_deck_score(&deck), 9);

    card_deck_deinit(&deck);
    return 0;
}

static int test_deck_score_chain_plus_non_chain_card(void) {
    card_deck_t deck;
    card_deck_init(&deck);

    card_t tail7 = make_card(7, CARD_SUIT_HEARTS, NULL);
    card_t mid2 = make_card(2, CARD_SUIT_CLUBS, &tail7);
    card_t head2 = make_card(2, CARD_SUIT_SPADES, &mid2);
    card_t lone5 = make_card(5, CARD_SUIT_DIAMONDS, NULL);

    EXPECT_TRUE(card_deck_add_card(&deck, tail7));
    EXPECT_TRUE(card_deck_add_card(&deck, mid2));
    EXPECT_TRUE(card_deck_add_card(&deck, head2));
    EXPECT_TRUE(card_deck_add_card(&deck, lone5));

    EXPECT_EQ_INT(card_deck_score(&deck), 33);

    card_deck_deinit(&deck);
    return 0;
}

static int test_deck_score_multiple_independent_chains(void) {
    card_deck_t deck;
    card_deck_init(&deck);

    card_t a_tail4 = make_card(4, CARD_SUIT_HEARTS, NULL);
    card_t a_head3 = make_card(3, CARD_SUIT_DIAMONDS, &a_tail4);

    card_t b_tail2 = make_card(2, CARD_SUIT_CLUBS, NULL);
    card_t b_head5 = make_card(5, CARD_SUIT_SPADES, &b_tail2);

    card_t lone9 = make_card(9, CARD_SUIT_HEARTS, NULL);

    EXPECT_TRUE(card_deck_add_card(&deck, a_tail4));
    EXPECT_TRUE(card_deck_add_card(&deck, a_head3));
    EXPECT_TRUE(card_deck_add_card(&deck, b_tail2));
    EXPECT_TRUE(card_deck_add_card(&deck, b_head5));
    EXPECT_TRUE(card_deck_add_card(&deck, lone9));

    EXPECT_EQ_INT(card_deck_score(&deck), 31);

    card_deck_deinit(&deck);
    return 0;
}

static int test_single_ace_check(void) {
    card_deck_t deck;
    card_deck_init(&deck);

    EXPECT_TRUE(card_deck_add_card(&deck, make_card(1, CARD_SUIT_DIAMONDS, NULL)));
    EXPECT_TRUE(card_deck_is_single_ace(&deck));

    EXPECT_TRUE(card_deck_add_card(&deck, make_card(5, CARD_SUIT_HEARTS, NULL)));
    EXPECT_TRUE(!card_deck_is_single_ace(&deck));

    card_deck_deinit(&deck);
    return 0;
}

static int test_value_6_checks(void) {
    card_deck_t deck;
    card_deck_init(&deck);

    EXPECT_TRUE(card_deck_add_card(&deck, make_card(6, CARD_SUIT_HEARTS, NULL)));
    EXPECT_TRUE(card_deck_add_card(&deck, make_card(6, CARD_SUIT_DIAMONDS, NULL)));
    EXPECT_TRUE(card_deck_add_card(&deck, make_card(6, CARD_SUIT_CLUBS, NULL)));
    EXPECT_TRUE(card_deck_add_card(&deck, make_card(3, CARD_SUIT_SPADES, NULL)));

    EXPECT_EQ_INT(card_deck_count_value_6(&deck), 3);
    EXPECT_TRUE(card_deck_has_three_or_more_6s(&deck));

    card_deck_deinit(&deck);
    return 0;
}

static int test_consecutive_chain_found(void) {
    card_deck_t deck;
    card_deck_init(&deck);

    EXPECT_TRUE(card_deck_add_card(&deck, make_card(5, CARD_SUIT_HEARTS, NULL)));
    EXPECT_TRUE(card_deck_add_card(&deck, make_card(3, CARD_SUIT_DIAMONDS, NULL)));
    EXPECT_TRUE(card_deck_add_card(&deck, make_card(4, CARD_SUIT_CLUBS, NULL)));

    card_chain_info_t info = card_deck_find_consecutive_chain(&deck);
    EXPECT_EQ_INT(info.lowest, 3);
    EXPECT_EQ_INT(info.length, 3);

    card_deck_deinit(&deck);
    return 0;
}

static int test_consecutive_chain_not_found(void) {
    card_deck_t deck;
    card_deck_init(&deck);

    EXPECT_TRUE(card_deck_add_card(&deck, make_card(2, CARD_SUIT_HEARTS, NULL)));
    EXPECT_TRUE(card_deck_add_card(&deck, make_card(5, CARD_SUIT_DIAMONDS, NULL)));
    EXPECT_TRUE(card_deck_add_card(&deck, make_card(9, CARD_SUIT_CLUBS, NULL)));

    card_chain_info_t info = card_deck_find_consecutive_chain(&deck);
    EXPECT_EQ_INT(info.lowest, -1);
    EXPECT_EQ_INT(info.length, -1);

    card_deck_deinit(&deck);
    return 0;
}

static int test_table_two_7s_check(void) {
    card_table_t table;
    card_table_init(&table);

    card_deck_t d0;
    card_deck_t d1;
    card_deck_init(&d0);
    card_deck_init(&d1);

    EXPECT_TRUE(card_deck_add_card(&d0, make_card(7, CARD_SUIT_HEARTS, NULL)));
    EXPECT_TRUE(card_deck_add_card(&d1, make_card(7, CARD_SUIT_DIAMONDS, NULL)));
    EXPECT_TRUE(card_table_add_deck(&table, &d0));
    EXPECT_TRUE(card_table_add_deck(&table, &d1));

    EXPECT_EQ_INT(card_table_count_value(&table, 7), 2);
    EXPECT_TRUE(card_table_has_two_7s(&table));

    card_deck_deinit(&d0);
    card_deck_deinit(&d1);
    card_table_deinit(&table);
    return 0;
}

static int test_table_find_12_13_indexes_success(void) {
    card_table_t table;
    card_table_init(&table);

    card_deck_t d0;
    card_deck_t d1;
    card_deck_t d2;
    card_deck_init(&d0);
    card_deck_init(&d1);
    card_deck_init(&d2);

    EXPECT_TRUE(card_deck_add_card(&d0, make_card(12, CARD_SUIT_HEARTS, NULL)));
    EXPECT_TRUE(card_deck_add_card(&d1, make_card(13, CARD_SUIT_DIAMONDS, NULL)));
    EXPECT_TRUE(card_deck_add_card(&d2, make_card(8, CARD_SUIT_CLUBS, NULL)));

    EXPECT_TRUE(card_table_add_deck(&table, &d0));
    EXPECT_TRUE(card_table_add_deck(&table, &d1));
    EXPECT_TRUE(card_table_add_deck(&table, &d2));

    card_table_deck_index_list_t indexes = card_table_find_12_13_deck_indexes(&table);
    EXPECT_EQ_SIZE(indexes.count, 2);
    EXPECT_EQ_SIZE(indexes.indexes[0], 0);
    EXPECT_EQ_SIZE(indexes.indexes[1], 1);

    card_table_deck_index_list_deinit(&indexes);
    card_deck_deinit(&d0);
    card_deck_deinit(&d1);
    card_deck_deinit(&d2);
    card_table_deinit(&table);
    return 0;
}

static int test_table_find_12_13_indexes_empty_when_same_deck_only(void) {
    card_table_t table;
    card_table_init(&table);

    card_deck_t d0;
    card_deck_init(&d0);

    EXPECT_TRUE(card_deck_add_card(&d0, make_card(12, CARD_SUIT_HEARTS, NULL)));
    EXPECT_TRUE(card_deck_add_card(&d0, make_card(13, CARD_SUIT_DIAMONDS, NULL)));
    EXPECT_TRUE(card_table_add_deck(&table, &d0));

    card_table_deck_index_list_t indexes = card_table_find_12_13_deck_indexes(&table);
    EXPECT_EQ_SIZE(indexes.count, 0);
    EXPECT_TRUE(indexes.indexes == NULL);

    card_table_deck_index_list_deinit(&indexes);
    card_deck_deinit(&d0);
    card_table_deinit(&table);
    return 0;
}

int main(void) {
    if (test_deck_score_empty_deck()) return 1;
    if (test_deck_score_single_card()) return 1;
    if (test_deck_score_chain_and_no_double_count()) return 1;
    if (test_deck_score_chain_plus_non_chain_card()) return 1;
    if (test_deck_score_multiple_independent_chains()) return 1;
    if (test_single_ace_check()) return 1;
    if (test_value_6_checks()) return 1;
    if (test_consecutive_chain_found()) return 1;
    if (test_consecutive_chain_not_found()) return 1;
    if (test_table_two_7s_check()) return 1;
    if (test_table_find_12_13_indexes_success()) return 1;
    if (test_table_find_12_13_indexes_empty_when_same_deck_only()) return 1;

    printf("All tests passed.\n");
    return 0;
}
