// SPDX-License-Identifier: MIT
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <numeric>
#include <set>
#include <utility>
#include <vector>

#include "graphs/degree_sequence.hpp"
#include "graphs/rectangular_hamilton_path.hpp"
#include "introductory/grid_board_constructions.hpp"
#include "sorting-searching/permutation_constructions.hpp"

void test_permutation_constructions() {
    for (int n = 1; n <= 10; ++n) {
        for (int target = 0; target <= n * (n - 1) / 2; ++target) {
            const auto values = cp::permutation_with_inversions(n, target);
            const std::set<int> distinct(values.begin(), values.end());
            assert(static_cast<int>(distinct.size()) == n && *distinct.begin() == 1 && *distinct.rbegin() == n);
            int inversions = 0;
            for (int i = 0; i < n; ++i) {
                for (int j = i + 1; j < n; ++j) inversions += values[i] > values[j];
            }
            assert(inversions == target);
        }
    }
    assert(cp::permutation_with_inversions(100000, 4'999'950'000LL).front() == 100000);
    assert(!cp::permutation_with_monotone_length(10, 3));
    assert((cp::permutation_with_monotone_length(9, 3) == std::vector<int>{3, 2, 1, 6, 5, 4, 9, 8, 7}));
    assert(!cp::permutation_avoiding_two({1, 2}, {2, 1}));
    assert((cp::permutation_avoiding_two({1, 2, 3}, {2, 3, 1}) == std::vector<int>{3, 1, 2}));
    assert((cp::prime_sum_permutation(5) == std::vector<int>{1, 5, 4, 3, 2}));
}

void test_degree_sequence() {
    assert(cp::realize_degree_sequence({})->empty());
    assert(!cp::realize_degree_sequence({3, 3, 1, 1}));
    assert(!cp::realize_degree_sequence({1, 1, 1}));
    assert(!cp::realize_degree_sequence({-1, 1}));
    auto edges = cp::realize_degree_sequence({1, 3, 2, 0, 2});
    assert(edges && edges->size() == 4);
    std::vector<int> degrees(5);
    for (const auto& [u, v] : *edges) {
        ++degrees[u];
        ++degrees[v];
    }
    assert((degrees == std::vector<int>{1, 3, 2, 0, 2}));
}

void test_grid_constructions() {
    assert(!cp::grid_with_distinct_line_sums(3));
    for (int n = 4; n <= 32; ++n) {
        const auto grid = cp::grid_with_distinct_line_sums(n);
        assert(grid && static_cast<int>(grid->size()) == n);
        std::vector<int> counts(n + 1), column_sums(n);
        std::set<int> sums;
        for (const auto& row : *grid) {
            assert(static_cast<int>(row.size()) == n);
            sums.insert(std::accumulate(row.begin(), row.end(), 0));
            for (int c = 0; c < n; ++c) {
                assert(1 <= row[c] && row[c] <= n);
                ++counts[row[c]];
                column_sums[c] += row[c];
            }
        }
        sums.insert(column_sums.begin(), column_sums.end());
        assert(static_cast<int>(sums.size()) == 2 * n);
        for (int value = 1; value <= n; ++value) assert(counts[value] == n);
    }

    assert(!cp::fill_l_trominos(3, 9));
    assert(!cp::fill_l_trominos(1, 6));
    assert(!cp::fill_l_trominos(4, 7));
    for (const auto& [rows, cols] : {std::pair{9, 5}, {5, 9}, {6, 7}, {7, 6}, {15, 11}}) {
        const auto grid = cp::fill_l_trominos(rows, cols);
        assert(grid && static_cast<int>(grid->size()) == rows);
        for (const auto& row : *grid) assert(static_cast<int>(row.size()) == cols);
    }
}

void test_rectangular_hamilton_path() {
    using Cell = std::array<int, 2>;
    assert(!cp::rectangular_hamilton_path(1, 4, {0, 1}, {0, 3}));
    assert(!cp::rectangular_hamilton_path(2, 4, {0, 1}, {1, 1}));
    assert(!cp::rectangular_hamilton_path(3, 6, {1, 0}, {1, 3}));
    assert(!cp::rectangular_hamilton_path(5, 5, {0, 1}, {4, 3}));
    assert((cp::rectangular_hamilton_path(1, 1, {0, 0}, {0, 0}) == std::vector<Cell>{{0, 0}}));
    for (const auto& [rows, cols] : {std::pair{3, 6}, {4, 5}, {5, 4}, {49, 50}, {50, 49}, {50, 50}}) {
        const Cell start{0, 0}, finish{0, 1};
        const auto path = cp::rectangular_hamilton_path(rows, cols, start, finish);
        assert(path && static_cast<int>(path->size()) == rows * cols);
        assert(path->front() == start && path->back() == finish);
        const std::set<Cell> cells(path->begin(), path->end());
        assert(cells.size() == path->size());
        for (std::size_t i = 0; i < path->size(); ++i) {
            const auto cell = (*path)[i];
            assert(0 <= cell[0] && cell[0] < rows && 0 <= cell[1] && cell[1] < cols);
            if (i == 0) continue;
            const auto previous = (*path)[i - 1];
            assert(std::abs(previous[0] - cell[0]) + std::abs(previous[1] - cell[1]) == 1);
        }
    }
}

int main() {
    test_permutation_constructions();
    test_degree_sequence();
    test_grid_constructions();
    test_rectangular_hamilton_path();
}
