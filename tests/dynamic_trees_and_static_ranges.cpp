// SPDX-License-Identifier: MIT
#include "data-structures/disjoint_sparse_table.hpp"
#include "data-structures/splay_tree.hpp"
#include "trees/link_cut_tree.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iterator>
#include <optional>
#include <random>
#include <set>
#include <string>
#include <vector>

void test_link_cut_tree() {
    std::mt19937 rng(1307);
    for (std::size_t n = 1; n <= 24; ++n) {
        std::vector<std::string> values(n, "a");
        cp::LinkCutTree forest(values, std::string{}, std::plus<>{});
        std::vector<std::vector<std::size_t>> graph(n);
        const auto path_to = [&](std::size_t source, std::size_t target) {
            std::vector<std::size_t> parent(n, n), order{source};
            parent[source] = source;
            for (std::size_t i = 0; i < order.size(); ++i) {
                for (auto to : graph[order[i]]) {
                    if (parent[to] == n) {
                        parent[to] = order[i];
                        order.push_back(to);
                    }
                }
            }
            std::vector<std::size_t> path;
            if (parent[target] != n) {
                for (auto v = target; v != source; v = parent[v]) {
                    path.push_back(v);
                }
                path.push_back(source);
                std::reverse(path.begin(), path.end());
            }
            return path;
        };

        for (int operation = 0; operation < 480; ++operation) {
            const auto u = rng() % n;
            auto v = rng() % n;
            const auto path = path_to(u, v);
            switch (rng() % 5) {
                case 0:
                    assert(forest.link(u, v) == path.empty());
                    if (path.empty()) {
                        graph[u].push_back(v);
                        graph[v].push_back(u);
                    }
                    break;
                case 1: {
                    if (!graph[u].empty() && rng() % 2 == 0) {
                        v = graph[u][rng() % graph[u].size()];
                    }
                    const auto edge = std::find(graph[u].begin(), graph[u].end(), v);
                    const bool adjacent = edge != graph[u].end();
                    assert(forest.cut(u, v) == adjacent);
                    if (adjacent) {
                        graph[u].erase(edge);
                        graph[v].erase(std::find(graph[v].begin(), graph[v].end(), u));
                    }
                    break;
                }
                case 2:
                    values[u] = static_cast<char>('A' + rng() % 26);
                    forest.set(u, values[u]);
                    break;
                case 3:
                    assert(forest.connected(u, v) == !path.empty());
                    break;
                case 4: {
                    std::string expected;
                    for (auto vertex : path) {
                        expected += values[vertex];
                    }
                    const auto answer = forest.path_fold(u, v);
                    const auto reverse_answer = forest.path_fold(v, u);
                    assert(answer.has_value() == !path.empty());
                    assert(reverse_answer.has_value() == !path.empty());
                    if (answer) {
                        assert(*answer == expected);
                        std::reverse(expected.begin(), expected.end());
                        assert(*reverse_answer == expected);
                    }
                    break;
                }
            }
        }
    }
}

void test_link_cut_tree_at_scale() {
    constexpr std::size_t n = 200'000, queries = 200'000;
    const std::vector<std::int64_t> values(n, 1);
    cp::LinkCutTree forest(values, std::int64_t{0}, std::plus<>{});
    for (std::size_t vertex = 1; vertex < n; ++vertex) {
        assert(forest.link(vertex - 1, vertex));
    }
    assert(forest.path_fold(n - 1, 0) == static_cast<std::int64_t>(n));

    std::size_t near = 1, far = n - 1;
    for (std::size_t round = 0; round < queries / 4; ++round) {
        assert(forest.cut(0, near));
        assert(forest.link(0, far));
        std::swap(near, far);
        forest.set(0, 2 + static_cast<std::int64_t>(round));
        assert(forest.path_fold(0, far) == static_cast<std::int64_t>(n + round + 1));
    }
}

void test_splay_tree() {
    cp::SplayTree<int> tree;
    std::set<int> reference;
    std::mt19937 rng(851);
    for (int operation = 0; operation < 12'000; ++operation) {
        const int key = static_cast<int>(rng() % 180) - 90;
        switch (rng() % 7) {
            case 0: assert(tree.insert(key) == reference.insert(key).second); break;
            case 1: assert(tree.erase(key) == (reference.erase(key) != 0)); break;
            case 2: assert(tree.contains(key) == (reference.count(key) != 0)); break;
            case 3: {
                const auto k = rng() % (reference.size() + 2);
                const auto answer = tree.kth(k);
                if (k < reference.size()) {
                    assert(answer == *std::next(reference.begin(), static_cast<std::ptrdiff_t>(k)));
                } else {
                    assert(!answer);
                }
                break;
            }
            case 4: {
                const auto first = reference.lower_bound(key);
                const auto last = reference.upper_bound(key);
                assert(tree.rank(key) == static_cast<std::size_t>(std::distance(reference.begin(), first)));
                assert(tree.count_through(key) == static_cast<std::size_t>(std::distance(reference.begin(), last)));
                break;
            }
            case 5: {
                const auto it = reference.lower_bound(key);
                const auto answer = tree.lower_bound(key);
                assert(it == reference.end() ? !answer : answer == *it);
                break;
            }
            case 6: {
                const auto it = reference.upper_bound(key);
                const auto answer = tree.floor(key);
                assert(it == reference.begin() ? !answer : answer == *std::prev(it));
                break;
            }
        }
        assert(tree.size() == reference.size());
    }

    cp::SplayTree<int, std::greater<>> descending;
    assert(descending.insert(3) && descending.insert(7) && descending.insert(5));
    assert(descending.kth(0) == 7 && descending.kth(2) == 3);
    assert(descending.rank(5) == 1 && descending.count_through(5) == 2);
    assert(descending.lower_bound(6) == 5 && descending.floor(6) == 7);
}

void test_splay_tree_at_scale() {
    constexpr int n = 500'000, queries = 500'000;
    cp::SplayTree<int> tree;
    for (int key = 0; key < n; ++key) {
        assert(tree.insert(key));
    }
    // Sorted insertion can create a deep spine before a search splays it.
    assert(tree.kth(0) == 0 && tree.kth(n - 1) == n - 1);
    for (int i = 0; i < queries / 4; ++i) {
        assert(tree.erase(i));
        assert(tree.insert(n + i));
        assert(tree.kth(n - 1) == n + i);
        assert(tree.rank(i + 1) == 0);
    }
    assert(tree.size() == n);
}

void test_disjoint_sparse_table() {
    const cp::DisjointSparseTable empty(std::vector<std::string>{}, std::plus<>{});
    assert(empty.size() == 0);
    std::mt19937 rng(611);
    for (std::size_t n = 1; n <= 90; ++n) {
        std::vector<std::string> values;
        for (std::size_t i = 0; i < n; ++i) {
            values.push_back(std::to_string(rng() % 100) + ",");
        }
        const cp::DisjointSparseTable table(values, std::plus<>{});
        assert(table.size() == n);
        for (std::size_t begin = 0; begin < n; ++begin) {
            std::string expected;
            for (std::size_t end = begin + 1; end <= n; ++end) {
                expected += values[end - 1];
                assert(table.fold(begin, end) == expected);
            }
        }
    }
}

void test_disjoint_sparse_table_at_scale() {
    constexpr std::size_t n = 500'000, queries = 500'000;
    constexpr std::uint64_t top = 1'000'000'000;
    std::vector<std::uint64_t> values(n);
    for (std::size_t i = 0; i < n; ++i) {
        values[i] = top - i;
    }
    const cp::DisjointSparseTable table(values, std::plus<>{});
    std::mt19937 rng(668);
    for (std::size_t query = 0; query < queries; ++query) {
        const auto begin = rng() % n;
        const auto end = begin + 1 + rng() % (n - begin);
        const std::uint64_t length = end - begin;
        const auto expected = length * top - length * (begin + end - 1) / 2;
        assert(table.fold(begin, end) == expected);
    }
}

int main() {
    test_link_cut_tree();
    test_link_cut_tree_at_scale();
    test_splay_tree();
    test_splay_tree_at_scale();
    test_disjoint_sparse_table();
    test_disjoint_sparse_table_at_scale();
}
