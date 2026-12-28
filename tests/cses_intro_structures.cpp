// SPDX-License-Identifier: MIT
#include <array>
#include <cassert>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include "introductory/constructive_sequences.hpp"
#include "introductory/exhaustive_search.hpp"
#include "introductory/grid_constructions.hpp"
#include "introductory/integer_sequences.hpp"
#include "strings/string_reordering.hpp"

void test_integer_sequences() {
    std::vector<std::uint64_t> trajectory;
    cp::for_each_collatz_value(3, [&](auto value) { trajectory.push_back(value); });
    assert((trajectory == std::vector<std::uint64_t>{3, 10, 5, 16, 8, 4, 2, 1}));
    assert(cp::missing_positive_integer(6, {3, 1, 6, 2, 5}) == 4);
    assert(cp::minimum_nondecreasing_increments({3, 2, 5, 1, 7}) == 5);
    assert(cp::number_spiral_value(2, 1) == 4);
    assert(cp::number_spiral_value(2, 3) == 8);
    assert(cp::number_spiral_value(3, 3) == 7);
    assert(cp::factorial_trailing_zeroes(100) == 24);
    assert(cp::can_empty_coin_piles(0, 0));
    assert(cp::can_empty_coin_piles(1, 2));
    assert(!cp::can_empty_coin_piles(1, 5));
    assert(cp::concatenated_positive_digit(189) == '9');
    assert(cp::concatenated_positive_digit(190) == '1');
    assert(cp::concatenated_positive_digit(191) == '0');
}

void test_constructive_sequences() {
    assert(!cp::nonconsecutive_permutation(3));
    assert((cp::nonconsecutive_permutation(4) == std::vector<int>{2, 4, 1, 3}));
    assert(!cp::equal_sum_partition(5));
    assert(cp::equal_sum_partition(3)->first == std::vector<int>{3});
    assert(!cp::raab_card_orders(10, 0, 1));
    const auto orders = cp::raab_card_orders(4, 1, 2);
    assert((orders && orders->second == std::vector<int>{2, 3, 1, 4}));
    assert(cp::reflected_gray_code(7) == 4);
    std::vector<std::pair<int, int>> moves;
    cp::for_each_hanoi_move(2, [&](int from, int to) { moves.emplace_back(from, to); });
    assert((moves == std::vector<std::pair<int, int>>{{1, 2}, {1, 3}, {2, 3}}));
}

void test_grid_constructions() {
    assert(cp::nonattacking_knight_pairs(1) == 0);
    assert(cp::nonattacking_knight_pairs(3) == 28);
    assert(cp::mex_grid_entry(2, 1) == 3);
    const auto distances = cp::corner_knight_distances(4);
    assert(distances[0] == 0 && distances[6] == 1 && distances[15] == 2);
    assert((cp::recolor_four_color_grid({"AA", "AA"}) == std::vector<std::string>{"BC", "CB"}));
}

void test_exhaustive_search() {
    assert(cp::minimum_weight_partition_difference({1, 2, 4}) == 1);
    assert(cp::minimum_weight_partition_difference({10, 7, 5, 2}) == 0);
    std::array<std::string, 8> board;
    board.fill("........");
    assert(cp::count_eight_queens(board, '*') == 92);
    board[0] = "********";
    assert(cp::count_eight_queens(board, '*') == 0);

    const std::string snake = "DDDDDRUUUUURDDDDDRUUUUURDDDDDRUUUUURDDDDDDLLLLLL";
    assert(cp::count_grid_path_descriptions(snake) == 1);
    const std::string early = std::string(6, 'D') + std::string(42, '?');
    assert(cp::count_grid_path_descriptions(early) == 0);
}

void test_string_reordering() {
    assert(cp::longest_equal_run("") == 0);
    assert(cp::longest_equal_run("ABBBAC") == 3);
    assert(cp::uppercase_palindrome_reorder("BAACB") == "ABCBA");
    assert(!cp::uppercase_palindrome_reorder("AB"));
    assert(cp::uppercase_adjacent_distinct_reorder("ABBBBBCDE") == "BABCBDBEB");
    assert(!cp::uppercase_adjacent_distinct_reorder("AAAB"));
    std::vector<std::string> words;
    cp::for_each_distinct_string_permutation("aba", [&](const auto& word) { words.push_back(word); });
    assert((words == std::vector<std::string>{"aab", "aba", "baa"}));
}

int main() {
    test_integer_sequences();
    test_constructive_sequences();
    test_grid_constructions();
    test_exhaustive_search();
    test_string_reordering();
}
