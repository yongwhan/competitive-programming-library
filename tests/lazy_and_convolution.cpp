// SPDX-License-Identifier: MIT
#include "data-structures/lazy_segment_tree.hpp"
#include "numerical-algorithms/convolution_998244353.hpp"
#include "numerical-algorithms/modular_convolution.hpp"
#include "mathematics/modular_power.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

struct Affine {
    Affine(std::int64_t multiply, std::int64_t add) : multiply(multiply), add(add) {}
    std::int64_t multiply;
    std::int64_t add;
};

const auto add_sums = [](std::int64_t left, std::int64_t right) { return left + right; };
const auto map_sum = [](const Affine& action, std::int64_t sum, std::size_t length) {
    return action.multiply * sum + action.add * static_cast<std::int64_t>(length);
};
const auto compose = [](const Affine& newer, const Affine& older) {
    return Affine(newer.multiply * older.multiply, newer.multiply * older.add + newer.add);
};
using AffineTree = cp::LazySegmentTree<std::int64_t, Affine, decltype(add_sums),
                                       decltype(map_sum), decltype(compose)>;

void test_lazy_small() {
    std::mt19937 rng(8324);
    for (std::size_t count = 0; count <= 70; ++count) {
        std::vector<std::int64_t> reference(count);
        for (auto& value : reference) {
            value = static_cast<int>(rng() % 19) - 9;
        }
        AffineTree tree(reference, 0, add_sums, map_sum, compose);
        for (int trial = 0; trial < 240; ++trial) {
            auto begin = rng() % (count + 1);
            auto end = rng() % (count + 1);
            if (begin > end) {
                std::swap(begin, end);
            }
            const auto operation = rng() % 3;
            if (operation == 0) {
                const Affine action(static_cast<int>(rng() % 3) - 1, static_cast<int>(rng() % 21) - 10);
                tree.apply(begin, end, action);
                for (auto i = begin; i < end; ++i) {
                    reference[i] = action.multiply * reference[i] + action.add;
                }
            } else if (operation == 1 && count > 0) {
                const auto index = rng() % count;
                const auto value = static_cast<int>(rng() % 101) - 50;
                tree.set(index, value);
                reference[index] = value;
            } else {
                const auto expected = std::accumulate(reference.begin() + begin, reference.begin() + end,
                                                      std::int64_t{0});
                assert(tree.fold(begin, end) == expected);
            }
            assert(tree.all_fold() == std::accumulate(reference.begin(), reference.end(), std::int64_t{0}));
        }
    }

    // Concatenation is associative, but not commutative.
    const auto join = [](const std::string& a, const std::string& b) { return a + b; };
    const auto repaint = [](char next, const std::string&, std::size_t length) {
        return std::string(length, next);
    };
    const auto latest = [](char newer, char) { return newer; };
    cp::LazySegmentTree<std::string, char, decltype(join), decltype(repaint), decltype(latest)>
        text({"a", "b", "c", "d", "e"}, "", join, repaint, latest);
    text.apply(1, 5, 'x');
    text.apply(2, 4, 'b');
    text.set(3, "d");
    assert(text.fold(0, 4) == "axbd");
    assert(text.fold(1, 5) == "xbdx");
}

void test_lazy_constraint_scale() {
    constexpr std::size_t count = 500'000;
    const std::vector<std::int64_t> values(count, 0);
    AffineTree tree(values, 0, add_sums, map_sum, compose);

    // 500,000 operations on moving intervals with different endpoints and update order.
    for (std::size_t i = 0; i < 125'000; ++i) {
        const auto begin = i * 7919 % (count - 1024);
        const auto width = 2 + i % 1023;
        const auto end = begin + width;
        const auto value = static_cast<std::int64_t>(i % 251);
        tree.apply(begin, end, {0, value});
        tree.apply(begin + 1, end, {2, 3});
        assert(tree.fold(begin, end) == value + (2 * value + 3) * static_cast<std::int64_t>(width - 1));
        assert(tree.fold(begin, begin + 1) == value);
    }
}

std::vector<std::uint32_t> direct_product(const std::vector<std::uint32_t>& first,
                                         const std::vector<std::uint32_t>& second, std::uint32_t modulus) {
    if (first.empty() || second.empty()) {
        return {};
    }
    std::vector<std::uint32_t> product(first.size() + second.size() - 1);
    for (std::size_t i = 0; i < first.size(); ++i) {
        for (std::size_t j = 0; j < second.size(); ++j) {
            const auto term = static_cast<std::uint64_t>(first[i]) * second[j] % modulus;
            product[i + j] = static_cast<std::uint32_t>((product[i + j] + term) % modulus);
        }
    }
    return product;
}

void test_convolution_998244353() {
    const cp::Coefficients a{0, UINT32_MAX, 998244353};
    const cp::Coefficients b{1, 17, UINT32_MAX, 998244352};
    assert(cp::convolution_998244353(a,b) == cp::convolve_mod(a,b,998244353));
    assert(cp::convolution_998244353({},b).empty());
    const auto single = cp::convolution_998244353({UINT32_MAX},{UINT32_MAX});
    assert((single == cp::convolve_mod({UINT32_MAX},{UINT32_MAX},998244353)));
}

void test_modular_convolution_small() {
    static_assert(cp::modular_power<11>(3, 5) == 1);
    static_assert(cp::modular_power<15>(1234, 0) == 1);
    static_assert(cp::modular_power<15>(8, 3) == 2);
    static_assert(cp::modular_power<4294967295U>(4294967294ULL, 2) == 1);

    std::mt19937 rng(238);
    constexpr auto maximum = std::numeric_limits<std::uint32_t>::max();
    for (const auto modulus : {1u, 2u, 6u, 998244353u, 469762049u, 1224736769u, 1000000007u, 1996488706u, maximum}) {
        for (int trial = 0; trial < 100; ++trial) {
            std::vector<std::uint32_t> first(rng() % 70), second(rng() % 80);
            for (auto& value : first) {
                value = static_cast<std::uint32_t>(rng());
            }
            for (auto& value : second) {
                value = static_cast<std::uint32_t>(rng());
            }
            assert(cp::convolve_mod(first, second, modulus) == direct_product(first, second, modulus));
        }
    }
    assert((cp::convolve_mod({maximum - 1}, {maximum - 1}) ==
            direct_product({maximum - 1}, {maximum - 1}, 998244353)));
    assert((cp::convolve_mod({maximum - 1, maximum - 1}, {maximum - 1, maximum - 1}, maximum) ==
            std::vector<std::uint32_t>{1, 2, 1}));
    bool rejected = false;
    try {
        cp::convolve_mod({1}, {2}, 0);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    assert(rejected);

    const std::vector<std::uint32_t> largest(std::size_t{1} << 23);
    rejected = false;
    try {
        cp::convolve_mod(largest, {1, 1});
    } catch (const std::length_error&) {
        rejected = true;
    }
    assert(rejected);
}

void test_modular_convolution_constraint_scale() {
    constexpr std::size_t count = 524'288;
    for (const auto modulus : {998244353u, 1000000007u}) {
        const std::vector<std::uint32_t> values(count, modulus - 1);
        const auto product = cp::convolve_mod(values, values, modulus);
        assert(product.size() == 2 * count - 1);
        // Each pair contributes (modulus - 1)^2 == 1.
        for (std::size_t i = 0; i < product.size(); ++i) {
            assert(product[i] == std::min(i + 1, product.size() - i));
        }
    }
}

int main() {
    test_lazy_small();
    test_lazy_constraint_scale();
    test_convolution_998244353();
    test_modular_convolution_small();
    test_modular_convolution_constraint_scale();
}
