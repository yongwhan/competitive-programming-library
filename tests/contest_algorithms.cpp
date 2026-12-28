// SPDX-License-Identifier: MIT

#include "data-structures/range_add_sum.hpp"
#include "data-structures/rollback_disjoint_set.hpp"
#include "data-structures/rollback_union_find.hpp"
#include "data-structures/sparse_table.hpp"
#include "dynamic-programming/longest_increasing_subsequence.hpp"
#include "graphs/minimum_spanning_forest.hpp"
#include "graphs/strongly_connected_components.hpp"
#include "graphs/unweighted_graph.hpp"
#include "strings/pattern_occurrences.hpp"
#include "strings/pattern_matching.hpp"
#include "strings/z_function.hpp"
#include "strings/suffix_array.hpp"
#include "strings/suffix_index.hpp"
#include "trees/lowest_common_ancestor.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <random>
#include <string>
#include <vector>

void test_rollback_union_find() {
    cp::RollbackUnionFind sets(5);
    const auto empty = sets.snapshot();
    assert(sets.unite(0, 1));
    assert(sets.unite(3, 4));
    const auto pairs = sets.snapshot();
    assert(!sets.unite(0, 1));
    assert(sets.snapshot() == pairs);
    assert(sets.unite(1, 4));
    assert(sets.component_size(3) == 4);
    sets.rollback(pairs);
    assert(sets.find(0) != sets.find(4));
    assert(sets.component_size(3) == 2);
    sets.rollback(empty);
    for (int i = 0; i < 5; ++i) {
        assert(sets.find(i) == i && sets.component_size(i) == 1);
    }
}

void test_rollback(std::mt19937& rng) {
    constexpr std::size_t count = 10;
    cp::RollbackDisjointSet sets(count);
    std::vector<std::size_t> labels(count);
    std::iota(labels.begin(), labels.end(), 0);
    const auto visit = [&](const auto& self, int depth, std::vector<std::size_t> model) -> void {
        const auto snap = sets.snapshot();
        for (int i = 0; i < 4; ++i) {
            const auto a = rng() % count;
            const auto b = rng() % count;
            const auto old = model[b];
            assert(sets.unite(a, b) == (model[a] != old));
            std::replace(model.begin(), model.end(), old, model[a]);
            for (std::size_t vertex = 0; vertex < count; ++vertex) {
                assert(sets.component_size(vertex) ==
                       static_cast<std::size_t>(std::count(model.begin(), model.end(), model[vertex])));
                for (std::size_t other = 0; other < count; ++other) {
                    assert((sets.find(vertex) == sets.find(other)) == (model[vertex] == model[other]));
                }
            }
            if (depth > 0) {
                self(self, depth - 1, model);
            }
        }
        sets.rollback(snap);
    };
    visit(visit, 4, labels);
    assert(sets.components() == count);
    assert(sets.snapshot() == 0);
}

void test_ranges(std::mt19937& rng) {
    for (std::size_t count = 0; count <= 35; ++count) {
        std::vector<std::int64_t> values(count);
        for (auto& value : values) {
            value = static_cast<int>(rng() % 51) - 25;
        }
        const auto minimum = [](auto a, auto b) { return std::min(a, b); };
        const cp::SparseTable sparse(values, minimum);
        for (std::size_t left = 0; left < count; ++left) {
            for (auto right = left + 1; right <= count; ++right) {
                assert(sparse.fold(left, right) ==
                       *std::min_element(values.begin() + left, values.begin() + right));
            }
        }

        cp::RangeAddSum tree(values);
        for (int i = 0; i < 300; ++i) {
            auto left = rng() % (count + 1);
            auto right = rng() % (count + 1);
            if (left > right) {
                std::swap(left, right);
            }
            const auto delta = static_cast<int>(rng() % 51) - 25;
            tree.add(left, right, delta);
            for (auto k = left; k < right; ++k) {
                values[k] += delta;
            }
            assert(tree.sum(0, count) == std::accumulate(values.begin(), values.end(), std::int64_t{0}));
            right = left + rng() % (count + 1 - left);
            assert(tree.sum(left, right) ==
                   std::accumulate(values.begin() + left, values.begin() + right, std::int64_t{0}));
        }
    }
}

void test_dag_longest_path() {
    const cp::AdjacencyList graph{{1, 3, 3}, {2}, {}, {4}, {1}, {}};
    const auto path = cp::dag_longest_path(graph, 0, 2);
    assert(path && (*path == std::vector<std::size_t>{0, 3, 4, 1, 2}));
    const auto unreachable = cp::dag_longest_path(graph, 0, 5);
    assert(unreachable && unreachable->empty());
    assert((cp::dag_longest_path(graph, 5, 5) == std::vector<std::size_t>{5}));
    assert(!cp::dag_longest_path({{1}, {}, {2}}, 0, 1));

    cp::AdjacencyList chain(100'000);
    for (std::size_t vertex = 1; vertex < chain.size(); ++vertex) {
        chain[vertex].push_back(vertex - 1);
    }
    const auto full = cp::dag_longest_path(chain, chain.size() - 1, 0);
    assert(full && full->size() == chain.size());
    assert(full->front() == chain.size() - 1 && full->back() == 0);
}

void test_graphs(std::mt19937& rng) {
    assert(cp::topological_order({})->empty());
    assert(cp::strongly_connected_components({}).count == 0);
    for (unsigned bits = 0; bits < 512; ++bits) {
        constexpr std::size_t count = 3;
        cp::AdjacencyList graph(count);
        std::size_t distance[count][count];
        for (std::size_t a = 0; a < count; ++a) {
            for (std::size_t b = 0; b < count; ++b) {
                const bool edge = (bits & (1u << (a * count + b))) != 0;
                distance[a][b] = edge ? 1 : count + 1;
                if (edge) {
                    graph[a].push_back(b);
                }
            }
        }
        for (std::size_t k = 0; k < count; ++k) {
            for (std::size_t a = 0; a < count; ++a) {
                for (std::size_t b = 0; b < count; ++b) {
                    distance[a][b] = std::min(distance[a][b], distance[a][k] + distance[k][b]);
                }
            }
        }
        const auto components = cp::strongly_connected_components(graph);
        const auto order = cp::topological_order(graph);
        bool cycle = false;
        for (std::size_t a = 0; a < count; ++a) {
            assert(components.component[a] < components.count);
            const auto actual = cp::breadth_first_distances(graph, a);
            cycle = cycle || distance[a][a] <= count;
            for (std::size_t b = 0; b < count; ++b) {
                if (a == b) {
                    assert(actual[b] == 0);
                } else if (distance[a][b] <= count) {
                    assert(actual[b] == distance[a][b]);
                } else {
                    assert(!actual[b]);
                }
                const bool same = a == b || (distance[a][b] <= count && distance[b][a] <= count);
                assert((components.component[a] == components.component[b]) == same);
                if (!same && distance[a][b] <= count) {
                    assert(components.component[a] < components.component[b]);
                }
            }
            if (order) {
                assert(order->size() == count);
                const auto position = std::find(order->begin(), order->end(), a);
                assert(position != order->end());
                for (const auto to : graph[a]) {
                    assert(position < std::find(order->begin(), order->end(), to));
                }
            }
        }
        assert(order.has_value() == !cycle);
    }

    constexpr std::size_t count = 100;
    for (int trial = 0; trial < 12; ++trial) {
        cp::AdjacencyList tree(count);
        std::vector<std::size_t> parent(count);
        std::vector<std::size_t> depth(count);
        for (std::size_t i = 1; i < count; ++i) {
            parent[i] = rng() % i;
            depth[i] = depth[parent[i]] + 1;
            tree[i].push_back(parent[i]);
            tree[parent[i]].push_back(i);
        }
        const cp::LowestCommonAncestor ancestors(tree, 0);
        for (std::size_t a = 0; a < count; ++a) {
            auto vertex = a;
            for (std::size_t k = 0; k <= depth[a]; ++k) {
                assert(ancestors.kth_ancestor(a, k) == vertex);
                vertex = parent[vertex];
            }
            assert(!ancestors.kth_ancestor(a, depth[a] + 1));
            for (std::size_t b = 0; b < count; ++b) {
                auto x = a;
                auto y = b;
                while (x != y) {
                    if (depth[x] > depth[y]) {
                        x = parent[x];
                    } else {
                        y = parent[y];
                    }
                }
                assert(ancestors.lca(a, b) == x);
                assert(ancestors.distance(a, b) == depth[a] + depth[b] - 2 * depth[x]);
                std::vector<std::size_t> path;
                for (auto vertex = a; vertex != x; vertex = parent[vertex]) {
                    path.push_back(vertex);
                }
                path.push_back(x);
                std::vector<std::size_t> down;
                for (auto vertex = b; vertex != x; vertex = parent[vertex]) {
                    down.push_back(vertex);
                }
                path.insert(path.end(), down.rbegin(), down.rend());
                for (std::size_t k = 0; k < path.size(); ++k) {
                    assert(ancestors.kth_on_path(a, b, k) == path[k]);
                }
                assert(!ancestors.kth_on_path(a, b, path.size()));
            }
        }
    }
    assert(cp::minimum_spanning_forest(0, {}).components == 0);
    const auto forest = cp::minimum_spanning_forest(5, {
        {0, 0, -99}, {0, 1, 2}, {0, 1, -1}, {1, 2, 2}, {0, 2, 2}, {3, 4, 3},
    });
    assert(forest.components == 2);
    assert((forest.edge_indices == std::vector<std::size_t>{2, 3, 5}));
}

void test_strings_and_lis(std::mt19937& rng) {
    assert(cp::suffix_index("").first.empty());
    assert((cp::suffix_index(std::string(1, '\0')).first == std::vector<std::size_t>{0}));
    for (unsigned bits = 0; bits < 256; ++bits) {
        std::string text(8, '\0');
        for (unsigned i = 0; i < text.size(); ++i) {
            if ((bits & (1u << i)) != 0) {
                text[i] = 'a';
            }
        }
        const auto z = cp::z_function(text);
        assert(z.front() == 0);
        for (std::size_t i = 1; i < text.size(); ++i) {
            std::size_t length = 0;
            while (i + length < text.size() && text[length] == text[i + length]) {
                ++length;
            }
            assert(z[i] == length);
        }

        const auto order = cp::suffix_array(text);
        const auto lcp = cp::longest_common_prefixes(text, order);
        assert(cp::suffix_index(text) == std::make_pair(order, lcp));
        assert(lcp.size() + 1 == order.size());
        for (std::size_t i = 0; i < lcp.size(); ++i) {
            const auto first = text.substr(order[i]);
            const auto second = text.substr(order[i + 1]);
            const auto end = std::mismatch(first.begin(), first.end(), second.begin(), second.end());
            assert(lcp[i] == static_cast<std::size_t>(end.first - first.begin()));
        }
        for (const std::string& pattern : {std::string{}, std::string("aaa"), std::string("a\0a", 3)}) {
            std::vector<std::size_t> expected;
            for (std::size_t i = 0; i <= text.size(); ++i) {
                if (text.compare(i, pattern.size(), pattern) == 0) {
                    expected.push_back(i);
                }
            }
            assert(cp::kmp_matches(text, pattern) == expected);
            assert(cp::pattern_occurrences(text, pattern) == expected);
        }

        std::vector<int> values(bits % 32);
        for (auto& value : values) {
            value = static_cast<int>(rng() % 15) - 7;
        }
        std::vector<std::size_t> length(values.size(), 1);
        std::size_t best = 0;
        for (std::size_t i = 0; i < values.size(); ++i) {
            for (std::size_t j = 0; j < i; ++j) {
                if (values[j] < values[i]) {
                    length[i] = std::max(length[i], length[j] + 1);
                }
            }
            best = std::max(best, length[i]);
        }
        const auto answer = cp::longest_increasing_subsequence(values);
        assert(answer.size() == best);
        for (std::size_t i = 0; i < answer.size(); ++i) {
            assert(answer[i] < values.size());
            if (i > 0) {
                assert(answer[i - 1] < answer[i]);
                assert(values[answer[i - 1]] < values[answer[i]]);
            }
        }
    }
    assert(cp::longest_common_prefixes("", {}).empty());
    assert(cp::kmp_matches("", "a").empty());
    assert(cp::z_function("").empty());
}

int main() {
    std::mt19937 rng(2026);
    test_rollback(rng);
    test_rollback_union_find();
    test_ranges(rng);
    test_graphs(rng);
    test_dag_longest_path();
    test_strings_and_lis(rng);
}
