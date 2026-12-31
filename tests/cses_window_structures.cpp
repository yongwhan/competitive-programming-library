// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <vector>

#include "data-structures/sliding_window_folds.hpp"
#include "data-structures/sliding_window_statistics.hpp"
#include "sorting-searching/sliding_histogram_area.hpp"

void test_sliding_window_folds() {
    const cp::LinearCongruentialSequence gen(1, 2, 0, 256);
    assert(cp::xor_generated_window_sums(4, 2, gen) == (3 ^ 6 ^ 12));
    assert(cp::xor_generated_window_minima(4, 2, gen) == (1 ^ 2 ^ 4));
    assert(cp::xor_generated_window_xors(4, 2, gen) == (3 ^ 6 ^ 12));
    assert(cp::xor_generated_window_ors(4, 2, gen) == (3 ^ 6 ^ 12));
    const cp::LinearCongruentialSequence raw(1'000'000'000, 1'000'000'000, 1'000'000'000, 1);
    assert(cp::xor_generated_window_minima(1, 1, raw) == 1'000'000'000);
    assert(cp::xor_generated_window_sums(3, 2, raw) == 1'000'000'000);
    const cp::LinearCongruentialSequence constant(1'000'000'000, 1, 0, 1'000'000'001);
    assert(cp::xor_generated_window_sums(5, 5, constant) == 5'000'000'000ULL);
    assert(cp::xor_generated_window_xors(5, 4, constant) == 0);
    assert(cp::xor_generated_window_ors(5, 4, constant) == 0);
}

void test_sliding_window_statistics() {
    assert((cp::sliding_distinct_counts({1, 1, 2, 2, 1}, 3) == std::vector<std::size_t>{2, 2, 2}));
    assert((cp::sliding_modes({1, 2, 2, 1, 3}, 4) == std::vector<std::int64_t>{1, 2}));
    assert((cp::sliding_mex({-1, 0, 1, 2, 100}, 3) == std::vector<std::size_t>{2, 3, 0}));
    const auto costs = cp::sliding_median_costs({-8, 1, 2, -8, 1}, 2);
    assert(costs[0].median == -8 && costs[0].cost == 9);
    assert(costs[1].median == 1 && costs[1].cost == 1);
    assert(costs[2].median == -8 && costs[2].cost == 10);
    assert(costs[3].median == -8 && costs[3].cost == 9);
    const std::vector<std::int64_t> extremes{
        std::numeric_limits<std::int64_t>::min(), 0, std::numeric_limits<std::int64_t>::max()
    };
    const auto singleton_costs = cp::sliding_median_costs(extremes, 1);
    assert(singleton_costs.size() == extremes.size());
    for (std::size_t i = 0; i < extremes.size(); ++i) {
        assert(singleton_costs[i].median == extremes[i] && singleton_costs[i].cost == 0);
    }
    assert((cp::sliding_inversion_counts({3, 3, 1, 2, 2, 1}, 4) == std::vector<std::int64_t>{4, 3, 2}));
}

void test_sliding_histogram_area() {
    assert((cp::sliding_histogram_areas({4, 1, 5, 3, 3, 2, 4, 1}, 3) ==
            std::vector<std::int64_t>{5, 6, 9, 6, 6, 4}));
    assert((cp::sliding_histogram_areas({7, 6, 5, 4, 3, 2, 1}, 4) ==
            std::vector<std::int64_t>{16, 12, 9, 6}));
    assert((cp::sliding_histogram_areas({0, 0, 0}, 2) == std::vector<std::int64_t>{0, 0}));
    assert((cp::sliding_histogram_areas({1'000'000'000, 1'000'000'000, 1'000'000'000}, 3) ==
            std::vector<std::int64_t>{3'000'000'000LL}));
    // Exhaust all short ternary histograms and compare every window to enumeration.
    for (int sample = 0; sample < 243; ++sample) {
        std::vector<std::int64_t> heights(5);
        auto digits = sample;
        for (auto& height : heights) {
            height = digits % 3;
            digits /= 3;
        }
        for (std::size_t width = 1; width <= heights.size(); ++width) {
            const auto areas = cp::sliding_histogram_areas(heights, width);
            for (std::size_t start = 0; start + width <= heights.size(); ++start) {
                std::int64_t best = 0;
                for (auto left = start; left < start + width; ++left) {
                    auto minimum = heights[left];
                    for (auto right = left; right < start + width; ++right) {
                        minimum = std::min(minimum, heights[right]);
                        best = std::max(best, minimum * static_cast<std::int64_t>(right - left + 1));
                    }
                }
                assert(areas[start] == best);
            }
        }
    }
}

int main() {
    test_sliding_window_folds();
    test_sliding_window_statistics();
    test_sliding_histogram_area();
}
