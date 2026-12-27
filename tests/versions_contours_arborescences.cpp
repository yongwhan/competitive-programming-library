// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <string>
#include <vector>

#include "data-structures/persistent_lazy_segment_tree.hpp"
#include "graphs/directed_arborescence.hpp"
#include "trees/tree_distance_sums.hpp"

namespace {

void test_persistent_versions() {
    struct Action { std::int64_t scale, shift; };
    const auto plus = [](auto a, auto b) { return a + b; };
    const auto map = [](Action action, std::int64_t sum, std::size_t length) {
        return action.scale * sum + action.shift * static_cast<std::int64_t>(length);
    };
    const auto compose = [](Action newer, Action older) {
        return Action{newer.scale * older.scale, newer.scale * older.shift + newer.shift};
    };
    std::mt19937 random(2701);
    using Tree = cp::PersistentLazySegmentTree<
        std::int64_t, Action, decltype(plus), decltype(map), decltype(compose)>;
    for (std::size_t n = 0; n < 34; ++n) {
        const std::vector<std::int64_t> start(n, 2);
        Tree tree(start, 0, plus, map, compose);
        std::vector<Tree::Root> roots{tree.initial_root()};
        std::vector<std::vector<std::int64_t>> model{start};
        for (int step = 0; step < 400; ++step) {
            const auto from = random() % roots.size();
            const auto other = random() % roots.size();
            const auto begin = random() % (n + 1);
            const auto end = begin + random() % (n + 1 - begin);
            auto next = model[from];
            if (step % 2 == 0) {
                const Action action{static_cast<int>(random() % 3) - 1,
                                    static_cast<int>(random() % 13) - 6};
                for (auto i = begin; i < end; ++i) {
                    next[i] = action.scale * next[i] + action.shift;
                }
                roots.push_back(tree.apply(roots[from], begin, end, action));
            } else {
                std::copy(model[other].begin() + begin, model[other].begin() + end, next.begin() + begin);
                roots.push_back(tree.copy_range(roots[from], roots[other], begin, end));
            }
            model.push_back(next);
            for (const auto version : {std::size_t{0}, from, other, roots.size() - 1}) {
                const auto expected = std::accumulate(model[version].begin() + begin,
                                                       model[version].begin() + end, std::int64_t{0});
                assert(tree.fold(roots[version], begin, end) == expected);
                assert(tree.fold(roots[version], 0, n) ==
                       std::accumulate(model[version].begin(), model[version].end(), std::int64_t{0}));
            }
        }
    }

    const auto join = [](const auto& a, const auto& b) { return a + b; };
    const auto replace = [](char ch, const std::string&, std::size_t count) {
        return std::string(count, ch);
    };
    const auto compose_assignment = [](char newer, char) { return newer; };
    cp::PersistentLazySegmentTree<std::string, char, decltype(join), decltype(replace),
                                  decltype(compose_assignment)>
        ordered({"a", "b", "c", "d", "e"}, {}, join, replace, compose_assignment);
    const auto initial = ordered.initial_root();
    const auto left = ordered.apply(initial, 0, 5, 'x');
    const auto right = ordered.apply(initial, 1, 5, 'y');
    const auto merged = ordered.copy_range(left, right, 0, 3);
    assert(ordered.fold(initial, 0, 5) == "abcde");
    assert(ordered.fold(left, 0, 5) == "xxxxx");
    assert(ordered.fold(merged, 0, 5) == "ayyxx");
}

void test_distance_sums() {
    std::mt19937 random(1034);
    for (std::size_t n = 1; n <= 70; ++n) {
        cp::AdjacencyList tree(n);
        for (std::size_t vertex = 1; vertex < n; ++vertex) {
            const auto parent = random() % vertex;
            tree[parent].push_back(vertex);
            tree[vertex].push_back(parent);
        }
        cp::TreeDistanceSums sums(tree);
        std::vector<std::int64_t> values(n);
        for (int step = 0; step < 300; ++step) {
            const auto vertex = random() % n;
            const auto delta = static_cast<int>(random() % 80) - 40;
            values[vertex] += delta;
            sums.add(vertex, delta);

            const auto center = random() % n;
            std::vector<std::size_t> distance(n, n), queue{center};
            distance[center] = 0;
            for (std::size_t i = 0; i < queue.size(); ++i) {
                for (const auto to : tree[queue[i]]) {
                    if (distance[to] == n) {
                        distance[to] = distance[queue[i]] + 1;
                        queue.push_back(to);
                    }
                }
            }
            const auto lower = random() % (n + 1);
            const auto upper = lower + random() % (n + 3 - lower);
            std::int64_t expected = 0;
            for (std::size_t i = 0; i < n; ++i) {
                if (lower <= distance[i] && distance[i] < upper) {
                    expected += values[i];
                }
            }
            assert(sums.sum(center, lower, upper) == expected);
        }
    }

    constexpr std::size_t size = 100000;
    cp::AdjacencyList line(size);
    for (std::size_t i = 1; i < size; ++i) {
        line[i - 1].push_back(i);
        line[i].push_back(i - 1);
    }
    cp::TreeDistanceSums sums(line);
    sums.add(0, 2);
    sums.add(size - 1, 3);
    assert(sums.sum(size / 2, size / 2 - 1, size / 2) == 3);
    assert(sums.sum(size / 2, size / 2 - 1, size / 2 + 1) == 5);
}

constexpr auto impossible = std::numeric_limits<std::int64_t>::max();

std::int64_t arborescence_weight(std::size_t root, const std::vector<cp::ArborescenceEdge>& edges,
                                const std::vector<std::size_t>& picked) {
    const auto n = picked.size();
    assert(picked[root] == edges.size());
    std::int64_t weight = 0;
    for (std::size_t vertex = 0; vertex < n; ++vertex) {
        if (vertex == root) {
            continue;
        }
        assert(picked[vertex] < edges.size() && edges[picked[vertex]].to == vertex);
        auto at = vertex;
        for (std::size_t step = 0; at != root && step < n; ++step) {
            at = edges[picked[at]].from;
        }
        if (at != root) {
            return impossible;
        }
        weight += edges[picked[vertex]].weight;
    }
    return weight;
}

void test_directed_arborescence() {
    std::mt19937 random(9035);
    for (std::size_t n = 1; n <= 6; ++n) {
        for (int trial = 0; trial < 300; ++trial) {
            const auto root = random() % n;
            std::vector<cp::ArborescenceEdge> edges;
            std::vector<std::vector<std::size_t>> incoming(n);
            for (std::size_t i = 0; i < 3 * n; ++i) {
                const auto from = random() % n;
                const auto to = random() % n;
                if (from != to && to != root) {
                    incoming[to].push_back(edges.size());
                }
                edges.push_back({from, to, static_cast<int>(random() % 21) - 10});
            }
            std::vector<std::size_t> picked(n, edges.size());
            const auto brute = [&](const auto& solve, std::size_t at) -> std::int64_t {
                if (at == n) {
                    return arborescence_weight(root, edges, picked);
                }
                if (at == root) {
                    return solve(solve, at + 1);
                }
                auto best = impossible;
                for (const auto edge : incoming[at]) {
                    picked[at] = edge;
                    best = std::min(best, solve(solve, at + 1));
                }
                return best;
            };
            const auto expected = brute(brute, 0);
            const auto result = cp::minimum_arborescence(n, root, edges);
            assert(result.has_value() == (expected != impossible));
            if (result) {
                assert(arborescence_weight(root, edges, *result) == expected);
            }
        }
    }

    const std::vector<cp::ArborescenceEdge> nested{{1, 2, 0}, {2, 1, 0}, {2, 3, 0},
                                                 {3, 1, 1}, {0, 3, 4}, {0, 1, 10}};
    const auto result = cp::minimum_arborescence(4, 0, nested);
    assert(result && arborescence_weight(0, nested, *result) == 5);

    constexpr std::size_t chain = 50000;
    std::vector<cp::ArborescenceEdge> deep{{0, 1, static_cast<std::int64_t>(chain)}};
    for (std::size_t i = 2; i < chain; ++i) {
        deep.push_back({i - 1, i, 0});
        deep.push_back({i, 1, static_cast<std::int64_t>(i) - 2});
    }
    const auto expanded = cp::minimum_arborescence(chain, 0, deep);
    assert(expanded && (*expanded)[0] == deep.size());
    for (std::size_t i = 1; i < chain; ++i) {
        const auto& edge = deep[(*expanded)[i]];
        assert(edge.from == i - 1 && edge.to == i);
    }
}

}  // namespace

int main() {
    test_persistent_versions();
    test_distance_sums();
    test_directed_arborescence();
}
