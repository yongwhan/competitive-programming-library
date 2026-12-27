// SPDX-License-Identifier: MIT
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <random>
#include <vector>

#include "trees/virtual_tree.hpp"

namespace {

void test_virtual_tree() {
    std::mt19937 rng(31171);
    for (std::size_t n = 1; n <= 80; ++n) {
        cp::AdjacencyList tree(n);
        for (std::size_t v = 1; v < n; ++v) {
            const auto p = rng() % v;
            tree[p].push_back(v);
            tree[v].push_back(p);
        }
        const auto root = rng() % n;
        const cp::HeavyLight layout(tree, root);
        assert(cp::build_virtual_tree(layout, {}).vertices.empty());
        const auto singleton = cp::build_virtual_tree(layout, {n - 1, n - 1});
        assert(singleton.vertices.size() == 1 && singleton.vertices.front().vertex == n - 1);
        assert(!singleton.vertices.front().parent && singleton.vertices.front().distance == 0);

        std::vector<std::size_t> parents(n, n), depths(n);
        std::vector<std::size_t> queue{root};
        parents[root] = root;
        for (std::size_t i = 0; i < queue.size(); ++i) {
            const auto v = queue[i];
            for (const auto w : tree[v]) {
                if (parents[w] == n) {
                    parents[w] = v;
                    depths[w] = depths[v] + 1;
                    queue.push_back(w);
                }
            }
        }
        const auto mark_path = [&](std::size_t a, std::size_t b, std::vector<int>& edges) {
            while (a != b) {
                if (depths[a] < depths[b]) {
                    std::swap(a, b);
                }
                ++edges[a];
                a = parents[a];
            }
        };

        for (int trial = 0; trial < 32; ++trial) {
            const auto count = 1 + rng() % std::min(n, std::size_t{12});
            std::vector<std::size_t> terminals(count);
            for (auto& vertex : terminals) {
                vertex = rng() % n;
            }
            const auto compressed = cp::build_virtual_tree(layout, terminals);
            assert(compressed.vertices.size() <= 2 * count - 1);
            std::vector<int> expanded(n), expected(n);
            std::vector<bool> appears(n), marked(n);
            std::vector<int> children(n);
            assert(!compressed.vertices.front().parent && compressed.vertices.front().distance == 0);
            for (std::size_t i = 0; i < compressed.vertices.size(); ++i) {
                const auto& entry = compressed.vertices[i];
                assert(!appears[entry.vertex]);
                appears[entry.vertex] = true;
                if (i != 0) {
                    assert(entry.parent && *entry.parent < i);
                    const auto p = compressed.vertices[*entry.parent].vertex;
                    ++children[p];
                    auto v = entry.vertex;
                    for (std::size_t d = 0; d < entry.distance; ++d) {
                        assert(v != p && v != root);
                        ++expanded[v];
                        v = parents[v];
                        assert(v == p || !appears[v]);
                    }
                    assert(v == p && entry.distance > 0);
                }
            }
            for (const auto vertex : terminals) {
                assert(appears[vertex]);
                marked[vertex] = true;
                mark_path(terminals.front(), vertex, expected);
            }
            for (std::size_t v = 0; v < n; ++v) {
                assert(expanded[v] == (expected[v] > 0 ? 1 : 0));
                assert(!appears[v] || marked[v] || children[v] >= 2);
            }
        }
    }
}

void test_virtual_tree_at_scale() {
    constexpr std::size_t n = 200000;
    cp::AdjacencyList tree(n);
    for (std::size_t v = 1; v < n; ++v) {
        tree[v - 1].push_back(v);
        tree[v].push_back(v - 1);
    }
    const cp::HeavyLight layout(tree, n - 1);
    const auto compressed = cp::build_virtual_tree(layout, {0, n / 2, 1});
    assert(compressed.vertices.size() == 3);
    assert(compressed.vertices[0].vertex == n / 2);
    assert(compressed.vertices[1].distance == n / 2 - 1);
    assert(compressed.vertices[2].distance == 1);
}

}  // namespace

int main() {
    test_virtual_tree();
    test_virtual_tree_at_scale();
}
