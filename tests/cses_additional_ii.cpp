// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <string>
#include <vector>

#include "dynamic-programming/bounded_selection.hpp"
#include "dynamic-programming/grid_histogram_distribution.hpp"
#include "graphs/grid_assignment.hpp"
#include "mathematics/decimal_digit_removal.hpp"
#include "mathematics/lattice_motion.hpp"
#include "numerical-algorithms/subset_and_substring_distributions.hpp"
#include "sorting-searching/partition_optimization.hpp"
#include "sorting-searching/permutation_sort_witnesses.hpp"
#include "sorting-searching/subset_sum_enumeration.hpp"
#include "strings/subsequence_construction.hpp"

namespace {
constexpr std::uint32_t mod = 1'000'000'007;
}

void test_lattice_motion() {
    const auto ball = cp::reflected_ball_position(3, 3, 1'000'000'000'000'000'000ULL);
    assert(ball.row == 0 && ball.column == 0 && ball.turns == 500'000'000'000'000'000ULL);
    const auto cycle = cp::reflected_ball_cycle(13, 19);
    assert(cycle.steps == 72 && cycle.visited == 36);
    assert(cp::infinite_knight_distance(2, 2) == 4);
    assert(cp::infinite_knight_distance(1, 0) == 3);
    assert(cp::mex_grid_value(2, 4) == 6);
}

void test_decimal_digit_removal() {
    std::vector<unsigned> dp(10001, 0);
    for (unsigned value = 1; value < dp.size(); ++value) {
        dp[value] = value;
        for (unsigned digits = value; digits; digits /= 10) {
            if (const auto digit = digits % 10) dp[value] = std::min(dp[value], 1 + dp[value - digit]);
        }
        assert(cp::minimum_digit_subtractions(value) == dp[value]);
    }
}

void test_binary_subsequence_construction() {
    assert(cp::shortest_binary_subsequence_count_word(0).empty());
    assert(cp::shortest_binary_subsequence_count_word(6).size() == 3);
    for (unsigned count : {1, 53, 997, 999999, 1000000}) {
        unsigned ending[2]{};
        for (char bit : cp::shortest_binary_subsequence_count_word(count)) {
            ending[bit - '0'] = ending[0] + ending[1] + 1;
        }
        assert(ending[0] + ending[1] == count);
    }
}

void test_subset_sum_enumeration() {
    assert((cp::smallest_subset_sums({-3, 1, 3}, 8) == std::vector<std::int64_t>{-3, -2, 0, 0, 1, 1, 3, 4}));
    assert((cp::smallest_fixed_subset_sums({-3, -3, 1}, 2, 3) == std::vector<std::int64_t>{-6, -2, -2}));
    const std::vector<std::uint64_t> values{1, 2, 4, 7};
    const auto [a, b] = cp::equal_sum_disjoint_subset_masks(values);
    std::uint64_t left = 0, right = 0;
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (a >> i & 1) left += values[i];
        if (b >> i & 1) right += values[i];
    }
    assert((a & b) == 0 && left == 7 && right == 7);
}

void test_partition_optimization() {
    assert(cp::isotonic_l1_cost({3, 8, 5, 6, 5}) == 4);
    assert(cp::circular_redistribution_cost({5, 0, 0}, {0, 0, 5}) == 5);
    assert(cp::best_disjoint_role_assignment({{3, 7}, {9, 8}, {1, 5}, {4, 2}}, 2, 1) == 20);
    assert(cp::minimum_stick_division_cost({2, 3, 3}) == 13);
    assert((cp::stick_partition_differences({7, 3, 2}, 3) == std::vector<int>{2, 1, 2}));
    assert((cp::minimum_pairing_costs({1, 4, 5, 8, 9, 12}) == std::vector<std::int64_t>{1, 2, 9}));
}

void test_permutation_sort_witnesses() {
    const std::vector<std::size_t> permutation{1, 2, 0};
    auto values = permutation;
    const auto rounds = cp::permutation_swap_rounds(values);
    assert(rounds.size() == 2);
    for (const auto& round : rounds) for (const auto& [a, b] : round) std::swap(values[a], values[b]);
    assert(std::is_sorted(values.begin(), values.end()));
    values = permutation;
    for (const auto& [a, b] : cp::permutation_sort_reversals(values)) {
        std::reverse(values.begin() + a, values.begin() + b);
    }
    assert(std::is_sorted(values.begin(), values.end()));
    assert(!cp::two_stack_sort_assignment({1, 2, 3, 0}));
    assert(cp::two_stack_sort_assignment({1, 2, 0, 4, 3}));
}

void test_grid_assignment() {
    const auto cover = cp::minimum_grid_line_cover({"..o", "o.o", "..."}, 'o');
    assert(cover.rows.size() + cover.columns.size() == 2);
    assert(cp::recolor_three_letter_grid({"C"}).value()[0] != "C");
    assert(!cp::maximum_weight_grid_selection({1, 2}, {1, 1}, {{0, 0}, {0, 0}}));
    assert(cp::maximum_weight_grid_selection({1, 1}, {1, 1}, {{9, 8}, {8, 0}})->weight == 16);
}

void test_grid_histogram_distribution() {
    const auto count = cp::clear_rectangle_size_distribution({"...", ".**", "..."}, '.');
    assert((count == std::vector<std::vector<std::int64_t>>{{7, 4, 2}, {2, 0, 0}, {1, 0, 0}}));
    assert(cp::two_row_coin_redistribution_cost({0, 1, 0, 1}, {2, 0, 1, 3}) == 5);
}

void test_bounded_selection() {
    assert(cp::component_group_sizes(5, {{0, 1}, {1, 2}, {0, 4}}) == "10011");
    assert(cp::component_group_sizes(65, {}) == std::string(65, '1'));
    assert(!cp::zero_difference_operations({1, 2, 9}));
    assert(cp::zero_difference_operations({65, 128, 63})->size() == 2);
    assert(cp::bounded_knapsack_value(10, {{2, 8, 3}, {6, 5, 5}, {3, 4, 2}}) == 28);
    assert(cp::bounded_group_spread_partitions<mod>({2, 5, 3}, 2) == 3);
    assert(cp::bounded_group_spread_partitions<mod>({1, 1, 1, 1}, 0) == 15);
}

void test_subset_and_substring_distributions() {
    assert((cp::subset_gcd_distribution<mod>({5, 4, 4, 2, 3}) == std::vector<std::uint32_t>{0, 22, 4, 1, 3, 1}));
    assert((cp::binary_substring_ones_distribution("101") == std::vector<std::uint64_t>{1, 4, 1, 0}));
    const auto zeros = cp::binary_substring_ones_distribution(std::string(100000, '0'));
    assert(zeros[0] == 5'000'050'000ULL && zeros[1] == 0);
}

int main() {
    test_lattice_motion();
    test_decimal_digit_removal();
    test_binary_subsequence_construction();
    test_subset_sum_enumeration();
    test_partition_optimization();
    test_permutation_sort_witnesses();
    test_grid_assignment();
    test_grid_histogram_distribution();
    test_bounded_selection();
    test_subset_and_substring_distributions();
}
