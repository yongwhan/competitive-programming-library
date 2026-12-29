// SPDX-License-Identifier: MIT

#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <string>
#include <utility>
#include <vector>

#include "data-structures/aggregate_queue.hpp"
#include "data-structures/disjoint_set.hpp"
#include "data-structures/fenwick_tree.hpp"
#include "data-structures/potential_constraints.hpp"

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

void test_fenwick_build_and_order() {
    const cp::FenwickTree signed_values(std::vector<std::int64_t>{7, -2, 0, -11, 4});
    assert(signed_values.range_sum(1, 5) == -9);
    assert(!cp::FenwickTree(0).find_by_order(0));

    const auto maximum = std::numeric_limits<std::int64_t>::max();
    const cp::FenwickTree large(std::vector<std::int64_t>{0, maximum, 0});
    assert(large.find_by_order(maximum - 1) == 1);
    assert(!large.find_by_order(maximum));

    std::mt19937 random(1967);
    for (const std::size_t count : {1, 3, 16, 25}) {
        std::vector<std::int64_t> values(count);
        for (auto& value : values) {
            value = random() % 5;
        }
        cp::FenwickTree counts(values);
        for (int round = 0; round < 100; ++round) {
            std::int64_t rank = 0;
            assert(!counts.find_by_order(-1));
            for (std::size_t i = 0; i < count; ++i) {
                for (int copy = 0; copy < values[i]; ++copy) {
                    assert(counts.find_by_order(rank++) == i);
                }
                assert(counts.prefix_sum(i + 1) == rank);
            }
            assert(!counts.find_by_order(rank));
            const auto index = random() % count;
            const auto replacement = static_cast<std::int64_t>(random() % 5);
            counts.add(index, replacement - values[index]);
            values[index] = replacement;
        }
    }
}

void test_aggregate_queue() {
    const auto concatenate = [](const std::string& first, const std::string& second) {
        return first + second;
    };
    cp::AggregateQueue queue(std::string{}, concatenate);
    std::deque<std::string> reference;
    std::mt19937 random(238);
    for (int step = 0; step < 4000; ++step) {
        if (reference.empty() || (reference.size() < 40 && random() % 2 == 0)) {
            std::string value(1, static_cast<char>('a' + random() % 26));
            reference.push_back(value);
            queue.push(std::move(value));
        } else {
            reference.pop_front();
            queue.pop();
        }
        assert(queue.empty() == reference.empty());
        assert(queue.size() == reference.size());
        assert(queue.fold() == std::accumulate(reference.begin(), reference.end(), std::string{}));
    }
    while (!queue.empty()) {
        queue.pop();
    }
    assert(queue.fold().empty());
    queue.push("again");
    assert(queue.fold() == "again");
}

void test_potential_constraints() {
    const std::vector<cp::PotentialQuery<int>> queries{
        {1, 0, std::nullopt}, {1, 0, 7}, {2, 1, -3}, {2, 0, 9},
        {2, 0, std::nullopt}, {0, 2, std::nullopt}, {3, 3, std::nullopt}
    };
    std::vector<std::optional<int>> answers;
    cp::process_potential_queries(4, queries, 0,
        [](int a, int b) { return a + b; }, [](int a) { return -a; },
        [&](bool accepted) { answers.push_back(accepted); },
        [&](std::optional<int> value) { answers.push_back(value); });
    assert((answers == std::vector<std::optional<int>>{std::nullopt, 1, 1, 0, 4, -4, 0}));
}

int main() {
    test_known_cases();
    test_against_reference_models();
    test_fenwick_build_and_order();
    test_aggregate_queue();
    test_potential_constraints();
}
