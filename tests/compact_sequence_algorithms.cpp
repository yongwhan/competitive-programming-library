// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <deque>
#include <functional>
#include <numeric>
#include <random>
#include <string>
#include <vector>

#include "data-structures/aggregate_deque.hpp"
#include "data-structures/static_range_minimum.hpp"
#include "strings/minimum_rotation.hpp"
#include "trees/cartesian_tree.hpp"

void test_aggregate_deque() {
    const auto combine = [](const std::string& a, const std::string& b) { return a + b; };
    cp::AggregateDeque queue(std::string{}, combine);
    std::deque<std::string> expected;
    std::mt19937 random(447);
    for (int step = 0; step < 10000; ++step) {
        switch (expected.empty() ? random() % 2 : random() % 4) {
        case 0:
            queue.push_front("a");
            expected.push_front("a");
            break;
        case 1:
            queue.push_back("b");
            expected.push_back("b");
            break;
        case 2:
            queue.pop_front();
            expected.pop_front();
            break;
        case 3:
            queue.pop_back();
            expected.pop_back();
            break;
        }
        assert(queue.size() == expected.size());
        assert(queue.empty() == expected.empty());
        assert(queue.fold() == std::accumulate(expected.begin(), expected.end(), std::string{}));
    }
    cp::AggregateDeque sums(0, std::plus<>{});
    for (int n = 0; n < 100000; ++n) {
        sums.push_back(1);
    }
    while (!sums.empty()) {
        assert(sums.fold() == static_cast<int>(sums.size()));
        sums.pop_front();
        if (!sums.empty()) {
            sums.pop_back();
        }
    }
    assert(sums.fold() == 0);
}

void test_static_range_minimum() {
    const cp::StaticRangeMinimum empty(std::vector<int>{});
    (void)empty;
    std::mt19937 random(901);
    for (const std::size_t size : {1, 2, 3, 7, 8, 31, 32, 63, 64, 127, 133}) {
        std::vector<int> values(size);
        for (auto& value : values) {
            value = random() % 11;
        }
        const cp::StaticRangeMinimum table(values);
        const cp::StaticRangeMinimum reverse(values, std::greater<>{});
        for (std::size_t begin = 0; begin < size; ++begin) {
            for (std::size_t end = begin + 1; end <= size; ++end) {
                const auto minimum = std::min_element(values.begin() + begin, values.begin() + end);
                const auto maximum = std::max_element(values.begin() + begin, values.begin() + end);
                assert(table.argmin(begin, end) == static_cast<std::size_t>(minimum - values.begin()));
                assert(table.minimum(begin, end) == *minimum);
                assert(reverse.argmin(begin, end) == static_cast<std::size_t>(maximum - values.begin()));
            }
        }
    }
    const cp::StaticRangeMinimum flags(std::vector<bool>{true, false, false});
    assert(!flags.minimum(0, 3));
    assert(flags.argmin(0, 3) == 1);
}

void test_cartesian_tree() {
    assert(cp::cartesian_tree_parents(std::vector<int>{}).empty());
    std::mt19937 random(1203);
    for (std::size_t size = 1; size < 90; ++size) {
        for (int trial = 0; trial < 25; ++trial) {
            std::vector<int> values(size);
            for (auto& value : values) {
                value = random() % 11;
            }
            std::vector<std::size_t> expected(size);
            const auto split = [&](const auto& self, std::size_t begin, std::size_t end,
                                   std::size_t parent) -> void {
                if (begin == end) {
                    return;
                }
                const auto root = static_cast<std::size_t>(
                    std::min_element(values.begin() + begin, values.begin() + end) - values.begin());
                expected[root] = parent == size ? root : parent;
                self(self, begin, root, root);
                self(self, root + 1, end, root);
            };
            split(split, 0, size, size);
            assert(cp::cartesian_tree_parents(values) == expected);
        }
    }
}

void test_minimum_rotation() {
    assert(cp::minimum_rotation("") == 0);
    const char alphabet[]{'\0', 'z', static_cast<char>(255)};
    for (std::size_t size = 1, combinations = 3; size <= 8; ++size, combinations *= 3) {
        for (std::size_t pattern = 0; pattern < combinations; ++pattern) {
            auto remaining = pattern;
            std::string text(size, '\0');
            for (auto& ch : text) {
                ch = alphabet[remaining % 3];
                remaining /= 3;
            }
            auto best = text;
            std::size_t offset = 0;
            for (std::size_t i = 1; i < size; ++i) {
                const auto rotated = text.substr(i) + text.substr(0, i);
                if (rotated < best) {
                    best = rotated;
                    offset = i;
                }
            }
            assert(cp::minimum_rotation(text) == offset);
        }
    }
    const std::string repeated(200000, 'a');
    assert(cp::minimum_rotation(repeated) == 0);
    assert(cp::minimum_rotation("z" + repeated) == 1);
}

int main() {
    test_aggregate_deque();
    test_static_range_minimum();
    test_cartesian_tree();
    test_minimum_rotation();
}
