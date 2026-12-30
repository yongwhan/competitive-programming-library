// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <random>
#include <string>
#include <vector>

#include "data-structures/grid_range_sum.hpp"
#include "data-structures/max_subarray_fold.hpp"
#include "data-structures/prefix_fold.hpp"

void test_prefix_fold() {
    const std::vector<std::int64_t> values{1'000'000'000, 1'000'000'000, 1'000'000'000, -2};
    const cp::PrefixFold sums(values, std::int64_t{0}, std::plus<>{},
                              [](auto prefix, auto whole) { return whole - prefix; });
    assert(sums.fold(0, 4) == 2'999'999'998);
    assert(sums.fold(3, 4) == -2);
    assert(sums.fold(4, 4) == 0);
    const cp::PrefixFold order(std::vector<std::string>{"first", "second", "third"}, std::string{},
                               std::plus<>{}, [](const auto& prefix, const auto& whole) {
                                   return whole.substr(prefix.size());
                               });
    assert(order.fold(1, 3) == "secondthird");
    const cp::PrefixFold empty(std::vector<int>{}, 0, std::bit_xor<>{}, std::bit_xor<>{});
    assert(empty.fold(0, 0) == 0);
}

void test_grid_range_sum() {
    const cp::GridPrefixSum empty({});
    assert(empty.sum(0, 0, 0, 0) == 0);
    constexpr auto high = std::numeric_limits<std::int64_t>::max();
    constexpr auto low = std::numeric_limits<std::int64_t>::min();
    const std::vector<std::vector<std::int64_t>> horizontal{{-high, high, 1}};
    const cp::GridPrefixSum horizontal_prefix(horizontal);
    const cp::GridFenwickTree horizontal_fenwick(horizontal);
    assert(horizontal_prefix.sum(1, 1, 1, 3) == 0);
    assert(horizontal_fenwick.sum(1, 1, 1, 3) == 0);
    const std::vector<std::vector<std::int64_t>> vertical{{low}, {1}};
    const cp::GridPrefixSum vertical_prefix(vertical);
    const cp::GridFenwickTree vertical_fenwick(vertical);
    assert(vertical_prefix.sum(1, 1, 2, 1) == 0);
    assert(vertical_fenwick.sum(1, 1, 2, 1) == 0);

    constexpr std::size_t rows = 4, cols = 7;
    std::mt19937 rng(38104);
    std::vector<std::vector<std::int64_t>> values(rows, std::vector<std::int64_t>(cols));
    for (auto& row : values) {
        for (auto& value : row) value = static_cast<int>(rng() % 100) - 50;
    }
    const cp::GridPrefixSum fixed(values);
    cp::GridFenwickTree grid(values);
    const auto brute = [&](std::size_t a, std::size_t b, std::size_t c, std::size_t d) {
        std::int64_t result = 0;
        for (auto r = a; r < c; ++r) {
            for (auto col = b; col < d; ++col) result += values[r][col];
        }
        return result;
    };
    for (std::size_t top = 0; top <= rows; ++top) {
        for (std::size_t bottom = top; bottom <= rows; ++bottom) {
            for (std::size_t left = 0; left <= cols; ++left) {
                for (std::size_t right = left; right <= cols; ++right) {
                    const auto expected = brute(top, left, bottom, right);
                    assert(fixed.sum(top, left, bottom, right) == expected);
                    assert(grid.sum(top, left, bottom, right) == expected);
                }
            }
        }
    }
    for (int trial = 0; trial < 80; ++trial) {
        const auto row = rng() % rows, col = rng() % cols;
        const auto delta = static_cast<int>(rng() % 100) - 50;
        grid.add(row, col, delta);
        values[row][col] += delta;
        assert(grid.sum(row, col, row + 1, col + 1) == values[row][col]);
        assert(grid.sum(0, 0, rows, cols) == brute(0, 0, rows, cols));
    }
}

void test_max_subarray_fold() {
    const cp::CombineMaxSubarray combine;
    std::mt19937 rng(38105);
    for (int trial = 0; trial < 180; ++trial) {
        std::vector<std::int64_t> values(rng() % 14);
        for (auto& value : values) value = static_cast<int>(rng() % 31) - 15;
        const auto middle = values.size() / 2;
        cp::MaxSubarraySummary left, right;
        for (std::size_t i = 0; i < middle; ++i) {
            left = combine(left, cp::MaxSubarraySummary::single(values[i]));
        }
        for (auto i = middle; i < values.size(); ++i) {
            right = combine(right, cp::MaxSubarraySummary::single(values[i]));
        }
        const auto actual = combine(left, right);
        std::int64_t prefix = 0, suffix = 0, best = 0;
        for (std::size_t i = 0; i < values.size(); ++i) {
            std::int64_t sum = 0;
            for (auto j = i; j < values.size(); ++j) {
                sum += values[j];
                best = std::max(best, sum);
                if (i == 0) prefix = std::max(prefix, sum);
                if (j + 1 == values.size()) suffix = std::max(suffix, sum);
            }
        }
        assert(actual.sum == std::accumulate(values.begin(), values.end(), std::int64_t{0}));
        assert(actual.prefix == prefix && actual.suffix == suffix && actual.best == best);
    }
}

int main() {
    test_prefix_fold();
    test_grid_range_sum();
    test_max_subarray_fold();
}
