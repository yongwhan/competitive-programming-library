// SPDX-License-Identifier: MIT
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <random>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

#include "data-structures/lazy_segment_tree.hpp"
#include "data-structures/segment_tree.hpp"
#include "numerical-algorithms/bitwise_convolution.hpp"
#include "strings/suffix_automaton.hpp"

namespace {

template <class Tree>
void check_boundaries(Tree& tree, const std::string& text) {
    const auto n = text.size();
    assert(tree.all_fold() == text);
    for (std::size_t left = 0; left <= n; ++left) {
        for (std::size_t right = left; right <= n; ++right) {
            const auto target = text.substr(left, right - left);
            const auto prefix = [&](const std::string& value) {
                return target.compare(0, value.size(), value) == 0;
            };
            const auto suffix = [&](const std::string& value) {
                return value.size() <= target.size() &&
                       target.compare(target.size() - value.size(), value.size(), value) == 0;
            };
            assert(tree.max_right(left, prefix) == right);
            assert(tree.min_left(right, suffix) == left);
        }
    }
}

void test_segment_boundaries() {
    const auto join = [](const std::string& a, const std::string& b) { return a + b; };
    const auto map = [](char ch, const std::string&, std::size_t length) {
        return std::string(length, ch);
    };
    const auto compose = [](char newer, char) { return newer; };

    const std::string input = "abbacdbaq";
    std::vector<std::string> values;
    for (std::size_t size = 0; size <= input.size(); ++size) {
        std::string expected = input.substr(0, size);
        cp::SegmentTree tree(values, std::string{}, join);
        cp::LazySegmentTree<std::string, char, decltype(join), decltype(map), decltype(compose)>
            lazy(values, {}, join, map, compose);
        const auto& read_only = tree;
        check_boundaries(read_only, expected);
        check_boundaries(lazy, expected);
        if (size > 0) {
            const auto last = size - 1;
            tree.set(last, "q");
            expected[last] = 'q';
            check_boundaries(read_only, expected);

            lazy.apply(0, size, 'x');
            lazy.apply(size / 2, size, 'y');
            lazy.set(last, "z");
            expected.assign(size / 2, 'x');
            expected.append(size - size / 2, 'y');
            expected[last] = 'z';
            check_boundaries(lazy, expected);
        }
        if (size < input.size()) {
            values.emplace_back(1, input[size]);
        }
    }

    constexpr std::size_t size = 200001;
    const std::vector<int> ones(size, 1);
    const auto sum = [](int a, int b) { return a + b; };
    const auto add = [](int action, int value, std::size_t length) {
        return value + action * static_cast<int>(length);
    };
    const cp::SegmentTree tree(ones, 0, sum);
    cp::LazySegmentTree<int, int, decltype(sum), decltype(add), decltype(sum)>
        lazy(ones, 0, sum, add, sum);
    lazy.apply(0, size, 2);
    std::size_t calls = 0;
    const auto budget = [&](int value) {
        ++calls;
        return value <= 300000;
    };
    assert(tree.max_right(1, budget) == size);
    assert(lazy.max_right(1, budget) == 100001);
    assert(lazy.min_left(size - 1, budget) == 100000);
    assert(calls < 180);
}

void test_suffix_automaton() {
    std::mt19937 rng(9181);
    for (std::size_t n = 0; n <= 48; ++n) {
        for (int trial = 0; trial < 25; ++trial) {
            std::string text(n, 'a');
            for (auto& ch : text) {
                ch = static_cast<char>('a' + rng() % 3);
            }
            const cp::SuffixAutomaton index(text);
            std::set<std::string> distinct;
            for (std::size_t start = 0; start < n; ++start) {
                for (std::size_t len = 1; len <= n - start; ++len) {
                    distinct.insert(text.substr(start, len));
                }
            }
            assert(index.distinct_substrings() == distinct.size());
            assert(index.count_occurrences("") == n + 1);
            assert(index.count_occurrences("z") == 0);
            for (const auto& pattern : distinct) {
                std::size_t count = 0;
                auto start = text.find(pattern);
                while (start != std::string::npos) {
                    ++count;
                    start = text.find(pattern, start + 1);
                }
                assert(index.count_occurrences(pattern) == count);
            }
        }
    }
    constexpr std::size_t size = 100000;
    const cp::SuffixAutomaton repeated(std::string(size, 'a'));
    assert(repeated.distinct_substrings() == size);
    assert(repeated.count_occurrences("aaa") == size - 2);
}

void test_bitwise_convolution() {
    using Op = cp::BitwiseConvolution;
    std::mt19937 rng(420);
    const auto max = std::numeric_limits<std::uint32_t>::max();
    for (const std::uint32_t mod : {2u, 4u, 9u, 998244353u, max - 1, max}) {
        for (const auto op : {Op::And, Op::Or, Op::Xor}) {
            if (op == Op::Xor && mod % 2 == 0) {
                continue;
            }
            assert(cp::bitwise_convolution({}, {}, op, mod).empty());
            for (std::size_t n = 1; n <= 128; n *= 2) {
                std::vector<std::uint32_t> a(n), b(n), expected(n);
                for (std::size_t i = 0; i < n; ++i) {
                    a[i] = static_cast<std::uint32_t>(rng());
                    b[i] = static_cast<std::uint32_t>(rng());
                }
                for (std::size_t i = 0; i < n; ++i) {
                    for (std::size_t j = 0; j < n; ++j) {
                        const auto k = op == Op::And ? (i & j) : op == Op::Or ? (i | j) : (i ^ j);
                        const auto product = static_cast<std::uint64_t>(a[i]) * b[j] % mod;
                        expected[k] = static_cast<std::uint32_t>((expected[k] + product) % mod);
                    }
                }
                assert(cp::bitwise_convolution(a, b, op, mod) == expected);
            }
        }
    }

    for (const auto n : {1u, 3u, 4u}) {
        bool rejected = false;
        try {
            cp::bitwise_convolution(std::vector<std::uint32_t>(n), {1, 2, 3, 4}, Op::Xor, 2);
        } catch (const std::invalid_argument&) {
            rejected = true;
        }
        assert(rejected);
    }
    bool rejected = false;
    try {
        cp::bitwise_convolution({1, 2, 3}, {4, 5, 6}, Op::And);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    assert(rejected);
}

}  // namespace

int main() {
    test_segment_boundaries();
    test_suffix_automaton();
    test_bitwise_convolution();
}
