// SPDX-License-Identifier: MIT
#include "data-structures/dense_fenwick_tree_2d.hpp"
#include "data-structures/fenwick_tree_2d.hpp"
#include "data-structures/implicit_treap.hpp"
#include "graphs/dominator_tree.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <random>
#include <string>
#include <vector>

void test_fenwick_tree_2d() {
    using Point = cp::FenwickTree2D::Point;
    cp::DenseFenwick2D dense(4, {{1, -10}, {1, -10}, {3, 20}});
    dense.add(1, -10, 4);
    dense.add(1, -10, -1);
    dense.add(3, 20, 7);
    assert(dense.prefix_sum(0, 30) == 0);
    assert(dense.prefix_sum(2, -10) == 0);
    assert(dense.prefix_sum(3, 30) == 3);
    assert(dense.prefix_sum(4, 30) == 10);

    cp::FenwickTree2D empty({});
    assert(!empty.add(1, 2, 3) && empty.rectangle_sum(-10, -10, 10, 10) == 0);

    std::mt19937 rng(727);
    const auto coordinate = [&] { return static_cast<std::int64_t>(rng() % 23) - 11; };
    std::vector<Point> locations;
    std::map<Point, std::int64_t> reference;
    for (int i = 0; i < 100; ++i) {
        locations.emplace_back(coordinate(), coordinate());
        reference[locations.back()] = 0;
    }
    cp::FenwickTree2D tree(locations);
    for (int i = 0; i < 3'000; ++i) {
        const auto point = i % 3 == 0 ? locations[rng() % locations.size()] : Point{coordinate(), coordinate()};
        const auto delta = coordinate();
        const auto found = reference.find(point);
        assert(tree.add(point.first, point.second, delta) == (found != reference.end()));
        if (found != reference.end()) {
            found->second += delta;
        }

        auto x_begin = coordinate(), x_end = coordinate();
        auto y_begin = coordinate(), y_end = coordinate();
        if (x_begin > x_end) {
            std::swap(x_begin, x_end);
        }
        if (y_begin > y_end) {
            std::swap(y_begin, y_end);
        }
        std::int64_t expected = 0;
        for (const auto& [coordinates, weight] : reference) {
            const auto [x, y] = coordinates;
            if (x_begin <= x && x < x_end && y_begin <= y && y < y_end) {
                expected += weight;
            }
        }
        assert(tree.rectangle_sum(x_begin, y_begin, x_end, y_end) == expected);
    }

    const auto low = std::numeric_limits<std::int64_t>::min();
    const auto high = std::numeric_limits<std::int64_t>::max();
    cp::FenwickTree2D extremes({{low, low}, {high - 1, high - 1}, {high, high}});
    assert(extremes.add(low, low, 7));
    assert(extremes.add(high - 1, high - 1, 13));
    assert(extremes.add(high, high, 29));
    assert(extremes.rectangle_sum(low, low, high, high) == 20);
    assert(extremes.prefix_sum(low, high) == 0);

    cp::FenwickTree2D cancellations({{0, 0}, {1, 0}, {2, 0}});
    assert(cancellations.add(0, 0, -high));
    assert(cancellations.add(1, 0, high));
    assert(cancellations.add(2, 0, 1));
    assert(cancellations.rectangle_sum(1, 1, 3, 1) == 0);
    assert(cancellations.rectangle_sum(1, 0, 1, 1) == 0);
    assert(cancellations.rectangle_sum(1, 0, 2, 1) == high);
}

void test_fenwick_tree_2d_at_scale() {
    constexpr std::int64_t initial = 100'000, queries = 100'000;
    constexpr std::int64_t locations_count = initial + queries / 2;
    constexpr std::int64_t weight = 1'000'000'000;
    std::vector<cp::FenwickTree2D::Point> locations;
    for (std::int64_t i = 0; i < locations_count; ++i) {
        locations.emplace_back(i, locations_count - i);
    }
    cp::FenwickTree2D tree(locations);
    for (std::int64_t i = 0; i < initial; ++i) {
        assert(tree.add(i, locations_count - i, weight));
    }
    for (std::int64_t round = 0; round < queries / 2; ++round) {
        const auto next = initial + round;
        assert(tree.add(next, locations_count - next, weight));
        const auto first = round / 2;
        assert(tree.rectangle_sum(0, 0, next + 1, locations_count - first + 1) ==
               (next - first + 1) * weight);
    }
}

void test_implicit_treap() {
    std::mt19937 rng(512);
    for (std::uint64_t seed = 0; seed < 20; ++seed) {
        std::string values = seed % 2 == 0 ? "" : "contest";
        std::vector<std::string> initial;
        for (const auto ch : values) {
            initial.emplace_back(1, ch);
        }
        cp::ImplicitTreap tree(initial, std::string{}, std::plus<>{}, seed);
        assert(tree.fold(0, tree.size()) == values);
        for (int i = 0; i < 500; ++i) {
            const auto position = rng() % (values.size() + 1);
            switch (rng() % 4) {
                case 0: {
                    const auto ch = static_cast<char>('a' + rng() % 26);
                    tree.insert(position, std::string(1, ch));
                    values.insert(position, 1, ch);
                    break;
                }
                case 1:
                    if (position < values.size()) {
                        tree.erase(position);
                        values.erase(position, 1);
                    }
                    break;
                case 2: {
                    const auto end = position + rng() % (values.size() - position + 1);
                    tree.reverse(position, end);
                    std::reverse(values.begin() + static_cast<std::ptrdiff_t>(position),
                                 values.begin() + static_cast<std::ptrdiff_t>(end));
                    break;
                }
                case 3: {
                    const auto end = position + rng() % (values.size() - position + 1);
                    assert(tree.fold(position, end) == values.substr(position, end - position));
                    break;
                }
            }
            assert(tree.size() == values.size() && tree.fold(0, tree.size()) == values);
        }
    }
}

void test_implicit_treap_at_scale() {
    constexpr std::size_t n = 200'000, queries = 200'000;
    constexpr std::int64_t offset = 900'000'000;
    std::vector<std::int64_t> values(n);
    for (std::size_t i = 0; i < n; ++i) {
        values[i] = offset + static_cast<std::int64_t>(i);
    }
    cp::ImplicitTreap tree(values, std::int64_t{0}, std::plus<>{});
    std::mt19937 rng(331);
    for (std::size_t round = 0; round < queries / 2; ++round) {
        tree.reverse(1, n - 1);
        const auto begin = 1 + rng() % (n - 2);
        const auto end = begin + 1 + rng() % (n - 1 - begin);
        const auto first = round % 2 == 0 ? n - 1 - begin : begin;
        const auto last = round % 2 == 0 ? n - end : end - 1;
        const auto length = static_cast<std::int64_t>(end - begin);
        assert(tree.fold(begin, end) == length * offset + length * static_cast<std::int64_t>(first + last) / 2);
    }
}

void test_dominator_tree() {
    std::mt19937 rng(892);
    for (std::size_t n = 1; n <= 14; ++n) {
        for (int trial = 0; trial < 140; ++trial) {
            cp::AdjacencyList graph(n);
            const auto edges = n * (1 + rng() % 5);
            for (std::size_t edge = 0; edge < edges; ++edge) {
                graph[rng() % n].push_back(rng() % n);
            }
            const auto source = rng() % n;
            const auto reach_without = [&](std::size_t removed) {
                std::vector<bool> seen(n);
                if (removed == source) {
                    return seen;
                }
                std::vector<std::size_t> queue{source};
                seen[source] = true;
                for (std::size_t i = 0; i < queue.size(); ++i) {
                    for (const auto to : graph[queue[i]]) {
                        if (to != removed && !seen[to]) {
                            seen[to] = true;
                            queue.push_back(to);
                        }
                    }
                }
                return seen;
            };
            const auto reachable = reach_without(n);
            std::vector<std::vector<bool>> reachable_without;
            for (std::size_t removed = 0; removed < n; ++removed) {
                reachable_without.push_back(reach_without(removed));
            }

            const auto parent = cp::dominator_tree(graph, source);
            assert(parent.size() == n && parent[source] == source);
            for (std::size_t target = 0; target < n; ++target) {
                if (target == source) {
                    continue;
                }
                if (!reachable[target]) {
                    assert(!parent[target]);
                    continue;
                }
                assert(parent[target] && *parent[target] != target);
                const auto immediate = *parent[target];
                assert(!reachable_without[immediate][target]);
                // The closest strict dominator is dominated by every other one.
                for (std::size_t removed = 0; removed < n; ++removed) {
                    if (removed != target && !reachable_without[removed][target]) {
                        assert(!reachable_without[removed][immediate]);
                    }
                }
            }
        }
    }
}

void test_dominator_tree_at_scale() {
    constexpr std::size_t n = 200'000;
    cp::AdjacencyList graph(n);
    for (std::size_t v = 1; v < n; ++v) {
        graph[v - 1].push_back(v);
    }
    // Evaluating this predecessor requires compressing the deep DFS chain.
    graph.back().push_back(1);
    const auto parent = cp::dominator_tree(graph, 0);
    assert(parent.size() == n && parent[0] == 0);
    for (std::size_t v = 1; v < n; ++v) {
        assert(parent[v] == v - 1);
    }
}

int main() {
    test_fenwick_tree_2d();
    test_fenwick_tree_2d_at_scale();
    test_implicit_treap();
    test_implicit_treap_at_scale();
    test_dominator_tree();
    test_dominator_tree_at_scale();
}
