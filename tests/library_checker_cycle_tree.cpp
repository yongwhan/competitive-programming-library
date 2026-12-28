// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <random>
#include <string>
#include <utility>
#include <vector>

#include "graphs/edge_indexed_cycle.hpp"
#include "trees/tree_isomorphism.hpp"
#include "trees/weighted_tree_diameter.hpp"

using Edges = std::vector<std::pair<std::size_t, std::size_t>>;

bool cycle_exists(std::size_t n, const Edges& edges, bool directed) {
    if (directed) {
        std::vector<std::vector<bool>> reachable(n, std::vector<bool>(n));
        for (const auto& [a, b] : edges) reachable[a][b] = true;
        for (std::size_t k = 0; k < n; ++k) for (std::size_t a = 0; a < n; ++a) {
            for (std::size_t b = 0; b < n; ++b) {
                reachable[a][b] = reachable[a][b] || (reachable[a][k] && reachable[k][b]);
            }
        }
        for (std::size_t v = 0; v < n; ++v) if (reachable[v][v]) return true;
        return false;
    }

    // Removing an edge leaves its endpoints connected exactly when it lies on a cycle.
    for (std::size_t excluded = 0; excluded < edges.size(); ++excluded) {
        const auto [source, target] = edges[excluded];
        std::vector<bool> reachable(n);
        reachable[source] = true;
        for (std::size_t step = 0; step < n; ++step) {
            for (std::size_t i = 0; i < edges.size(); ++i) {
                if (i == excluded) continue;
                const auto [a, b] = edges[i];
                if (reachable[a] || reachable[b]) reachable[a] = reachable[b] = true;
            }
        }
        if (reachable[target]) return true;
    }
    return false;
}

void check_cycle(std::size_t n, const Edges& edges, bool directed) {
    const auto cycle = cp::find_edge_indexed_cycle(n, edges, directed);
    assert(cycle.has_value() == cycle_exists(n, edges, directed));
    if (!cycle) return;
    const auto count = cycle->vertices.size();
    assert(count > 0 && cycle->edge_ids.size() == count);
    std::vector<bool> vertex_used(n), edge_used(edges.size());
    for (std::size_t i = 0; i < count; ++i) {
        const auto a = cycle->vertices[i], b = cycle->vertices[(i + 1) % count];
        const auto id = cycle->edge_ids[i];
        assert(a < n && b < n && id < edges.size());
        assert(!vertex_used[a] && !edge_used[id]);
        vertex_used[a] = edge_used[id] = true;
        const auto [from, to] = edges[id];
        assert((a == from && b == to) || (!directed && a == to && b == from));
    }
}

void test_edge_indexed_cycle() {
    check_cycle(0, {}, true);
    check_cycle(1, {{0, 0}}, false);
    check_cycle(2, {{0, 1}, {0, 1}}, false);
    check_cycle(2, {{0, 1}, {0, 1}}, true);
    check_cycle(4, {{2, 3}, {3, 2}}, true);

    std::mt19937 random(92137);
    for (std::size_t trial = 0; trial < 300; ++trial) {
        const std::size_t n = 1 + random() % 8;
        const std::size_t m = random() % 14;
        Edges edges;
        for (std::size_t i = 0; i < m; ++i) edges.emplace_back(random() % n, random() % n);
        check_cycle(n, edges, true);
        check_cycle(n, edges, false);
    }
}

void test_weighted_tree_diameter() {
    const auto empty = cp::weighted_tree_diameter({});
    assert(empty.length == 0 && empty.path.empty());
    const auto single = cp::weighted_tree_diameter({{}});
    assert(single.length == 0 && single.path == std::vector<std::size_t>{0});

    std::mt19937 random(13961);
    for (std::size_t trial = 0; trial < 250; ++trial) {
        const std::size_t n = 1 + random() % 10;
        constexpr std::uint64_t infinity = 1'000'000'000'000ULL;
        std::vector<std::vector<cp::WeightedEdge>> tree(n);
        std::vector<std::vector<std::uint64_t>> distance(n, std::vector<std::uint64_t>(n, infinity));
        for (std::size_t i = 0; i < n; ++i) distance[i][i] = 0;
        for (std::size_t v = 1; v < n; ++v) {
            const auto parent = random() % v;
            const std::uint64_t weight = (random() % 7) * 900'000'000ULL;
            tree[parent].push_back({v, weight});
            tree[v].push_back({parent, weight});
            distance[v][parent] = distance[parent][v] = weight;
        }

        const auto result = cp::weighted_tree_diameter(tree);
        assert(!result.path.empty());
        std::vector<bool> used(n);
        std::uint64_t observed = 0;
        for (std::size_t i = 0; i < result.path.size(); ++i) {
            const auto vertex = result.path[i];
            assert(vertex < n && !used[vertex]);
            used[vertex] = true;
            if (i != 0) {
                const auto length = distance[result.path[i - 1]][vertex];
                assert(length != infinity);
                observed += length;
            }
        }
        assert(result.length == observed);
        for (std::size_t k = 0; k < n; ++k) for (std::size_t a = 0; a < n; ++a) {
            for (std::size_t b = 0; b < n; ++b) {
                distance[a][b] = std::min(distance[a][b], distance[a][k] + distance[k][b]);
            }
        }
        std::uint64_t optimal = 0;
        for (const auto& row : distance) optimal = std::max(optimal, *std::max_element(row.begin(), row.end()));
        assert(result.length == optimal);
    }
}

std::string shape_string(const cp::AdjacencyList& tree, std::size_t vertex, std::size_t parent,
                         std::vector<std::string>& shapes) {
    std::vector<std::string> children;
    for (auto next : tree[vertex]) {
        if (next != parent) children.push_back(shape_string(tree, next, vertex, shapes));
    }
    std::sort(children.begin(), children.end());
    std::string shape = "(";
    for (const auto& child : children) shape += child;
    shape += ')';
    shapes[vertex] = shape;
    return shape;
}

void test_rooted_subtree_classification() {
    const auto empty = cp::classify_rooted_subtrees({}, 0);
    assert(empty.count == 0 && empty.class_id.empty());
    std::mt19937 random(49108);
    for (std::size_t trial = 0; trial < 250; ++trial) {
        const std::size_t n = 1 + random() % 20;
        cp::AdjacencyList tree(n);
        for (std::size_t v = 1; v < n; ++v) {
            const auto parent = random() % v;
            tree[v].push_back(parent);
            tree[parent].push_back(v);
        }
        const auto root = random() % n;
        std::vector<std::string> shapes(n);
        shape_string(tree, root, root, shapes);
        const auto classes = cp::classify_rooted_subtrees(tree, root);
        assert(classes.class_id.size() == n && classes.count <= n);
        std::vector<bool> seen(classes.count);
        for (std::size_t i = 0; i < n; ++i) {
            const auto id = classes.class_id[i];
            assert(id < classes.count);
            seen[id] = true;
            for (std::size_t j = 0; j < n; ++j) {
                assert((id == classes.class_id[j]) == (shapes[i] == shapes[j]));
            }
        }
        assert(std::all_of(seen.begin(), seen.end(), [](bool used) { return used; }));
    }
}

int main() {
    test_edge_indexed_cycle();
    test_weighted_tree_diameter();
    test_rooted_subtree_classification();
}
