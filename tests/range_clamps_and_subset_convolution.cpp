// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <stdexcept>
#include <vector>

#include "data-structures/segment_tree_beats.hpp"
#include "numerical-algorithms/subset_convolution.hpp"

namespace {

void test_segment_tree_beats() {
    using Value = cp::SegmentTreeBeats::Value;
    cp::SegmentTreeBeats empty({});
    empty.range_add(0, 0, -1);
    empty.range_chmin(0, 0, -1);
    empty.range_chmax(0, 0, 1);
    assert(empty.size() == 0 && empty.range_sum(0, 0) == 0);

    std::mt19937 rng(86727);
    for (std::size_t n = 1; n <= 73; ++n) {
        std::vector<Value> values(n);
        for (auto& x : values) {
            x = static_cast<Value>(rng() % 13) - 6;
        }
        cp::SegmentTreeBeats tree(values);
        for (int step = 0; step < 420; ++step) {
            std::size_t left = rng() % (n + 1), right = rng() % (n + 1);
            if (left > right) {
                std::swap(left, right);
            }
            if (step % 7 == 0) {
                left = 0;
                right = n;
            }
            const Value x = static_cast<Value>(rng() % 19) - 9;
            switch (rng() % 4) {
                case 0:
                    tree.range_add(left, right, x);
                    for (auto i = left; i < right; ++i) {
                        values[i] += x;
                    }
                    break;
                case 1:
                    tree.range_chmin(left, right, x);
                    for (auto i = left; i < right; ++i) {
                        values[i] = std::min(values[i], x);
                    }
                    break;
                case 2:
                    tree.range_chmax(left, right, x);
                    for (auto i = left; i < right; ++i) {
                        values[i] = std::max(values[i], x);
                    }
                    break;
                case 3:
                    assert(tree.range_sum(left, right) ==
                           std::accumulate(values.begin() + left, values.begin() + right, Value{0}));
                    break;
            }
            assert(tree.range_sum(0, n) == std::accumulate(values.begin(), values.end(), Value{0}));
        }
        for (std::size_t i = 0; i < n; ++i) {
            assert(tree.range_sum(i, i + 1) == values[i]);
        }
    }
}

void test_segment_tree_beats_at_scale() {
    using Value = cp::SegmentTreeBeats::Value;
    constexpr std::size_t n = 200000;
    constexpr Value bound = 1000000000000LL;
    std::vector<Value> values(n, -bound);
    values.back() = bound;
    cp::SegmentTreeBeats tree(values);
    for (int i = 0; i < 66000; ++i) {
        tree.range_add(0, n, bound);
        tree.range_chmin(0, n, -bound);
        tree.range_chmax(n - 1, n, bound);
    }
    assert(tree.range_sum(0, n) == (2 - static_cast<Value>(n)) * bound);
    tree.range_chmax(0, n, 0);
    tree.range_add(0, n, -bound);
    assert(tree.range_sum(0, n - 1) == (1 - static_cast<Value>(n)) * bound);
    assert(tree.range_sum(n - 1, n) == 0);
}

template <std::uint32_t Modulus>
void compare_subsets(const std::vector<std::uint32_t>& a, const std::vector<std::uint32_t>& b) {
    std::vector<std::uint32_t> expected(a.size());
    for (std::size_t mask = 0; mask < a.size(); ++mask) {
        for (auto subset = mask;; subset = (subset - 1) & mask) {
            const auto product = static_cast<std::uint64_t>(a[subset]) * b[mask ^ subset] % Modulus;
            expected[mask] = static_cast<std::uint32_t>((expected[mask] + product) % Modulus);
            if (subset == 0) {
                break;
            }
        }
    }
    assert(cp::subset_convolution<Modulus>(a, b) == expected);
}

void test_subset_convolution() {
    assert(cp::subset_convolution({}, {}).empty());
    assert((cp::subset_convolution({1, 2, 3, 4}, {5, 6, 7, 8}) ==
            std::vector<std::uint32_t>{5, 16, 22, 60}));
    for (const auto size : {2U, 3U}) {
        bool rejected = false;
        try {
            cp::subset_convolution(std::vector<std::uint32_t>(size), {1, 2, 3});
        } catch (const std::invalid_argument&) {
            rejected = true;
        }
        assert(rejected);
    }

    std::mt19937 rng(95214);
    for (std::size_t n = 1; n <= 256; n *= 2) {
        for (int trial = 0; trial < 8; ++trial) {
            std::vector<std::uint32_t> a(n), b(n);
            for (auto& x : a) {
                x = static_cast<std::uint32_t>(rng());
            }
            for (auto& x : b) {
                x = static_cast<std::uint32_t>(rng());
            }
            compare_subsets<998244353>(a, b);
            compare_subsets<12>(a, b);
            compare_subsets<std::numeric_limits<std::uint32_t>::max()>(a, b);
        }
    }
}

void test_set_power_series() {
    assert(cp::exp_set_power_series({0}) == std::vector<std::uint32_t>({1}));
    assert(cp::log_set_power_series({1}) == std::vector<std::uint32_t>({0}));
    const std::vector<std::uint32_t> series{0, 2, 3, 5};
    const std::vector<std::uint32_t> exponential{1, 2, 3, 11};
    assert(cp::exp_set_power_series(series) == exponential);
    assert(cp::log_set_power_series(exponential) == series);
    std::mt19937 random(8738);
    for (std::size_t n = 1; n <= 1024; n *= 2) {
        std::vector<std::uint32_t> input(n);
        for (std::size_t i = 1; i < n; ++i) input[i] = random() % 998244353;
        assert(cp::log_set_power_series(cp::exp_set_power_series(input)) == input);
    }
}

}  // namespace

int main() {
    test_segment_tree_beats();
    test_segment_tree_beats_at_scale();
    test_subset_convolution();
    test_set_power_series();
}
