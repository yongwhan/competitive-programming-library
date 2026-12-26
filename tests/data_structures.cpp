// SPDX-License-Identifier: MIT

#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <random>
#include <utility>

#include "data-structures/disjoint_set.hpp"
#include "data-structures/fenwick_tree.hpp"

void test_known_cases() {
    cp::DisjointSet sets(6);
    assert(sets.component_size(5) == 1);
    assert(!sets.connected(0, 1));
    assert(sets.unite(0, 1));
    assert(sets.unite(2, 3));
    assert(sets.unite(1, 3));
    assert(!sets.unite(0, 2));
    assert(sets.connected(0, 3));
    assert(sets.component_size(2) == 4);
    assert(!sets.connected(3, 4));

    const cp::FenwickTree empty(0);
    assert(empty.prefix_sum(0) == 0);
    cp::FenwickTree sums(5);
    sums.add(0, 6);
    sums.add(2, -4);
    sums.add(4, 7);
    sums.add(2, 1);
    assert(sums.prefix_sum(0) == 0);
    assert(sums.prefix_sum(5) == 10);
    assert(sums.range_sum(1, 4) == -3);
    assert(sums.range_sum(4, 5) == 7);
    assert(sums.range_sum(2, 2) == 0);
}

void test_against_reference_models() {
    constexpr std::size_t count = 32;
    cp::DisjointSet sets(count);
    cp::FenwickTree sums(count);
    std::array<std::size_t, count> labels{};
    std::array<std::int64_t, count> values{};
    std::iota(labels.begin(), labels.end(), std::size_t{0});

    std::mt19937 random(601);
    for (int step = 0; step < 400; ++step) {
        auto first = random() % count;
        auto second = random() % count;
        const auto previous = labels[second];
        const auto replacement = labels[first];
        assert(sets.unite(first, second) == (previous != replacement));
        for (auto& label : labels) {
            if (label == previous) {
                label = replacement;
            }
        }
        std::size_t component_size = 0;
        for (std::size_t vertex = 0; vertex < count; ++vertex) {
            const bool connected = labels[vertex] == replacement;
            assert(sets.connected(first, vertex) == connected);
            component_size += connected;
        }
        assert(sets.component_size(first) == component_size);

        const auto delta = static_cast<std::int64_t>(random() % 201) - 100;
        sums.add(first, delta);
        values[first] += delta;
        first = random() % (count + 1);
        second = random() % (count + 1);
        if (first > second) {
            std::swap(first, second);
        }
        const auto expected = std::accumulate(values.begin() + first, values.begin() + second,
                                              std::int64_t{0});
        assert(sums.range_sum(first, second) == expected);
    }
}

int main() {
    test_known_cases();
    test_against_reference_models();
}
