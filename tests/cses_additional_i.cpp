// SPDX-License-Identifier: MIT
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <string>
#include <vector>

#include "data-structures/order_update_metrics.hpp"
#include "geometry/nearest_manhattan.hpp"
#include "graphs/prefix_sum_constraints.hpp"
#include "graphs/state_puzzles.hpp"
#include "mathematics/additional_counting.hpp"
#include "sorting-searching/interval_array_counts.hpp"
#include "sorting-searching/permutation_tools.hpp"
#include "sorting-searching/prefix_averages.hpp"
#include "strings/balanced_substrings.hpp"

namespace {
constexpr std::uint32_t mod = 1'000'000'007;
}

void test_order_update_metrics() {
    cp::RankedStackWeights stack(4);
    assert(stack.add(2, true) == '>');
    assert(stack.add(3, false) == '<');
    assert(stack.add(0, true) == '?');
    cp::BinaryRunTracker bits("001011");
    assert(bits.flip(2) == 4);
    assert(bits.flip(0) == 3);
    cp::BinaryRunTracker singleton("1");
    assert(singleton.flip(0) == 1 && singleton.flip(0) == 1);
}

void test_nearest_manhattan() {
    const auto distances = cp::nearest_manhattan_distances({{0, 0}, {5, -3}},
        {{0, 8}, {-4, 0}, {5, 0}, {-5, -3}, {5, -3}, {0, -3}});
    assert((distances == std::vector<std::int64_t>{8, 4, 3, 8, 0, 3}));
}

void test_prefix_sum_constraints() {
    const auto solution = cp::realize_subarray_sums(4, {{0, 2, -8}, {1, 3, 11}, {3, 4, 5}});
    assert(solution && (*solution)[0] + (*solution)[1] == -8);
    assert((*solution)[1] + (*solution)[2] == 11 && (*solution)[3] == 5);
    assert(!cp::realize_subarray_sums(3, {{0, 1, 7}, {1, 3, 9}, {0, 3, 12}}));
}

void test_state_puzzles() {
    assert(cp::adjacent_board_swap_distance({1, 2, 3, 4, 5, 6, 7, 8, 9}) == 0);
    assert(cp::adjacent_board_swap_distance({2, 1, 3, 4, 5, 6, 7, 8, 9}) == 1);
    const auto solved = cp::sort_letter_pairs("AB..BA");
    assert(solved && solved->size() == 2 && solved->back() == "A..ABB");
    assert(!cp::sort_letter_pairs("ABAB.."));
    assert(cp::sort_letter_pairs("ABBABAABB..A"));
    assert(!cp::can_measure_in_first(6, 10, 3));
    assert(!cp::minimum_water_movement(6, 10, 3));
    assert(cp::minimum_water_movement(5, 3, 4)->cost == 19);
    assert(cp::minimum_water_movement(3, 5, 0)->moves.empty());
}

void test_additional_counting() {
    assert(cp::multiplication_table_median(3) == 3);
    assert(cp::adjacent_lcm_array_count<mod>(3, 4) == 11);
    assert(cp::adjacent_lcm_array_count<mod>(1'000'000'000, 1) == 1);
    assert(cp::square_product_subset_count<mod>({2, 2, 3, 6}) == 4);
    assert(cp::square_product_subset_count<mod>({1, 1, 1}) == 8);
    assert(cp::subsets_with_average<mod>({1, 1, 2, 3, 4}, 2) == 7);
    assert((cp::decimal_digit_frequencies(12) ==
        std::array<std::uint64_t, 10>{1, 5, 2, 1, 1, 1, 1, 1, 1, 1}));
    assert(cp::last_number_with_digit_budget(5) == 12);
    const auto list = cp::reconstruct_pair_sums(4, {4, 6, 4, 4, 6, 6}, 1'000'000'000);
    assert(list && list->size() == 4);
    std::vector<std::int64_t> sums;
    for (std::size_t i = 0; i < list->size(); ++i) {
        for (std::size_t j = i + 1; j < list->size(); ++j) sums.push_back((*list)[i] + (*list)[j]);
    }
    std::sort(sums.begin(), sums.end());
    assert((sums == std::vector<std::int64_t>{4, 4, 4, 6, 6, 6}));
    assert(!cp::reconstruct_pair_sums(3, {2, 2, 9}, 100));
}

void test_interval_array_counts() {
    assert(cp::distinct_subarray_value_sum({1, 2, 3, 1, 1}) == 29);
    assert(cp::distinct_segment_partition_count<mod>({1, 2, 1, 3}) == 6);
    assert(cp::distinct_segment_partition_count<mod>({1, 1, 1}) == 1);
    assert(cp::minimum_circular_sum_segments({1, 1, 1, 4, 3}, 6) == 2);
    assert(cp::largest_histogram_rectangle({4, 1, 5, 3, 3, 2, 4, 1}) == 10);
    assert(cp::largest_histogram_rectangle({1'000'000'000, 1'000'000'000, 1'000'000'000}) ==
        3'000'000'000LL);
    assert(cp::largest_clear_grid_rectangle({"...","...","**."}, '.') == 6);
}

void test_permutation_tools() {
    assert(cp::bubble_sort_rounds({3, 2, 4, 1, 4}) == 3);
    assert((cp::after_bubble_sort_rounds({3, 2, 4, 1, 4}, 2) == std::vector<int>{2, 1, 3, 4, 4}));
    assert((cp::lexicographic_beautiful_permutation(9) == std::vector<int>{1, 3, 5, 2, 4, 7, 9, 6, 8}));
    assert(!cp::lexicographic_beautiful_permutation(3));
    assert(cp::pyramid_array_swap_count({2, 1, 5, 3}) == 1);
    assert((cp::permutation_sorting_costs({6, 7, 1, 5, 4, 0, 2, 3}) == std::array<std::int64_t, 4>{20, 6, 5, 6}));
    assert((cp::permutation_common_subsequence({2, 0, 1}, {0, 2, 1, 3}).size() == 2));
}

void test_prefix_averages() {
    assert((cp::maximum_suffix_average_lengths({1, 6, 4, 6, 2, 5, 5}) ==
        std::vector<std::size_t>{1, 1, 2, 1, 4, 1, 2}));
    assert((cp::maximum_suffix_average_lengths({7, 7, 7}) == std::vector<std::size_t>{1, 2, 3}));
    assert((cp::maximum_average_prefix_pair({1, 5, 5, 2}, {8, 1, 1, 1}) ==
        std::pair<std::size_t, std::size_t>{3, 1}));
}

void test_balanced_substrings() {
    assert(cp::shortest_missing_subsequence("AAAA", "ACGT") == "C");
    assert(cp::shortest_missing_subsequence("ACGTACGT", "ACGT").size() == 3);
    assert(cp::balanced_alphabet_substring_count("abccabab") == 5);
    assert(cp::balanced_alphabet_substring_count("aaa") == 6);
}

int main() {
    test_order_update_metrics();
    test_nearest_manhattan();
    test_prefix_sum_constraints();
    test_state_puzzles();
    test_additional_counting();
    test_interval_array_counts();
    test_permutation_tools();
    test_prefix_averages();
    test_balanced_substrings();
}
