// SPDX-License-Identifier: MIT
#include <cassert>
#include <cstdint>
#include <string>
#include <vector>

#include "dynamic-programming/equal_pair_removals.hpp"
#include "dynamic-programming/letter_subgrid_counts.hpp"
#include "mathematics/combinatorial_distributions.hpp"
#include "mathematics/grid_counting.hpp"
#include "mathematics/modular_combinatorics.hpp"
#include "mathematics/permutation_counting.hpp"

namespace {
constexpr std::uint32_t mod = 1'000'000'007;
}

void test_letter_subgrid_counts() {
    const std::vector<std::string> ring{"AAA", "ABA", "AAA"};
    assert(cp::monochromatic_filled_squares(ring)[0] == 8);
    assert(cp::monochromatic_border_squares(ring)[0] == 9);
    assert(cp::monochromatic_filled_rectangles(ring)[0] == 20);
    assert(cp::monochromatic_border_rectangles(ring)[0] == 21);
    assert(cp::all_letter_subgrid_squares(ring, 2) == 5);
    assert(cp::all_letter_subgrid_rectangles(ring, 2) == 15);
    assert(cp::all_letter_subgrid_rectangles(ring, 3) == 0);
    const std::vector<std::string> line{std::string(70, 'A'), std::string(70, 'A')};
    assert(cp::monochromatic_border_squares(line)[0] == 209);
    assert(cp::monochromatic_border_rectangles(line)[0] == 7455);
    const std::vector<std::string> wide(73, std::string(75, 'A'));
    assert(cp::monochromatic_border_squares(wide)[0] == cp::monochromatic_filled_squares(wide)[0]);
    assert(cp::all_letter_subgrid_squares({"ABCDEFGHIJKLMNOPQRSTUVWXYZ"}, 26) == 0);
    assert(cp::all_letter_subgrid_rectangles({"ABCDEFGHIJKLMNOPQRSTUVWXYZ"}, 26) == 1);
    assert(cp::all_letter_subgrid_squares({}, 1) == 0);
}

void test_permutation_counting() {
    const cp::PrimeBinomial factorials(mod, 6);
    assert(factorials.factorial(6) == 720 &&
        std::uint64_t{factorials.factorial(6)} * factorials.inverse_factorial(6) % mod == 1);
    assert(cp::permutations_with_inversions<mod>(4, 3) == 6);
    assert(cp::permutations_with_inversions<mod>(4, 7) == 0);
    assert(cp::permutations_with_inversions<mod>(500, 124750) == 1);
    assert((cp::eulerian_distribution<mod>(4) == std::vector<std::uint32_t>{1, 11, 11, 1}));
    const cp::ComparisonGameCounts<mod> game(8);
    assert(game.count(4, 0, 0) == 24);
    assert(game.count(5, 2, 2) == 4200);
    assert(game.count(3, 0, 2) == 0 && game.count(3, 3, 1) == 0);
    assert(cp::permutations_without_consecutive_neighbors<mod>(5) == 14);
    assert(cp::reorders_without_equal_neighbors<mod>("aabc") == 6);
    assert(cp::reorders_without_equal_neighbors<mod>("aaaa") == 0);
}

void test_pair_removals() {
    assert(cp::adjacent_pair_removal_count<mod>("") == 1);
    assert(cp::adjacent_pair_removal_count<mod>("aabccb") == 3);
    assert(cp::adjacent_pair_removal_count<mod>("aaaaaa") == 15);
    assert(cp::adjacent_pair_removal_count<mod>("abc") == 0);
    assert(cp::adjacent_pair_removal_count<mod>("abab") == 0);
}

void test_grid_counting() {
    assert(cp::nonattacking_bishop_placements<mod>(5, 4) == 2728);
    assert(cp::nonattacking_bishop_placements<mod>(1, 1) == 1);
    assert(cp::nonattacking_bishop_placements<mod>(5, 9) == 0);
    assert(cp::sparse_grid_path_count<mod>(3, 3, {{1, 1}, {1, 1}}) == 2);
    assert(cp::sparse_grid_path_count<mod>(3, 3, {{0, 0}}) == 0);
    assert(cp::sparse_grid_path_count<mod>(2, 4, {}) == 4);
    assert(cp::two_permutation_grid_completions<mod>({"..", ".."}) == 2);
    assert(cp::two_permutation_grid_completions<mod>({"A.", ".A"}) == 1);
    assert(cp::two_permutation_grid_completions<mod>({"AA", ".."}) == 0);
}

void test_modular_combinatorics() {
    assert(cp::surjective_sequence_count<mod>(6, 4) == 1560);
    assert(cp::surjective_sequence_count<mod>(2, 3) == 0);
    assert(cp::surjective_sequence_count<mod>(0, 0) == 1);
}

void test_combinatorial_distributions() {
    assert((cp::tournament_component_distribution<mod>(3) == std::vector<std::uint32_t>{0, 2, 0, 6}));
    assert((cp::functional_component_distribution<mod>(3) == std::vector<std::uint32_t>{0, 17, 9, 1}));
}

int main() {
    test_letter_subgrid_counts();
    test_permutation_counting();
    test_pair_removals();
    test_grid_counting();
    test_modular_combinatorics();
    test_combinatorial_distributions();
}
