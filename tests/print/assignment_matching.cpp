// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <random>

int main() {
    assert(cp::assignment_matching(std::vector<std::vector<int>>{}).second.empty());
    std::mt19937 random(894);
    for (int trial = 0; trial < 250; ++trial) {
        const std::size_t columns = 1 + random() % 7;
        const std::size_t rows = 1 + random() % columns;
        std::vector<std::vector<int>> costs(rows, std::vector<int>(columns));
        for (auto& row : costs) {
            for (auto& value : row) {
                value = int(random() % 21) - 10;
            }
        }
        std::vector<std::size_t> permutation(columns);
        std::iota(permutation.begin(), permutation.end(), std::size_t{0});
        auto expected = std::numeric_limits<int>::max();
        do {
            int candidate = 0;
            for (std::size_t r = 0; r < rows; ++r) {
                candidate += costs[r][permutation[r]];
            }
            expected = std::min(expected, candidate);
        } while (std::next_permutation(permutation.begin(), permutation.end()));

        const auto [total, match] = cp::assignment_matching(costs);
        assert(total == expected && match.size() == rows);
        std::vector<bool> used(columns);
        int actual = 0;
        for (std::size_t r = 0; r < rows; ++r) {
            assert(match[r] < columns && !used[match[r]]);
            used[match[r]] = true;
            actual += costs[r][match[r]];
        }
        assert(actual == total);
    }
}
