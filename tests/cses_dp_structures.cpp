// SPDX-License-Identifier: MIT
#include <cassert>
#include <string>
#include <vector>

#include "dynamic-programming/counting_recurrences.hpp"
#include "dynamic-programming/digit_dp.hpp"
#include "dynamic-programming/domino_tilings.hpp"
#include "dynamic-programming/grid_path_dp.hpp"
#include "dynamic-programming/interval_dp.hpp"
#include "dynamic-programming/longest_common_subsequence.hpp"
#include "dynamic-programming/subset_dp.hpp"

void test_counting_recurrences() {
    assert(cp::coin_sum_count<97>(6, {2, 4}, true) == 3);
    assert(cp::coin_sum_count<97>(6, {2, 4}, false) == 2);
    assert(cp::coin_sum_count<1>(0, {1}, false) == 0);
    assert(cp::coin_sum_count<97>(0, {}, true) == 1);
    assert(cp::adjacent_difference_one_count<97>({1, 0, 3}, 3) == 1);
    assert(cp::adjacent_difference_one_count<97>({1, 3}, 3) == 0);
    assert(cp::adjacent_difference_one_count<97>({0, 0}, 3) == 7);
    assert((cp::two_column_tower_counts<97>(3) == std::vector<std::uint32_t>{1, 2, 8, 34}));
}

void test_digit_dp() {
    assert(cp::minimum_digit_subtractions(0) == 0);
    assert(cp::minimum_digit_subtractions(27) == 5);
    std::uint64_t count = 0;
    for (unsigned n = 0; n < 3000; ++n) {
        const auto text = std::to_string(n);
        bool valid = true;
        for (std::size_t i = 1; i < text.size(); ++i) valid &= text[i - 1] != text[i];
        count += valid;
        assert(cp::count_adjacent_distinct_digits(n) == count);
    }
}

void test_domino_tilings() {
    assert(cp::domino_tiling_count<97>(0, 5) == 1);
    assert(cp::domino_tiling_count<97>(1, 1) == 0);
    assert(cp::domino_tiling_count<97>(3, 2) == 3);
    assert(cp::domino_tiling_count<97>(2, 3) == 3);
    assert(cp::domino_tiling_count<97>(4, 4) == 36);
}

void test_grid_path_dp() {
    assert(cp::monotone_grid_path_count<97>({"."}, '*') == 1);
    assert(cp::monotone_grid_path_count<97>({"*"}, '*') == 0);
    assert(cp::monotone_grid_path_count<97>({"...", ".*.", "..."}, '*') == 2);
    assert(cp::monotone_grid_path_count<97>({"...", "..."}, '*') == 3);
    assert(cp::lexicographic_grid_path({}) == "");
    assert(cp::lexicographic_grid_path({"ABC"}) == "ABC");
    assert(cp::lexicographic_grid_path({"AAB", "AAC", "AAZ"}) == "AAAAZ");
    assert(cp::lexicographic_grid_path({"ABZ", "ACA"}) == "AACA");
}

void test_interval_dp() {
    assert(cp::minimum_rectangle_square_cuts(3, 3) == 0);
    assert(cp::minimum_rectangle_square_cuts(1, 500) == 499);
    assert(cp::minimum_rectangle_square_cuts(3, 5) == 3);
    assert(cp::optimal_end_removal_score({-7, -8, -1}) == -9);
    assert(cp::optimal_end_removal_score({}) == 0);
    assert(cp::maximum_closed_interval_reward({{1, 2, 7}, {2, 3, 8}, {3, 3, 10}}) == 17);
    assert(cp::maximum_closed_interval_reward({{1, 1, -5}}) == 0);
}

void test_lcs_reconstruction() {
    const std::vector<int> first{9, 3, 3, 4}, second{3, 3, 1, 4};
    assert((cp::longest_common_subsequence(first, second) == std::vector<int>{3, 3, 4}));
    assert(cp::longest_common_subsequence(first, std::vector<int>{2}).empty());
    assert(cp::longest_common_subsequence(std::vector<int>{}, second).empty());
}

void test_subset_dp() {
    assert((cp::subset_sum_reachable(5, {2, 2, 3}) == std::vector<unsigned char>{1, 0, 1, 1, 1, 1}));
    assert(cp::subset_sum_count<97>(3, {0, 1, 2, 3}) == 4);
    assert(cp::subset_sum_count<97>(0, {}) == 1);
    assert(cp::minimum_subset_bins({}, 10) == 0);
    assert(cp::minimum_subset_bins({2, 8, 3, 7, 5}, 10) == 3);
    assert(cp::minimum_subset_bins({11}, 10) == -1);
}

int main() {
    test_counting_recurrences();
    test_digit_dp();
    test_domino_tilings();
    test_grid_path_dp();
    test_interval_dp();
    test_lcs_reconstruction();
    test_subset_dp();
}
